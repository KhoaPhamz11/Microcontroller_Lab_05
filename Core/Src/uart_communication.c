#include "uart_communication.h"
#include <stdio.h>

#define WAIT_RST 0
#define SEND_ADC 1
#define WAIT_OK 2

#define TIMEOUT_MS 3000

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

static uint8_t comm_state = WAIT_RST;
static uint32_t last_send_time = 0;
static char tx_packet[30];

/* Read ADC once on demand (single shot) instead of letting it convert
 * continuously in the background -> reduces Proteus simulation load a lot. */
static uint32_t read_adc(void){
	uint32_t value = ADC_value;
	//HAL_ADC_Start(&hadc1);
	__HAL_ADC_CLEAR_FLAG(&hadc1, ADC_FLAG_EOC);
	if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
		value = HAL_ADC_GetValue(&hadc1);
	}
	//HAL_ADC_Stop(&hadc1);
	return value;
}

void uart_communication_fsm(void){
	switch (comm_state) {
		case WAIT_RST:
			if(command_flag == 1) {
				command_flag = 0;
				if(command_data == CMD_RST) {
					/* Read and finalize the new ADC value for this communication session */
					ADC_value = read_adc();
					comm_state = SEND_ADC;
				}
			}
			break;

		case SEND_ADC: {
			int len = sprintf(tx_packet, "\r!ADC=%lu#\r", ADC_value);
			HAL_UART_Transmit(&huart2, (uint8_t *)tx_packet, len, 1000);
			last_send_time = HAL_GetTick();
			comm_state = WAIT_OK;
			break;
		}

		case WAIT_OK:
			if(command_flag == 1) {
				command_flag = 0;
				if(command_data == CMD_OK) {
					/* Receive ACK confirmation -> end session */
					comm_state = WAIT_RST;
				} else if(command_data == CMD_RST) {
					/* Nếu nhận yêu cầu !RST# mới -> cập nhật giá trị ADC mới và gửi lại */
					ADC_value = read_adc();
					comm_state = SEND_ADC;
				}
			} else if(HAL_GetTick() - last_send_time >= TIMEOUT_MS) {
				/* If no !OK# is received after 3 seconds -> retransmit the previous packet (ARQ) */
				comm_state = SEND_ADC;
			}
			break;

		default:
			comm_state = WAIT_RST;
			break;
	}
}
