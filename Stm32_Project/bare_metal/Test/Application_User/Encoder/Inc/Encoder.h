#ifndef __ENCODER__
#define __ENCODER__


#include "main.h"

#define START_MOTOR write_pin(GPIOC, 13, 1)
#define STOP_MOTOR write_pin(GPIOC, 13, 0)
#define READ_SENSOR read_gpio(GPIOA, 1)

void set_up_motor(void);
void test_en(void);

void go_to_pos(uint8_t position, uint8_t chieu_quay);


#endif

