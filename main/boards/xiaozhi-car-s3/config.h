#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

#define AUDIO_INPUT_SAMPLE_RATE  16000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

// 麦克风与功放双独立 I2S (Simplex)
#define AUDIO_I2S_METHOD_SIMPLEX

#ifdef AUDIO_I2S_METHOD_SIMPLEX

// ── 小智 V3.0 底板 - INMP441 麦克风 ─────────────
#define AUDIO_I2S_MIC_GPIO_WS   GPIO_NUM_4
#define AUDIO_I2S_MIC_GPIO_SCK  GPIO_NUM_5
#define AUDIO_I2S_MIC_GPIO_DIN  GPIO_NUM_6

// ── 小智 V3.0 底板 - MAX98357A 功放喇叭 ─────────
#define AUDIO_I2S_SPK_GPIO_DOUT GPIO_NUM_7
#define AUDIO_I2S_SPK_GPIO_BCLK GPIO_NUM_15
#define AUDIO_I2S_SPK_GPIO_LRCK GPIO_NUM_16

#endif

// ── 板载按键 ──────────────────────────────────
#define BOOT_BUTTON_GPIO        GPIO_NUM_0

// ── 四驱电机 (DRV8833 硬件映射) ───────────────
// 左侧两电机并联 (AO1/AO2)
#define MOTOR_LF_GPIO           GPIO_NUM_18  // AIN1 左正转
#define MOTOR_LB_GPIO           GPIO_NUM_17  // AIN2 左反转
// 右侧两电机并联 (BO1/BO2)
#define MOTOR_RF_GPIO           GPIO_NUM_13  // BIN1 右正转
#define MOTOR_RB_GPIO           GPIO_NUM_10  // BIN2 右反转
// 硬件使能与急停
#define MOTOR_STBY_GPIO         GPIO_NUM_9   // STBY 使能脚

// ── 530 激光避障 (VL53L0X I2C 接口) ───────────
#define TOF_I2C_SDA_PIN         GPIO_NUM_11
#define TOF_I2C_SCL_PIN         GPIO_NUM_12
#define TOF_XSHUT_PIN           GPIO_NUM_8

// ── 屏幕接口定义 ──────────────────────────────
#define DISPLAY_SDA_PIN         GPIO_NUM_42
#define DISPLAY_SCL_PIN         GPIO_NUM_41
#define DISPLAY_WIDTH           128
#define DISPLAY_HEIGHT          64
#define DISPLAY_MIRROR_X        false
#define DISPLAY_MIRROR_Y        false

#endif // _BOARD_CONFIG_H_
