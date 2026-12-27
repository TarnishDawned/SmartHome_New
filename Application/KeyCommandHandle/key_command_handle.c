#include "key_command_handle.h"
#include "OledDisplay/oled_display.h"

volatile uint8_t key_event = 0;

void KeyCommandHandle_Control()
{
    if (key_event == 1)          /* 下一页 */
    {
        key_event = 0;
        display_page++;
        if (display_page > PAGE_MODE)
        {
        	display_page = PAGE_TEMP_HUMI;
        }
    }
    else if (key_event == 2)     /* 上一页 */
    {
        key_event = 0;
        if (display_page <= PAGE_TEMP_HUMI)
        {
        	display_page = PAGE_MODE;
        }
        else
        {
        	display_page--;
        }
    }
}
