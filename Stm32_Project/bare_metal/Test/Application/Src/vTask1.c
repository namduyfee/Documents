
#include "vTask1.h"

volatile uint32_t g_tem_task1 = 0;

void vTask1(void *pvParameters)
{
    (void)pvParameters;

    set_up_motor();

    while (1)
    {
        
        /*
        if(READ_SENSOR == 1)
            STOP_MOTOR; 
        else {
//            START_MOTOR; 
            toggle_pin(GPIOC, 13);
            vTaskDelay(pdMS_TO_TICKS(200));
        }
            
//        test_en();
*/
            
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
