#ifndef __APP_CONFIG_H
#define __APP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- 舵机（MG996R 180°，行程待标定） ---------- */
#define SERVO_MIN_US      1000     /* 软件下限，先收紧防顶死，标定后按端点外放 50us */
#define SERVO_MAX_US      2000     /* 软件上限，先收紧 */
#define SERVO_CENTER_US   1500     /* 中位，上电先用这个 */

/* ---------- 运动 ---------- */
#define MOVE_STEP_US      60       /* 每 20ms 走 60us = 3000us/s，全行程约 0.6s */
#define GRASP_EXTRA_US    33       /* 合爪到位后多走 3 度，防顶死 */

/* ---------- 通信 ---------- */
/* 注意：真正的波特率在 usart.c:76 的 huart2.Init.BaudRate，本宏只是记录值，
 * 改这里不会改变串口速度，两边必须一致（当前 38400，实测该 HC-05 模块出厂即 38400） */
#define BT_BAUD           38400
#define LINK_TIMEOUT_MS   3000     /* 3s 没收到命令判掉线 */

/* ---------- 标定缺省值（没做过 CAL 时用，先放在收紧后的区间内） ---------- */
#define CAL_DEFAULT_OPEN_US   1900
#define CAL_DEFAULT_CLOSE_US  1100

#ifdef __cplusplus
}
#endif

#endif /* __APP_CONFIG_H */
