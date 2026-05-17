# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述

Arduino 二轮驱动小车项目，包含三个独立的运行模式，每个模式是一个单独的 Arduino sketch。三个 sketch 之间无共享代码，同一时间只能上传一个到小车。

## 构建与上传

使用 Arduino IDE 打开对应的 `.ino` 文件，选择板卡和端口后直接编译上传。无命令行构建系统、无外部库依赖，仅使用 Arduino 核心 API。

## 代码架构

```
黑线循迹/hxxj/hxxj.ino       -- 黑线循迹模式（红外传感器）
自动跟随/zdgs/zdgs.ino        -- 自动跟随模式（超声波传感器）
自主避障/zzbz/zzbz.ino        -- 自主避障模式（超声波+舵机，最复杂）
```

每个 sketch 完全自包含，各自实现了一套相同的电机控制函数（`forward()`, `backward()`, `stop()`, `turn_left()`, `turn_right()`）和传感器读取函数。

## 硬件引脚（三个模式共用）

| 组件 | 引脚 | 说明 |
|---|---|---|v
| 左电机前进 | D5 (PWM) | L298N 驱动板 |
| 左电机后退 | D9 (PWM) | L298N 驱动板 |
| 右电机前进 | D6 (PWM) | L298N 驱动板 |
| 右电机后退 | D10 (PWM) | L298N 驱动板 |
| 超声波 Trig | A4 | 仅跟随和避障模式 |
| 超声波 Echo | A5 | 仅跟随和避障模式 |
| 舵机 | D2 | 仅避障模式 |
| 红外传感器右 | A2 | 仅循迹模式 |
| 红外传感器左 | A3 | 仅循迹模式 |

## 关键实现细节

- 左右电机速度不对称（如左180/右170）以补偿物理差异，调整时需保持比例
- 避障模式使用中位数滤波（3次采样）处理超声波数据，跟随模式无滤波
- 避障模式通过 bit-banging 方式生成舵机 PWM 信号，未使用 Servo 库
- 避障模式的舵机有校准偏移量（`avg = -25`）
