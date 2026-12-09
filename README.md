#### **[`ETL` (embedded template library)](https://github.com/JimorMarlow/ETL)** 
![Arduino](https://img.shields.io/badge/-Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white) ![PlatformIO](https://img.shields.io/badge/PlatformIO-%23222.svg?style=for-the-badge&logo=platformio&logoColor=%23f5822a) ![Version](https://img.shields.io/github/package-json/v/JimorMarlow/ETL)

[Another one] Lightweight C++ template library optimized for embedded systems (Arduino, ESP8266/ESP32). Provides STL-like containers and algorithms with minimal memory footprint. Note: Tested on EPS8266/ESP32 boards only but used only Arduino functions.

[Ещё одна] Легковесная библиотека с минимально необходимым набором STL-подобных контейров и обработок с максимальным упрощением функционала и компактным использованием памяти. Я проверяю все на ESP8266/ESP32, но ипользую только Arduino функции.

Jimor Marlow, jimor@inbox.ru

https://github.com/JimorMarlow/etl

### Current status: ![Version](https://img.shields.io/github/package-json/v/JimorMarlow/ETL)
|Environment    |Status    |Duration    |
|-------------  |--------  |------------|
|esp8266        |SUCCESS   |00:00:10.518|
|esp32c3        |SUCCESS   |00:00:15.373|

**Features:**
- `etl::filter` filters: moving average, median3, median5, exponential. Базовый набор для фильтрации выходного сигнала. То, что в Arduino библиотеке должно было быть из коробки.
- `etl::queue` упрощенный кольцевой буфер для усреднения и фильтрации входящих данных (чтобы каждый раз его не придумывать для того же фильтра скользящим окном)
- `etl::vector` динамический vector для хранения полученных данных
- `etl::array` with fixed capacity. Обертка над статическими массивами в оперативной и флеш памяти (RAM, PROGMEM array support) для однотипного использования различных контейнеров в алгоритмах (`etl::vector`, `etl::array`, `pgm::array`)
- `etl::lookup` Lookup tables with interpolation support (например, для NTC температурных датчиков). Таблица с интерполяцией результатов между опорными точками.
- Color manipulation utilities
- Memory-efficient algorithms

**Dependancy:**
`GTimer` by AlexGyver ([gyverlibs/GTimer@^1.1.1](https://github.com/GyverLibs/GTimer))
`Filedata` by AlexGyver ([gyverlibs/FileData@^1.0.3](https://github.com/GyverLibs/FileData))
`ArduinoJson` by bblanchon ([bblanchon/ArduinoJson@^7.0.0](https://github.com/bblanchon/ArduinoJson))
`PubSubClient` by knolleary  ([knolleary/PubSubClient@^2.8](https://github.com/knolleary/pubsubclient))

Note to Alex Gyver:
*Большое спасибо за уроки и библиотеки! etl, в общем-то, и началась только для того, чтобы добавить функционал, которого не было у Алекса. Например, при добавлении элементов в фильтр первые отсчеты были нулевые. Решил сделать свою реализацию медианного и скользящего среднего, и понеслось. Мой основной подход к написанию кода на Arduino: если есть у AlexGyver - используем его библиотеки (https://alexgyver.ru/), не хватает, или хочется сделать по-своему - делаю сам...*

## Supported Platforms
- ESP8266 (tested boards: Node MCU, Wemos D1 mini)
- ESP32 (tested boards: ESP32-C3 ...)
- esp32-32u (tested boards: esp32-wroom-32u ...)

---

## Version Hystory | История версий

### v2.1.6 webui: подключение к сети без обрыва запроса (2026-12-09)

- `/api/connect` отвечает сразу (`success: true`, `pending: true`), а само подключение выполняется
  в `tick()`: раньше обработчик ждал ассоциации до 30 секунд, но смена режима STA рвёт открытые
  сокеты — клиент не получал ответа вообще, страница показывала ошибку при верном пароле
- убран перезапуск HTTP-сервера через 5 секунд после подключения к STA (жил в `web_server_base_t`):
  он обрывал запросы, которые ещё выполнялись, и добивал страницу настроек
- страница настроек: при `pending` опрашивает `/api/status` до 30 секунд, таймаут `fetch` поднят
  до 40 секунд — результат показывается, когда подключение действительно состоялось

### v2.1.5 манифест: все зависимости объявлены (2026-12-07)

- `library.json`: в `dependencies` добавлены `gyverlibs/GTimer`, `gyverlibs/FileData`,
  `bblanchon/ArduinoJson` (рядом с `bertmelis/espMqttClient` из 2.1.4)
- проект-потребитель теперь получает их автоматически при подключении ETL: перечислять в своём
  `lib_deps` больше не нужно
- версии этих библиотек стали управляемыми из манифеста ETL: менять их в проектах «по месту» нельзя,
  иначе PlatformIO получит конфликт диапазонов

### v2.1.4 mqtt: зависимость espMqttClient объявлена в манифесте (2026-12-04)

- `library.json`: добавлено поле `dependencies` — `bertmelis/espMqttClient@^1.7.3`; PlatformIO
  ставит её проекту сам, как и прочие зависимости библиотеки
- раньше `etl_mqtt` включал `<espMqttClient.h>`, но зависимость нигде не была объявлена: проект,
  которому MQTT не нужен (Moonshine), падал при сборке `etl_mqtt.cpp`, пока библиотеку не добавят руками

### v2.1.3 littlefs: сохранение уровня лога esp_littlefs (2026-12-04)

- `little_fs::begin()` возвращает тегу `esp_littlefs` прежний уровень лога после пробного монтирования
  (`esp_log_level_get`), а не выставляет `ESP_LOG_ERROR` жёстко — иначе затирались настройки уровня лога проекта
- `library.json`: из `headers` убраны `.cpp` — это поле служит для поиска по заголовкам в PlatformIO Registry

### v2.1.2 littlefs: корректная инициализация ФС, платформенные макросы (2026-12-04)

- `little_fs::begin()`: одно пробное монтирование, при неудаче — `format()` и повторное монтирование.
  Раньше вторая попытка шла через `begin(true)`, но ядро запускает `format()` только при `ESP_FAIL`,
  а на пустой или повреждённой ФС приходит `LFS_ERR_CORRUPT` — то есть форматирования не было,
  в консоль летели две ошибки `esp_littlefs`, и ФС создавалась только третьим способом
- лог `esp_littlefs` на время пробного монтирования гасится: первое включение нового устройства —
  штатная ситуация, итог сообщается одной строкой в режиме `kShowInfo` (`OK` / `OK (created)` / `FAILED`)
- `show_partition_info()` больше не вызывает `begin()` рекурсивно — проверяет `is_ready()`
- платформенный код переведён с `ESP32`/`ESP8266` на `ETL_ESP32`/`ETL_ESP8266` в `etl_littlefs`,
  `etl_wifi`, `etl_webui`, `etl_webui_base`, `etl_webui_settings`, `etl_math`, `etl_test`
- уточнение по ядру 3.x: `ESP32` **всё ещё определён** — `platform.txt` передаёт `-DESP32=ESP32`,
  поэтому старые guard-ы случайно работали; на совместимую подстановку платформы не опираемся

### v2.1.1 mqtt: will без обязательного эха доступности (2026-12-03)

- `set_online_echo(bool)`: публикация `online` в will-топик при подключении и `offline` при `stop()`
  стала явной и по умолчанию **выключена** — топик will не обязан быть топиком доступности,
  он может быть топиком состояния
- эхо доступности публикуется до оповещения подписчиков: иначе клиент успевал опубликовать
  своё состояние, и `online` перезаписывал его
- найдено на KitchenLight: will в топик состояния с эхом давал в `.../state` значение `online`
  вместо состояния лампы

### v2.1.0 mqtt: переход на espMqttClient, без TLS (2026-12-03)

- `etl_mqtt` переписан с PubSubClient на `bertmelis/espMqttClient`: MQTT 3.1.1, обычный TCP без TLS
- публичный API менеджера сохранён (`begin`/`stop`/`tick`/`subscribe`/`publish`), но callback сообщений
  теперь POD-функция `void (*)(void* ctx, const char* topic, const uint8_t* payload, size_t len)` —
  без `std::function` и без аллокаций
- LWT: `set_will(topic, payload, qos, retain)`; при подключении публикуется `online`, при штатном
  отключении — `offline`, при пропаже связи will публикует брокер
- переподключение с экспоненциальной паузой от 2 до 60 секунд
- на ESP8266 `tick()` обслуживает обмен, на ESP32 — только переподключение (обмен в задаче библиотеки)
- `platformio.ini`: `knolleary/PubSubClient@^2.8` → `bertmelis/espMqttClient@^1.7.3`
### v2.0.0 рефакторинг etl::settings::notify (2026-12-02)

- `notify` переписан на шаблон `notify<TEvent, MaxSubscribers>`: без `std::function` и без выделения памяти на подписку
- подписка — дескриптор `subscription{slot, generation}`: несколько подписчиков на одно событие, отписка по дескриптору, защита от повторной отписки
- отписка из собственного callback безопасна (удаление откладывается до конца рассылки)
- вложенная рассылка (`set()` из callback) не размножается рекурсивно
- каждое событие получают все подписчики, включая источник изменения
- `sender_id`: удалены `broadcast`, `count` и `user1..user3`; добавлен `ntp` (синхронизация времени по NTP)
- `to_string()` генерируется из единого списка `ETL_SETTINGS_SENDER_ID_LIST` (X-macro)
- `wifi::manager` и `mqtt::manager` используют `notify<status_t>`; ручные `subscribe_status` и массивы `std::function` удалены
- `etl_webui_base`: подписка на статус WiFi по дескриптору, убраны сгенерированный `user1 + n % 3` и счётчик экземпляров
- тесты: подписки на одно событие, ёмкость, отписка из callback, вложенная рассылка
- **BREAKING**: код с `subscribe(sender_id, std::function)` переводится на `subscribe(ctx, fn)` или `subscribe_member<Class, &Class::method>`

### v1.1.5 fix: -Wformat в printf: приведение аргументов к типам спецификаторов

### v1.1.4 AGENTS.md: платформенный код только через ETL_ESP32/ETL_ESP8266 (2026-11-19)

- правило: платформенные ветви — только макросы из etl_defines.h
- зафиксировано: с v1.1.3 ESP32 на espressif32 ^8.0.0 (core 3.x), ESP32 не определён
- напоминание про API LEDC ядра 3.x и #warning о неопределённой платформе
- AGENTS.md переведён на английский (правила без изменений)
- platformio.ini: "ETL 1.1.x" вместо "1.1.2"
- версия 1.1.4 в etl_version.h / library.json / library.properties / package.json

### v1.1.3 сборка: espressif32 @ ^8.0.0 (Arduino core 3.x), AGENTS.md (2026-11-19)

- platformio.ini: платформа ESP32 закреплена на ^8.0.0 (core 3.x)
- platformio.ini: убрана зависимость etl (ставила чужой ETL из реестра)
- AGENTS.md: инструкции для агентов (три env, core 3.x, запрет STL)

### v1.1.2 (2026-10-28)

library.json added section to remove main.cpp from library export

"build": {
    "srcFilter": [
      "+<*>",
      "-<main.cpp>"
    ]
  },

### v1.1.1 (2026-10-28)

- etl-led.* refinement
#### Ключевые отличия от предыдущей версии

При переходе на новую версию API обратите внимание на следующие изменения:

| Что | Зачем |
| :--- | :--- |
| `etl::auto_channel` тег вместо перегрузки `(freq, res)` | Не конфликтует с `(int channel, uint32_t freq)`: вызов `init_pwm(5000, 10)` однозначно трактуется как канал 5000. Перегрузка `(uint32_t, uint8_t)` молча съедала бы такие вызовы. |
| `init_pwm(auto_channel, ...)` работает на обеих платформах | На ESP32 — `ledcAttach()`, на ESP8266 — `analogWrite`. Симметричный и удобный API. |
| `_pwm_initialized` (bool) отдельно от `_pwm_channel` | При авто-канале номер неизвестен (`ledcAttach` не возвращает его), но факт инициализации надо помнить. |
| `set_pwm()` всегда использует `ledcWrite(_pin, value)` на ESP32 | Core 3.x сам разрешает пин→канал, поэтому функция работает и для явного, и для авто-канала — не нужно ветвление. |
| `_last_pwm` кэшируется | `get_pwm()` одинаково работает на ESP8266 (нет аппаратного чтения) и на ESP32. |
| `deinit_pwm()` идемпотентен | Безопасно вызывать повторно и из деструктора. |

> **Примечание.** `ledcAttach()` возвращает `bool`, но **не возвращает номер выделенного канала**. Если вам когда-нибудь понадобится узнать его (например, для `ledcWriteChannel` в другом коде), используйте явный `init_pwm(channel, ...)` — тогда `_pwm_channel` будет корректным. Для текущей реализации это не нужно: все операции идут через `_pin`.

### v1.1.0 (2026-10-28)

- API ядра ESP32 3.x
- Добавлены макросы сборки etl_defines.h ETL_ESP8266 и ETL_ESP32 для всего семейства esp32 без использования ESP32
- platformio.ini: lib_ldf_mode = deep (иначе не подтягивались стандартные библиотеки FS и NetworkControl)
- Исправления в esp_led.*
  - Новое API работает по пину или по каналу; мы выбрали канал - ledcWriteChannel(_pwm_channel, v) + кэш _last_pwm	
  - API ядра ESP32 3.x - void init_pwm(...), ledcDetach + ledcAttachChannel	
  - Учитывает разрешение: 8 бит → 255, 10 бит → 1023 - int max_pwm() const { return (1 << _pwm_resolution) - 1; }
  - Корректно освобождает ресурсы - ~led() с ledcDetach(_pin) / analogWrite(_pin, 0)
  - Явное «не инициализирован», не путается с валидным каналом 0 - _pwm_channel = -1 + is_pwm_initialized()
  - analogRead читал ADC, а не текущее значение ШИМ — это была ошибка - кэш _last_pwm   
  - Убирает неявное сужение double → float - etl::clamp<float>(brightness, 0.0f, 1.0f)
  Замечания
  - MAX_PWMRANGE больше нет. Если он используется в других файлах — замените на max_pwm(). Например, в set_pwm было etl::clamp(pwm_value, MIN_PWMRANGE, MAX_PWMRANGE), стало etl::clamp(pwm_value, MIN_PWMRANGE, max_pwm()).
  - _last_pwm как источник истины. На ESP8266 нет способа прочитать текущее значение ШИМ, поэтому используется кэш. Для единообразия — кэш и на ESP32. Если нужна точная аппаратная читка, замените get_pwm() на return (int)ledcReadChannel(_pwm_channel); (только для ESP32).
  - get_pwm() всегда возвращает _last_pwm, даже если init_pwm не вызывался. Раньше на ESP8266 analogRead тоже работал без инициализации, так что поведение согласовано.
  - _pin и деструктор. Если пользователь создал led(pin) но не вызывал init_pwm, _pwm_channel = -1, и деструктор ничего не делает — правильно, освобождать нечего.
  

### v0.9.20 (2026-03-05)
- bug fixes: etl::queue — исправлено использование etl::move

### v0.9.19 (2026-03-05)
- рефакторинг etl::queue — заменён массив на etl::vector
- добавлен метод reserve() для изменения ёмкости очереди на лету
- добавлены конструкторы: по умолчанию (ёмкость 16) и с указанием размера
- обновлены фильтры: median3, median5, moving_average для нового API очереди
- добавлены тесты для queue::reserve()

### v0.9.18 (2026-03-05)
- etl_littlefs.h: добавлены методы:
  - `static bool is_dir_exist(const String& path)` — проверка существования директории
  - `static bool create_dir(const String& path)` — создание директории (и всех родительских)
- добавлены тесты для create_dir() и is_dir_exist() в test_settings()

### v0.9.17 (2026-03-05)
- etl_settings: документация и примеры использования
- тесты для etl::settings::data

### v0.9.16 (2026-03-05)
- etl_settings: добавлен trace_mode_t для управления выводом отладочной информации в Serial
- режимы трассировки: SILENT (тихий), ERRORS (только ошибки), VERBOSE (все сообщения)

### v0.9.15 (2026-03-05)
- test_settings [IN PROGRESS...]

### v0.9.14 (2026-03-05)
- форматирование вывода тестов: выравнивание статуса OK/FAILED

### v0.9.13 (2026-03-04)
- test_littlefs: добавлены тесты для LittleFS
- silent mode в etl::little_fs::begin()

### v0.9.12 (2026-03-04)
- range update: улучшения в range-based for loop

### v0.9.11 (2026-03-04)
- добавлен etl::range_t в etl_utilities.h

### v0.9.10 (2026-01-25)
- little_fs ESP8266 systax quick fix

### v0.9.9 (2026-01-23)
- little_fs starte work, testing

### v0.9.8 (2025-11-28)
- little_fs begin with format 

### v0.9.7 (2025-11-28)
- etl_settings for EEPROM/LittleFS settings store with pending write (to reduce write count)

### v0.9.6 (2025-11-17)
- added: [env:esp32-wroom-32u]

### v0.9.5 (2025-11-10)
- added: compare lookup tests

### v0.9.4 (2025-11-09)
- changed: LED logarifmic brightness 

### v0.9.2 (2025-11-05)
- added: fade using lookup table [... in progress]

### v0.9.1 (2025-11-04)
- added: automatic version update from etl_version.h

### v0.8.15 (2025-11-04)
- changed: library title `ETL` to `ETL-ESP` to avoid collisions with existing libs

