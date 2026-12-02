#pragma once
// MQTT-менеджер поверх espMqttClient (bertmelis/espMqttClient)
//
// MQTT 3.1.1, обычный TCP без TLS: устройство должно годами работать без обновления
// сертификатов. Асинхронный клиент на ESP32, на ESP8266 требуется вызов tick() в loop().
//
// Публичный API намеренно повторяет прежний менеджер на PubSubClient,
// чтобы клиентский код менял только тип callback'а.

#include <Arduino.h>
#include "etl/etl_defines.h"
#include "etl/etl_memory.h"
#include "etl/etl_settings.h"

#if defined(ETL_ESP8266) || defined(ETL_ESP32)

#include <espMqttClient.h>

namespace etl
{
    namespace mqtt
    {
        /**
         * @brief Статус подключения к брокеру
         */
        enum class status_t : uint8_t
        {
            disconnected,
            connecting,
            connected,
            error
        };

        /**
         * @brief Конфигурация подключения
         */
        struct config_t
        {
            char     broker_host[64] = "";
            uint16_t broker_port      = 1883;
            char     username[32]     = "";
            char     password[64]     = "";
            char     client_id[32]    = "etl_client";
            bool     enabled          = false;
        };

        /**
         * @brief Менеджер MQTT: подключение, подписки, публикация, переподключение
         *
         * Наследуется от notify<status_t>: подписчики получают смену статуса
         * (webui, будущие модули).
         */
        class manager : public etl::settings::notify<status_t, 4>
        {
        public:
            // Callback входящего сообщения. Контекст передаётся отдельно,
            // без std::function: библиотека не выделяет память под подписки.
            using message_callback_t = void (*)(void* ctx, const char* topic,
                                                const uint8_t* payload, size_t len);

            explicit manager(const config_t& config);
            virtual ~manager();

            /**
             * @brief Задать will-сообщение (LWT): брокер опубликует его,
             *        если устройство пропадёт без штатного отключения
             */
            void set_will(const char* topic, const char* payload,
                          uint8_t qos = 1, bool retained = true);

            /**
             * @brief Публиковать в will-топик "online" при подключении и "offline"
             *        при штатном stop(). Имеет смысл, только если топик will —
             *        это топик доступности. По умолчанию выключено: will-топик
             *        может быть и топиком состояния
             */
            void set_online_echo(bool enabled) { m_online_echo = enabled; }

            bool begin();
            void stop();

            // Вызывать в loop(): на ESP8266 обслуживает обмен, на ESP32 — только
            // проверку переподключения (обмен в отдельной задаче библиотеки)
            void tick();

            bool subscribe(const char* topic, uint8_t qos = 0);
            bool unsubscribe(const char* topic);
            bool publish(const char* topic, const char* payload,
                         bool retained = false, uint8_t qos = 0);

            void set_message_callback(void* ctx, message_callback_t cb);

            status_t get_status() const { return m_status; }
            bool is_connected() const;

            const config_t& get_config() const { return m_config; }

        private:
            // Callback'и espMqttClient статические: лямбда без захвата знает
            // только контекст, поэтому менеджер ищется по указателю
            static manager* s_instance;

            static void on_connect_static(bool session_present);
            static void on_disconnect_static(espMqttClientTypes::DisconnectReason reason);
            static void on_message_static(const espMqttClientTypes::MessageProperties& properties,
                                          const char* topic, const uint8_t* payload,
                                          size_t len, size_t index, size_t total);

            void on_connect(bool session_present);
            void on_disconnect(espMqttClientTypes::DisconnectReason reason);
            void on_message(const espMqttClientTypes::MessageProperties& properties,
                            const char* topic, const uint8_t* payload, size_t len);
            void set_status(status_t status);
            void schedule_reconnect();

#if defined(ETL_ESP8266)
            espMqttClient m_client;
#else
            espMqttClient m_client{1, 1};   // приоритет задачи 1, ядро 1
#endif

            config_t m_config;
            status_t m_status = status_t::disconnected;

            void*              m_cb_ctx = nullptr;
            message_callback_t m_cb = nullptr;

            char     m_will_topic[128] = "";
            char     m_will_payload[32] = "";
            uint8_t  m_will_qos = 1;
            bool     m_will_retained = true;
            bool     m_online_echo = false;

            bool     m_configured = false;
            bool     m_reconnect_pending = false;
            uint32_t m_last_attempt = 0;
            uint32_t m_reconnect_delay = 0;

            static const uint32_t RECONNECT_MIN_MS = 2000;
            static const uint32_t RECONNECT_MAX_MS = 60000;
        };

    } // namespace mqtt
} // namespace etl

#else
    #pragma message("etl_mqtt: no implementation for this platform")
#endif
