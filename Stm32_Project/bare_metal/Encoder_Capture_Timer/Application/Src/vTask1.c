
#include "vTask1.h"

volatile uint32_t g_tem_task1 = 0;
volatile uint32_t tem_task1 = 0;
volatile uint32_t pin_A0;

volatile uint32_t g_cnt = 0;
volatile uint32_t g_new_status_sensor = 0, g_old_status_sensor = 0;
volatile uint32_t g_temp_status_sensor;

#define SAMP_NUMBER 10

uint32_t cnt_tem = 0;
void vTask1(void *pvParameters)
{
    (void)pvParameters;

 //   set_up_motor();


    while (1)
    {

        g_temp_status_sensor = READ_SENSOR;
        pin_A0 = READ_SENSOR;
        for(uint8_t i = 0; i < SAMP_NUMBER; i++) {
            vTaskDelay(1);
            if(g_temp_status_sensor != READ_SENSOR)
               goto FAIL;
        }

        g_new_status_sensor = g_temp_status_sensor;

        
//        if(g_old_status_sensor != g_new_status_sensor) {
 //           g_cnt++;
 //       }
        
        if(g_new_status_sensor == 0) {
            if(g_old_status_sensor == 1) {
                g_cnt++;
            }
        }
        
        g_old_status_sensor = g_new_status_sensor;
        
        FAIL:

        
        /*
        if(READ_SENSOR == 1)
            STOP_MOTOR; 
        else {
            START_MOTOR; 
            toggle_pin(GPIOC, 13);
            vTaskDelay(pdMS_TO_TICKS(200));
        }
            
        test_en();
        */
//        tem_task1 = TIM2->CNT;
//        pin_A0 = read_gpio(GPIOA, 0);            
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
