#ifndef PID_H
#define PID_H

#include "main.h"

#define PWM_MAX 999 // PWM 最大值 (与 TIM3 的 ARR 匹配)

// PID 控制器结构体
typedef struct
{
    float Kp; // 比例系数
    float Ki; // 积分系数
    float Kd; // 微分系数

    float target_speed;  // 目标速度 (单位: pulse/20ms)
    float current_speed; // 当前速度 (单位: pulse/20ms) 减速比为 1:30 11个方波 双倍频 车轮一圈2*30*11 = 660脉冲值

    float error;      // 当前误差
    float last_error; // 上一次的误差
    float integral;   // 误差积分

    float output; // PID 控制器输出 (PWM值)
} PID_TypeDef;

void PID_Init(PID_TypeDef *pid, float kp, float ki, float kd);
int16_t PID_Calculate(PID_TypeDef *pid, float current_speed);
void Set_Motor_PWM(int16_t left_pwm, int16_t right_pwm);
void set_p_i_d_left(float p, float i, float d);
void set_p_i_d_right(float p, float i, float d);
void set_pid_target_left(int16_t target);
void set_pid_target_right(int16_t target);

#endif // PID_H
