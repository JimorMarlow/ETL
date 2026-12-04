#include "etl_littlefs.h"

#if defined(ETL_ESP32)
    #include <esp_log.h>
#endif

namespace etl 
{
    bool little_fs::_initialized = false;   // ститическая переменная состояния инициализации LittleFS

    namespace
    {
        // Монтирование без форматирования.
        // ESP8266 аргументов не принимает, у ESP32 первый параметр — formatOnFail (не нужен: форматируем сами,
        // потому что ядро запускает format() только при ESP_FAIL, а на повреждённой ФС приходит LFS_ERR_CORRUPT).
        bool mount()
        {
#if defined(ETL_ESP32)
            // На пустой (заводской) или повреждённой ФС IDF печатает ошибки монтирования.
            // Это штатная ситуация, итог сообщаем сами, поэтому на время попытки гасим лог
            // esp_littlefs и возвращаем прежний уровень тега обратно, чтобы не затирать настройки проекта.
            const esp_log_level_t level = esp_log_level_get("esp_littlefs");
            esp_log_level_set("esp_littlefs", ESP_LOG_NONE);
            const bool result = LittleFS.begin(false);
            esp_log_level_set("esp_littlefs", level);
            return result;
#elif defined(ETL_ESP8266)
            return LittleFS.begin();
#else
            #pragma message("ERROR: little_fs::mount platform not supported")
            return false;
#endif
        }
    }// namespace

    bool little_fs::begin(begin_mode_t flag /*= begin_mode_t::kSilentMode*/)
    {
        if(is_ready()) return true;

        const bool show_info = (flag == begin_mode_t::kShowInfo);
        bool created = false;

        if(show_info) Serial.print("LittleFS: mounting... ");

        if(!mount())
        {
            // ФС ещё не создана (новое устройство) или повреждена (после стирания flash):
            // форматируем и монтируем заново
            if(show_info) Serial.print("no filesystem, formatting... ");

            if(!LittleFS.format() || !mount())
            {
                if(show_info) Serial.println("FAILED");
                return false;
            }

            created = true;
        }

        _initialized = true;

        if(show_info)
        {
            Serial.println(created ? "OK (created)" : "OK");
            show_partition_info();  // отладочная информация
        }

        return true;
    }

    void little_fs::show_partition_info()
    {
        if(!is_ready())
        {
            Serial.println("LittleFS: not mounted, no partition info");
            return;
        }

        // Выводим информацию о системе
        Serial.println("========================================");
        Serial.println("LittleFS info");
#if defined(ETL_ESP32)
        Serial.printf("\tChip: %s\n", ESP.getChipModel());
        Serial.printf("\tCores: %d\n", ESP.getChipCores());
        Serial.printf("\tFlash size: %u bytes\n", static_cast<unsigned>(ESP.getFlashChipSize()));
        Serial.printf("\tFree heap: %u bytes\n", static_cast<unsigned>(ESP.getFreeHeap()));

        Serial.println("\nPartition information:");

        esp_partition_iterator_t it = esp_partition_find(ESP_PARTITION_TYPE_ANY,
                                                        ESP_PARTITION_SUBTYPE_ANY,
                                                        NULL);
        while (it != NULL) {
            const esp_partition_t* p = esp_partition_get(it);
            Serial.printf("  %-12s: 0x%06X - 0x%06X (size: 0x%06X = %u bytes)\n",
                        p->label, static_cast<unsigned>(p->address),
                        static_cast<unsigned>(p->address + p->size),
                        static_cast<unsigned>(p->size), static_cast<unsigned>(p->size));
            it = esp_partition_next(it);
        }
        esp_partition_iterator_release(it);

        // Получаем информацию о файловой системе
        size_t total = LittleFS.totalBytes();
        size_t used = LittleFS.usedBytes();

        Serial.println("\nLittleFS Info:");
        Serial.printf("\tTotal space: %u bytes\n", total);
        Serial.printf("\tUsed space:  %u bytes\n", used);
        Serial.printf("\tFree space:  %u bytes\n", total - used);
#elif defined(ETL_ESP8266)
            Serial.println("TODO...");
#endif//ETL_ESP32-ETL_ESP8266
    }

    bool little_fs::is_dir_exist(const String& path)
    {
        if (!LittleFS.exists(path)) {
            return false;
        }
        File dir = LittleFS.open(path, "r");
        if (!dir) {
            return false;
        }
        bool is_directory = dir.isDirectory();
        dir.close();
        return is_directory;
    }

    bool little_fs::create_dir(const String& path)
    {
        // Извлекаем путь к директории из полного пути к файлу
        String dir_path = path;
        int last_slash = dir_path.lastIndexOf('/');
        if (last_slash <= 0) {
            // Корневая директория или неверный путь
            return true;
        }
        dir_path = dir_path.substring(0, last_slash);

        // Проверяем, существует ли уже директория
        if (is_dir_exist(dir_path)) {
            return true;
        }

        // Создаем все промежуточные директории
        String current_path = "";
        size_t start_pos = (dir_path.charAt(0) == '/') ? 1 : 0;
        
        for (size_t i = start_pos; i <= dir_path.length(); i++) {
            char c = dir_path.charAt(i);
            if (c == '/' || i == dir_path.length()) {
                if (i > start_pos) {
                    current_path = dir_path.substring(0, i);
                    if (!is_dir_exist(current_path)) {
                        if (!LittleFS.mkdir(current_path)) {
                            Serial.printf("Error: failed to create directory: %s\n", current_path.c_str());
                            return false;
                        }
                    }
                }
            }
        }

        return is_dir_exist(dir_path);
    }
}
