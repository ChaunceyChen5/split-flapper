#ifndef CONFIG_H
#define CONFIG_H

// ===== 按键引脚 =====
#define SW1_PIN 36
#define SW2_PIN 39
#define SW3_PIN 34
#define SW4_PIN 35

// ===== OLED 引脚 =====
#define OLED_SDA 32
#define OLED_SCL 33

// ===== 蜂鸣器引脚 =====
#define BEEP_PIN 25

// ===== OLED 地址 =====
#define OLED_ADDR 0x3C

// ===== 倒计时状态 =====
#define IDLE      0
#define RUNNING   1
#define FINISHED  2

#endif