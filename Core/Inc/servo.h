#ifndef __SERVO_H        /* 防止这个文件被重复包含两次（否则函数声明重复报错） */
#define __SERVO_H

#include <stdint.h>       /* 为了能用 uint16_t 这个类型名 */

/* 这三个就是 servo.c 对外提供的全部功能，
 * 写在这里相当于"目录"，别的文件 include 后就知道有这三个函数 */
void     Servo_Init(void);            /* 上电初始化：启动 50Hz PWM，回到中位 */
void     Servo_SetPulse(uint16_t us); /* 设定脉宽，单位微秒，会自动限幅 */
uint16_t Servo_GetPulse(void);        /* 查询当前脉宽是多少 */

#endif                    /* __SERVO_H 结束 */
