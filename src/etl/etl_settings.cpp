#include "etl_settings.h"

namespace etl 
{
    namespace settings 
    {
        // Строки генерируются из ETL_SETTINGS_SENDER_ID_LIST — список один, расхождений нет
        String to_string(sender_id id) {
            switch (id) {
                ETL_SETTINGS_SENDER_ID_LIST(ETL_SETTINGS_SENDER_ID_TEXT)
            }
            return "unknown";
        }
    }//..settings 
}//..etl
