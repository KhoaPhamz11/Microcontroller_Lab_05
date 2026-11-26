#include "command_parser.h"
#include <string.h>

#define INIT_PARSER 0
#define READ_CMD 1
#define MAX_CMD_LEN 10

static uint8_t parser_state = INIT_PARSER;
static char cmd_buf[MAX_CMD_LEN];
static uint8_t cmd_idx = 0;
static uint8_t read_index = 0;

void command_parser_fsm(void) {
	/* Read all new characters from the `read_index` position up to `index_buffer` to ensure no bytes are missed. */
	while(read_index != index_buffer && command_flag == 0){
		uint8_t ch = buffer[read_index];
		read_index = (read_index + 1) % MAX_BUFFER_SIZE;

		switch(parser_state) {
			case INIT_PARSER:
				if(ch == '!'){
					cmd_idx = 0;
					parser_state = READ_CMD;
				}
				break;
			case READ_CMD:
				if(ch == '!'){
					/* Encountering a new '!' symbol midway -> reset to capture a fresh command */
					cmd_idx = 0;
				} else if(ch == '#'){
					cmd_buf[cmd_idx] = '\0';
					if(strcmp(cmd_buf, "RST") == 0) {
						command_data = CMD_RST;
						command_flag = 1;
					} else if(strcmp(cmd_buf, "OK") == 0) {
						command_data = CMD_OK;
						command_flag = 1;
					}
					parser_state = INIT_PARSER;
				} else{
					if(cmd_idx < MAX_CMD_LEN - 1){
						cmd_buf[cmd_idx++] = (char)ch;
					}else{
						/* Command too long and therefore invalid -> abort and return to waiting for '!' */
						parser_state = INIT_PARSER;
					}

				}
				break;
			default:
				parser_state = INIT_PARSER;
				break;
		}
	}

	if (read_index != index_buffer) {
		buffer_flag = 1;
	}
}
