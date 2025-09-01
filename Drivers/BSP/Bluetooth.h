#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include "main.h"
#include "PID.h"
void Car_Control(char command, PID_TypeDef *pid_left, PID_TypeDef *pid_right); // 蓝牙控制函数

#endif
