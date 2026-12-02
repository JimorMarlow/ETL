#include "etl_mqtt.h"

#if defined(ETL_ESP8266) || defined(ETL_ESP32)

namespace etl
{
    namespace mqtt
    {
        manager* manager::s_instance = nullptr;

        manager::manager(const config_t& config)
            : m_config(config)
        {
            s_instance = this;
        }

        manager::~manager()
        {
            if (s_instance == this) {
                s_instance = nullptr;
            }
            m_client.disconnect();
        }

        void manager::set_will(const char* topic, const char* payload, uint8_t qos, bool retained)
        {
            if (!topic || !payload) return;

            strncpy(m_will_topic, topic, sizeof(m_will_topic) - 1);
            strncpy(m_will_payload, payload, sizeof(m_will_payload) - 1);
            m_will_qos = qos;
            m_will_retained = retained;
        }

        void manager::set_message_callback(void* ctx, message_callback_t cb)
        {
            m_cb_ctx = ctx;
            m_cb = cb;
        }

        bool manager::begin()
        {
            if (!m_config.enabled || m_config.broker_host[0] == '\0') {
                Serial.println(F("[etl::mqtt] not configured, staying disabled"));
                set_status(status_t::disconnected);
                return false;
            }

            m_client.setServer(m_config.broker_host, m_config.broker_port);
            m_client.setClientId(m_config.client_id);
            m_client.setKeepAlive(15);
            m_client.setCleanSession(true);

            if (m_config.username[0] != '\0') {
                m_client.setCredentials(m_config.username, m_config.password);
            }

            if (m_will_topic[0] != '\0') {
                m_client.setWill(m_will_topic, m_will_qos, m_will_retained, m_will_payload);
            }

            m_client.onConnect(&manager::on_connect_static);
            m_client.onDisconnect(&manager::on_disconnect_static);
            m_client.onMessage(&manager::on_message_static);

            m_configured = true;
            m_reconnect_pending = false;
            m_reconnect_delay = 0;

            set_status(status_t::connecting);
            Serial.printf("[etl::mqtt] connecting to %s:%u\n",
                          m_config.broker_host, (unsigned)m_config.broker_port);

            if (!m_client.connect()) {
                Serial.println(F("[etl::mqtt] connect() failed, will retry"));
                set_status(status_t::error);
                schedule_reconnect();
                return false;
            }

            return true;
        }

        void manager::stop()
        {
            m_reconnect_pending = false;

            if (m_client.connected()) {
                // Штатное отключение брокер не считает «пропажей», поэтому для
                // топика доступности offline публикуем сами
                if (m_online_echo && m_will_topic[0] != '\0') {
                    m_client.publish(m_will_topic, m_will_qos, true, "offline");
                }
                m_client.disconnect();
            }

            set_status(status_t::disconnected);
        }

        void manager::tick()
        {
#if defined(ETL_ESP8266)
            m_client.loop();
#endif

            if (!m_reconnect_pending) return;
            if (millis() - m_last_attempt < m_reconnect_delay) return;

            m_reconnect_pending = false;
            Serial.println(F("[etl::mqtt] reconnecting..."));

            set_status(status_t::connecting);
            if (!m_client.connect()) {
                set_status(status_t::error);
                schedule_reconnect();
            }
        }

        bool manager::subscribe(const char* topic, uint8_t qos)
        {
            if (!m_client.connected() || !topic) return false;

            const uint16_t id = m_client.subscribe(topic, qos);
            Serial.printf("[etl::mqtt] subscribe %s (qos %u) packetId %u\n",
                          topic, (unsigned)qos, (unsigned)id);
            return id != 0;
        }

        bool manager::unsubscribe(const char* topic)
        {
            if (!m_client.connected() || !topic) return false;
            m_client.unsubscribe(topic);
            return true;
        }

        bool manager::publish(const char* topic, const char* payload, bool retained, uint8_t qos)
        {
            if (!m_client.connected() || !topic || !payload) return false;

            const uint16_t id = m_client.publish(topic, qos, retained, payload);
            return id != 0 || qos == 0;
        }

        bool manager::is_connected() const
        {
            return m_status == status_t::connected;
        }

        void manager::set_status(status_t status)
        {
            if (m_status == status) return;

            m_status = status;
            notify_changed(m_status);
        }

        void manager::schedule_reconnect()
        {
            if (!m_configured) return;

            m_reconnect_pending = true;
            m_last_attempt = millis();

            if (m_reconnect_delay == 0) {
                m_reconnect_delay = RECONNECT_MIN_MS;
            } else {
                m_reconnect_delay *= 2;
                if (m_reconnect_delay > RECONNECT_MAX_MS) {
                    m_reconnect_delay = RECONNECT_MAX_MS;
                }
            }
        }

        void manager::on_connect_static(bool session_present)
        {
            if (s_instance) s_instance->on_connect(session_present);
        }

        void manager::on_disconnect_static(espMqttClientTypes::DisconnectReason reason)
        {
            if (s_instance) s_instance->on_disconnect(reason);
        }

        void manager::on_message_static(const espMqttClientTypes::MessageProperties& properties,
                                        const char* topic, const uint8_t* payload,
                                        size_t len, size_t index, size_t total)
        {
            (void)properties;
            (void)index;
            (void)total;
            if (s_instance) s_instance->on_message(properties, topic, payload, len);
        }

        void manager::on_connect(bool session_present)
        {
            Serial.printf("[etl::mqtt] connected, session present: %d\n", session_present);

            m_reconnect_pending = false;
            m_reconnect_delay = 0;

            // Эхо доступности — до оповещения подписчиков: иначе клиент успеет
            // опубликовать своё состояние, и "online" его перезапишет
            if (m_online_echo && m_will_topic[0] != '\0') {
                m_client.publish(m_will_topic, m_will_qos, true, "online");
            }

            set_status(status_t::connected);
        }

        void manager::on_disconnect(espMqttClientTypes::DisconnectReason reason)
        {
            Serial.printf("[etl::mqtt] disconnected, reason: %u\n", static_cast<uint8_t>(reason));

            set_status(status_t::disconnected);
            schedule_reconnect();
        }

        void manager::on_message(const espMqttClientTypes::MessageProperties& properties,
                                 const char* topic, const uint8_t* payload, size_t len)
        {
            if (!m_cb) return;
            m_cb(m_cb_ctx, topic, payload, len);

            (void)properties;
        }

    } // namespace mqtt
} // namespace etl

#endif