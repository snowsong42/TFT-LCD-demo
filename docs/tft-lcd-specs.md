# TFT-LCD 显示屏规格书

> 来源：可爱橙 2.0英寸 TFT 模组资料 + ST7789 芯片手册 + STM32 例程代码

## 基本参数

| 项目 | 规格 |
|------|------|
| 产品型号 | 可爱橙 KAC-LCD-2.0-8PIN-SPI |
| 屏幕尺寸 | 2.0 英寸 |
| 面板类型 | IPS (全视角) |
| 分辨率 | 240 × 320 像素 (竖屏) |
| 驱动芯片 | **Sitronix ST7789V** |
| 接口类型 | 4线 SPI (8-PIN 接口) |
| 颜色深度 | 16位 (RGB565)，65K 色 |
| 供电电压 | 3.3V |
| 背光 | LED 白光，3.3V 供电 |

## 接口引脚定义

| 引脚序号 | 名称 | I/O | 功能 |
|---------|------|-----|------|
| 1 | GND | Power | 电源地 |
| 2 | VCC | Power | 3.3V 电源输入 |
| 3 | SCL | Input | SPI 时钟线 |
| 4 | SDA | Input | SPI 数据线 (MOSI) |
| 5 | RES | Input | 硬件复位（低有效） |
| 6 | DC | Input | 数据/命令选择 (低=命令, 高=数据) |
| 7 | CS | Input | 片选信号（低有效） |
| 8 | BLK | Power | 背光控制 (3.3V 常亮) |

## 颜色定义 (RGB565)

```c
#define WHITE       0xFFFF  // 白色
#define BLACK       0x0000  // 黑色
#define BLUE        0x001F  // 蓝色
#define RED         0xF800  // 红色
#define MAGENTA     0xF81F  // 品红
#define GREEN       0x07E0  // 绿色
#define CYAN        0x7FFF  // 青色
#define YELLOW      0xFFE0  // 黄色
#define BRED        0xF81F  // 棕红色
#define GRAY        0x8430  // 灰色
#define DARKBLUE    0x01CF  // 深蓝色
#define LIGHTBLUE   0x7D7C  // 浅蓝色
#define GRAYBLUE    0x5458  // 灰蓝色
#define LIGHTGREEN  0x841F  // 浅绿色
```

## SPI 通信协议

### 写命令 (Command)
```
DC = 0 (低电平)
CS = 0
发送 1 字节命令
CS = 1
```

### 写数据 (Data)
```
DC = 1 (高电平)
CS = 0
发送 1 字节数据 (单字节) 或 2 字节数据 (16位)
CS = 1
```

### 写像素数据 (16位)
```
先发高8位，再发低8位 (MSB first)
```

## ST7789 初始化序列

> 以下是经过验证的 ST7789V 初始化寄存器配置

```c
// 1. 硬件复位
RES = 0; delay(100ms);
RES = 1; delay(100ms);

// 2. 打开背光
BLK = 1; delay(100ms);

// 3. 退出睡眠模式
WriteReg(0x11);  delay(120ms);

// 4. 内存数据访问控制 (MADCTL) — 设置显示方向
WriteReg(0x36);
WriteData(0x00);  // 竖屏模式 0
// 0x00: 正常方向   0xC0: 行镜像+列镜像
// 0x70: 转置       0xA0: 转置+行列镜像

// 5. 像素格式 — RGB565 (16位/像素)
WriteReg(0x3A);
WriteData(0x05);  // 16-bit RGB565

// 6. 帧率控制
WriteReg(0xB2);
WriteData(0x0C); WriteData(0x0C);
WriteData(0x00); WriteData(0x33); WriteData(0x33);

// 7. 栅极控制
WriteReg(0xB7);
WriteData(0x35);

// 8. VCOM 设置
WriteReg(0xBB);
WriteData(0x32);  // Vcom = 1.35V

// 9. LCM 控制
WriteReg(0xC2); WriteData(0x01);

// 10. VRH 设置
WriteReg(0xC3);
WriteData(0x15);  // GVDD = 4.8V

// 11. VDV 设置
WriteReg(0xC4);
WriteData(0x20);  // VDV = 0V

// 12. 帧率控制
WriteReg(0xC6);
WriteData(0x0F);  // 60Hz

// 13. 电源控制
WriteReg(0xD0);
WriteData(0xA4); WriteData(0xA1);

// 14. Gamma 校正 (正极性)
WriteReg(0xE0);
WriteData(0xD0); WriteData(0x08); WriteData(0x0E);
WriteData(0x09); WriteData(0x09); WriteData(0x05);
WriteData(0x31); WriteData(0x33); WriteData(0x48);
WriteData(0x17); WriteData(0x14); WriteData(0x15);
WriteData(0x31); WriteData(0x34);

// 15. Gamma 校正 (负极性)
WriteReg(0xE1);
WriteData(0xD0); WriteData(0x08); WriteData(0x0E);
WriteData(0x09); WriteData(0x09); WriteData(0x15);
WriteData(0x31); WriteData(0x33); WriteData(0x48);
WriteData(0x17); WriteData(0x14); WriteData(0x15);
WriteData(0x31); WriteData(0x34);

// 16. 反显关闭
WriteReg(0x21);

// 17. 开启显示
WriteReg(0x29);
```

## 显示地址设置

写入像素数据前需要设置窗口地址：

```c
// 设置列地址 (X方向)
WriteReg(0x2A);
WriteData(x_start_high); WriteData(x_start_low);
WriteData(x_end_high);   WriteData(x_end_low);

// 设置行地址 (Y方向)
WriteReg(0x2B);
WriteData(y_start_high); WriteData(y_start_low);
WriteData(y_end_high);   WriteData(y_end_low);

// 开始写入像素数据
WriteReg(0x2C);
// 然后连续写入 RGB565 像素数据
```

## 关键函数

| 函数 | 说明 |
|------|------|
| `LCD_Init()` | 初始化GPIO + ST7789初始化序列 |
| `LCD_Fill(x1,y1,x2,y2,color)` | 填充矩形区域 |
| `LCD_DrawPoint(x,y,color)` | 画点 |
| `LCD_DrawLine(x1,y1,x2,y2,color)` | 画线 |
| `LCD_DrawRectangle(x1,y1,x2,y2,color)` | 画矩形边框 |
| `LCD_DrawCircle(x0,y0,r,color)` | 画圆 |
| `LCD_ShowChar(x,y,char,fc,bc,size,mode)` | 显示ASCII字符 |
| `LCD_ShowString(x,y,str,fc,bc,size,mode)` | 显示字符串 |
| `LCD_ShowChinese(x,y,str,fc,bc,size,mode)` | 显示中文 |
| `LCD_ShowPicture(x,y,w,h,pic_data)` | 显示图片 |

## 坐标系统

- 原点 (0,0) 位于屏幕左上角
- X 轴向右增加 (0 ~ 239)
- Y 轴向下增加 (0 ~ 319)
- 竖屏模式: W=240, H=320
- 横屏模式: W=320, H=240 (通过 MADCTL 寄存器配置)
