#include "servo.h"
#include "tim.h"
#include "app_config.h"

static uint16_t s_pulse = SERVO_CENTER_US;/*这个宏定义是舵机上电中位对应的脉宽，其中s_pulse记录的是上次设置的毫秒数*/

static uint16_t clamp_us(uint16_t us)
{
	if (us < SERVO_MIN_US) return SERVO_MIN_US;
	if (us > SERVO_MAX_US) return SERVO_MAX_US;
	return us;
}

void Servo_Init(void)
{
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,SERVO_CENTER_US);
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
	s_pulse = SERVO_CENTER_US;
}

void Servo_SetPulse(uint16_t us)
{
	us = clamp_us(us);
	
	if (us == s_pulse)return;
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,us);
	s_pulse = us;
}
uint16_t Servo_GetPulse(void)
{
	return s_pulse;
}

