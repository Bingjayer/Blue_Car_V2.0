#include "PID.h"
#include "L298N.h"

extern PID_TypeDef pid_left;  // 左轮 PID 控制器
extern PID_TypeDef pid_right; // 右轮 PID 控制器

// PID 控制器初始化
void PID_Init(PID_TypeDef *pid, float kp, float ki, float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
    pid->target_speed = 0.0f;
    pid->current_speed = 0.0f;
    pid->error = 0.0f;
    pid->last_error = 0.0f;
    pid->integral = 0.0f;
    pid->output = 0.0f;
}

// PID 计算函数 (位置式 PID)
int16_t PID_Calculate(PID_TypeDef *pid, float current_speed)
{
    pid->current_speed = current_speed;
    pid->error = pid->target_speed - pid->current_speed;

    // 积分项 (带抗积分饱和)
    pid->integral += pid->error;
    if (pid->integral > PWM_MAX)
        pid->integral = PWM_MAX;
    if (pid->integral < -PWM_MAX)
        pid->integral = -PWM_MAX;

    // PID 输出计算
    pid->output = pid->Kp * pid->error +
                  pid->Ki * pid->integral +
                  pid->Kd * (pid->error - pid->last_error);

    pid->last_error = pid->error;

    // 输出限幅
    if (pid->output > PWM_MAX)
        pid->output = PWM_MAX;
    if (pid->output < -PWM_MAX)
        pid->output = -PWM_MAX;

    return (int16_t)pid->output;
}

void Set_Motor_PWM(int16_t left_pwm, int16_t right_pwm)
{
    set_Left_Speed(left_pwm);
    set_Right_Speed(right_pwm);
}
void set_p_i_d_left(float p, float i, float d)
{
    pid_left.Kp = p;
    pid_left.Ki = i;
    pid_left.Kd = d;
}
void set_p_i_d_right(float p, float i, float d)
{
    pid_right.Kp = p;
    pid_right.Ki = i;
    pid_right.Kd = d;
}
void set_pid_target_left(int16_t target)
{
    pid_left.target_speed = target;
}
void set_pid_target_right(int16_t target)
{
    pid_right.target_speed = target;
}
