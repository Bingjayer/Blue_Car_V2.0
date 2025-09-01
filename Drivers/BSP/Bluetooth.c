#include "Bluetooth.h"
#include "usart.h"
extern uint8_t RxBuffer;

// 小车控制函数
void Car_Control(char command, PID_TypeDef *pid_left, PID_TypeDef *pid_right)
{
    int16_t target_speed = 10; // 设置一个默认速度，0-30

    switch (command)
    {
    case 'F': // 前进
        pid_left->target_speed = target_speed;
        pid_right->target_speed = target_speed;
        break;
    case 'B': // 后退
        pid_left->target_speed = -target_speed;
        pid_right->target_speed = -target_speed;
        break;
    case 'L': // 左转，差速转向
        pid_left->target_speed = -target_speed / 2;
        pid_right->target_speed = target_speed / 2;
        break;
    case 'R': // 右转，差速转向
        pid_left->target_speed = target_speed / 2;
        pid_right->target_speed = -target_speed / 2;
        break;
    case 'S': // 停止
        pid_left->target_speed = 0;
        pid_right->target_speed = 0;
        pid_left->integral = 0;
        pid_right->integral = 0;
        break;
    default: // 其他情况，停止
        pid_left->target_speed = 0;
        pid_right->target_speed = 0;
        pid_left->integral = 0;
        pid_right->integral = 0;
        break;
    }
}
