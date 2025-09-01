// L298N Motor Driver
#include "L298N.h"
#include "tim.h"

// 设置左轮速度 (pwmVal: 0-999)
void set_Right_Speed(int16_t pwmVal)
{
    if (pwmVal > 0) // 正转
    {
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, pwmVal); // IN1 PWM
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);      // IN2 LOW
    }
    else // 反转
    {
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_1, 0);       // IN1 LOW
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, -pwmVal); // IN2 PWM
    }
}

// 设置右轮速度 (pwmVal: 0-999)
void set_Left_Speed(int16_t pwmVal)
{
    if (pwmVal > 0) // 正转
    {
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);      // IN3 LOW
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_4, pwmVal); // IN4 PWM
    }
    else // 反转
    {

        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, -pwmVal); // IN3 PWM
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_4, 0);       // IN4 LOW
    }
}
