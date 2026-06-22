# ESP32-S3 开发板规格 (HW-678ABCD)

> 来源：HW-678ABCD 共用产品说明书 v0.0.0

## 基本参数

| 项目 | 参数 |
|------|------|
| 主控芯片 | Espressif ESP32-S3 |
| 产品型号 | HW-678ABCD |
| 架构 | Xtensa LX7 双核 32位 |
| 主频 | 最高 240 MHz |
| Flash | 内置 |
| PSRAM | 可选 |
| Wi-Fi | 2.4 GHz 802.11 b/g/n |
| 蓝牙 | BLE 5.0 + Bluetooth Mesh |

## ESP32-S3 特性

- 双核 Xtensa LX7 处理器
- 支持 2.4 GHz Wi-Fi (802.11 b/g/n)
- 蓝牙 5.0 (BLE)
- 丰富的 GPIO 外设
- 多个 SPI 控制器 (SPI2/SPI3 可用)
- 支持硬件 SPI 和软件模拟 SPI
- USB OTG
- LCD 接口支持

## 本项目使用的 GPIO

| GPIO | 功能 | 连接 |
|------|------|------|
| GPIO10 | 通用 GPIO | TFT CS (片选) |
| GPIO11 | 通用 GPIO | TFT DC (数据/命令) |
| GPIO12 | 通用 GPIO | TFT RES (复位) |
| GPIO13 | 通用 GPIO | TFT SDA (SPI MOSI) |
| GPIO14 | 通用 GPIO | TFT SCL (SPI CLK) |

## 注意事项

1. 本项目使用**软件模拟 SPI**（Bit-banging），未使用 ESP32-S3 的硬件 SPI 外设
2. 所有 TFT 控制引脚使用普通 GPIO，不涉及芯片特殊功能引脚
3. GPIO12 在部分 ESP32 板上是 Strapping 引脚，注意上电时的电平状态
4. 建议使用 3.3V 供电，确保信号电平匹配
