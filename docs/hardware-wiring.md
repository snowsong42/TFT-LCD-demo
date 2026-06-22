# 硬件连线说明

> 来源：项目 README.md + 可爱橙 STM32 例程 `lcd_init.h`

## ESP32 → TFT-LCD (2.0英寸 8-PIN SPI) 引脚对应表

| ESP32 引脚 | TFT 引脚 | 信号名称 | 功能说明 |
|-----------|----------|---------|---------|
| GPIO14 | SCL (SCLK) | SPI Clock | SPI总线时钟信号 |
| GPIO13 | SDA (MOSI) | SPI MOSI | SPI主机输出 / 从机输入（数据线） |
| GPIO12 | RES | Reset | 显示屏硬件复位，低电平有效 |
| GPIO11 | DC | Data/Command | 数据/命令选择：低=命令，高=数据 |
| GPIO10 | CS | Chip Select | 片选信号，低电平有效 |
| VCC (3.3V) | BLK | Backlight | 背光控制，接高电平点亮 |
| GND | GND | Ground | 电源地 |
| 3.3V | VCC | Power | 3.3V 电源供电 |

## 连接示意图

```
ESP32                    TFT-LCD (8-PIN SPI)
+-----+                  +------------------+
|     | GPIO14(SCL) ---> | SCL (SPI Clock)  |
|     | GPIO13(SDA) ---> | SDA (SPI MOSI)   |
|     | GPIO12      ---> | RES (Reset)      |
|     | GPIO11      ---> | DC (Data/Cmd)    |
|     | GPIO10      ---> | CS (Chip Select) |
|     | 3.3V        ---> | VCC + BLK        |
|     | GND         ---> | GND              |
+-----+                  +------------------+
```

## STM32 例程中的引脚对照（参考）

| STM32F103RC 引脚 | TFT 引脚 | 说明 |
|-----------------|----------|------|
| PA5 | SCL | SPI Clock |
| PA7 | SDA (MOSI) | SPI Data |
| PD2 | RES | Reset |
| PB5 | DC | Data/Command |
| PA4 | CS | Chip Select |
| PB6 | BLK | Backlight |

## 注意事项

1. **供电电压**：TFT 屏使用 3.3V 供电，不可接 5V
2. **信号电平**：所有控制信号均为 3.3V 电平
3. **背光**：BLK 直接接 3.3V 即可常亮，也可接 GPIO 通过 PWM 调节亮度
4. **SPI 模式**：使用软件模拟 SPI（Bit-banging），时钟极性 CPOL=0, 时钟相位 CPHA=0（模式0）
5. **数据格式**：MSB 优先传输（先传高位）
