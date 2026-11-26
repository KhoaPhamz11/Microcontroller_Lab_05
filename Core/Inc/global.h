#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include <stdint.h>

#define MAX_BUFFER_SIZE 100

/* Code after parsing */
#define CMD_NONE 0
#define CMD_RST 1
#define CMD_OK 2

/* Circular buffer for receiving data from a UART interrupt */
extern uint8_t temp;
extern volatile uint8_t buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

/* Communication variables between command_parser_fsm and uart_communication_fsm */
extern volatile uint8_t command_flag;
extern volatile uint8_t command_data;

/* The ADC sensor value is latched for each transmission session. */
extern uint32_t ADC_value;

#endif /* INC_GLOBAL_H_ */
