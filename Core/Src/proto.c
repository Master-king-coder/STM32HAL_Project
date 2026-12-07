#include "proto.h"
#include "usart.h"
#include "servo.h"
#include "app_config.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define LINE_SIZE  32

static uint8_t rx_byte;
static char s_line[LINE_SIZE];
static uint8_t s_len;

static void reply(const char *s)
{
	HAL_UART_Transmit(&huart2,(uint8_t *)s,(uint16_t)strlen(s),100);
	
}

static void on_line(char *s)
{
	char out[32];
	int us;
	
	if (strcmp(s,"PING")== 0)
	{
		reply("PONG\r\n");
		return;
	}
	
	if (s[0] == 'A' && s[1]==' ')
	{
		us = atoi(&s[2]);
		
		if (us < SERVO_MIN_US || us > SERVO_MAX_US)
		{
			reply("ERR RANGE\r\n");
			return;
		}
		
		Servo_SetPulse((uint16_t)us);
		
		sprintf(out,"OK A %d\r\n",us);
		reply(out);
		return;
	}

	/* 不认识的命令也回一句，免得 App 那边以为没反应 */
	reply("ERR CMD\r\n");
}
void Proto_Init(void)
{
	s_len = 0;
	HAL_UART_Receive_IT(&huart2,&rx_byte,1);
	reply("READY\r\n");
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	char c;
	
	if (huart->Instance != USART2)return;
	
	c=(char)rx_byte;
	
	HAL_UART_Receive_IT(&huart2,&rx_byte,1);
	if (c == '\r' || c=='\n')
	{
		if (s_len > 0)
		{
			s_line[s_len]='\0';
			on_line(s_line);
			s_len=0;
		}
		return;
	}
	if (s_len < LINE_SIZE-1)
	{
		s_line[s_len++] = c;
	}else{
		s_len = 0;
		reply("ERR LONG\r\n");
	}
}

/* 串口出错（最常见是溢出 ORE）时 HAL 会自动停掉接收，
   这里清标志并重新挂接收，否则一次溢出就再也收不到命令。 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance != USART2) return;

	__HAL_UART_CLEAR_OREFLAG(huart);
	s_len = 0;
	HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
}












