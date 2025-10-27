
#include "Encoder.h"

#define TOTAL_PULSES 10

// 0 : nguoc chieu quay dong ho, 1 : cung chieu quay dong ho
#define QUAY_THUAN 1
#define QUAY_NGUOC 0
#define DELAY_MS_NOISE 2
#define POS_MAX 5

volatile uint32_t g_count_pulse = 0; 

uint32_t time_pulses[TOTAL_PULSES] = {0};

uint8_t max_two_pos(uint8_t a, uint8_t b);



uint8_t g_current_pos = 0;

void set_up_motor(void)
{

    START_MOTOR;
    while(READ_SENSOR == 0);
    
    g_count_pulse = 0;
    uint32_t t1, t2;
    uint8_t index = 0;

    // do thoi gia cua cac khe khi cam bien = 0
    while(g_count_pulse < (TOTAL_PULSES+1)) {
        while(READ_SENSOR == 1);
        t1 = xTaskGetTickCount();
        g_count_pulse++;
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));

        while(READ_SENSOR == 0);
        t2 = xTaskGetTickCount();
        time_pulses[index] = t2 - t1;
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));

        index++;
    }

    STOP_MOTOR;

    uint32_t time_max = 0, time_max_second = 0;
    uint8_t position_max = 0, position_max_second = 0;

    for(uint8_t i = 0; i < TOTAL_PULSES; i++) {
        if(time_max < time_pulses[i]) {
            time_max = time_pulses[i];
            position_max = i;
        }
    }


    for(uint8_t i = 0; i < TOTAL_PULSES; i++) {
        if(i != position_max && time_max_second < time_pulses[i]) {
            time_max_second = time_pulses[i];
            position_max_second = i;
        }
    }

    g_count_pulse = 0;
    while(g_count_pulse <= max_two_pos(position_max, position_max_second)) {
        START_MOTOR;
        while(READ_SENSOR == 1);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
        g_count_pulse++;
        while(READ_SENSOR == 0);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
    }

    STOP_MOTOR;

    g_count_pulse = 0;
    g_current_pos = 3;
    // den vi tri 3
}

void go_to_pos(uint8_t position, uint8_t chieu_quay)
{

    uint32_t temp_pulse = g_count_pulse;

    if(chieu_quay == QUAY_THUAN) {
        uint8_t position_limit;

        if(g_current_pos < position) 
            position_limit = position;

        else if(g_current_pos > position) 
            position_limit = POS_MAX + position;

        if(g_current_pos < position || g_current_pos > position) {
            while(g_count_pulse < (temp_pulse + 2 * ( position_limit - (g_current_pos + 1)) + 2)) {
                START_MOTOR;
                while(READ_SENSOR == 1);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
                g_count_pulse++;
                while(READ_SENSOR == 0);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
            }
        }
        STOP_MOTOR;
    }

    else if(chieu_quay == QUAY_NGUOC) {

        if(g_current_pos < position) {

            while(g_count_pulse < (temp_pulse + 2 * (g_current_pos - (position + 1)) + 2)) {
                START_MOTOR;
                while(READ_SENSOR == 1);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
                g_count_pulse++;
                while(READ_SENSOR == 0);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
            }

        }

        else if(g_current_pos > position) {

            while(g_count_pulse < (temp_pulse + 2 * (g_current_pos + (POS_MAX + 1 - position) - 2) + 2)) {
                START_MOTOR;
                while(READ_SENSOR == 1);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
                g_count_pulse++;
                while(READ_SENSOR == 0);
                vTaskDelay(pdMS_TO_TICKS(DELAY_MS_NOISE));
            }
        }
        STOP_MOTOR;
    }
    g_current_pos = position;
}

uint8_t max_two_pos(uint8_t a, uint8_t b) 
{
    if(a < b)
        return b;
    else 
        return a;
}

void test_en(void)
{

    toggle_pin(GPIOC, 13);


}