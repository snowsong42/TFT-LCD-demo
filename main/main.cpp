#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lgfx_conf.h"
#include "lcd_image.h"

// ==================== 颜色定义 (RGB565) ====================
#define COLOR_RED      0xF800
#define COLOR_GREEN    0x07E0
#define COLOR_BLUE     0x001F
#define COLOR_YELLOW   0xFFE0
#define COLOR_WHITE    0xFFFF
#define COLOR_BLACK    0x0000
#define COLOR_CYAN     0x07FF
#define COLOR_MAGENTA  0xF81F
#define COLOR_GRAY     0x8410

// ==================== 全局显示实例 ====================
static LGFX tft;

// ==================== 辅助函数 ====================
static void wait_ms(int ms) {
    vTaskDelay(pdMS_TO_TICKS(ms));
}

/// 画矩形边框 (不填充)
static void draw_rect_border(int x, int y, int w, int h, int thickness, uint16_t color) {
    tft.fillRect(x, y, w, thickness, color);                 // 上
    tft.fillRect(x, y + h - thickness, w, thickness, color); // 下
    tft.fillRect(x, y, thickness, h, color);                 // 左
    tft.fillRect(x + w - thickness, y, thickness, h, color); // 右
}

/// 画十字线 (屏幕中心)
static void draw_crosshair(int cx, int cy, int len, int thickness, uint16_t color) {
    tft.fillRect(cx - len / 2, cy - thickness / 2, len, thickness, color); // 水平线
    tft.fillRect(cx - thickness / 2, cy - len / 2, thickness, len, color); // 垂直线
}

// ==================== 主程序 ====================
extern "C" void app_main(void)
{
    // ---- 1. 初始化屏幕 ----
    printf("Initializing TFT LCD...\n");
    tft.init();
    tft.setRotation(1);   // 横屏模式: 逻辑 320×240 (与 DIJI-NES 一致)
    tft.setBrightness(255);
    printf("TFT init done. Panel: %ldx%ld (rotated)\n", tft.width(), tft.height());

    const int W = tft.width();   // 320
    const int H = tft.height();  // 240
    const int CX = W / 2;        // 160
    const int CY = H / 2;        // 120

    // ---- 2. 纯色填充展示 (每色 1 秒) ----
    printf("Step 1: Solid color fills\n");

    tft.fillScreen(COLOR_RED);     wait_ms(1000);
    tft.fillScreen(COLOR_GREEN);   wait_ms(1000);
    tft.fillScreen(COLOR_BLUE);    wait_ms(1000);
    tft.fillScreen(COLOR_WHITE);   wait_ms(1000);
    tft.fillScreen(COLOR_BLACK);   wait_ms(1000);

    // ---- 3. 几何图形: 矩形边框 + 十字线 ----
    printf("Step 2: Geometric shapes\n");
    tft.fillScreen(COLOR_BLACK);

    // 外边框
    draw_rect_border(10, 10, W - 20, H - 20, 3, COLOR_WHITE);
    // 内边框
    draw_rect_border(50, 30, W - 100, H - 60, 2, COLOR_CYAN);
    // 十字线
    draw_crosshair(CX, CY, 160, 2, COLOR_MAGENTA);
    // 四个角画小方块
    tft.fillRect(15, 15, 20, 20, COLOR_RED);
    tft.fillRect(W - 35, 15, 20, 20, COLOR_GREEN);
    tft.fillRect(15, H - 35, 20, 20, COLOR_BLUE);
    tft.fillRect(W - 35, H - 35, 20, 20, COLOR_YELLOW);

    wait_ms(2000);

    // ---- 4. 显示嵌入式 RGB565 图片 ----
    printf("Step 3: Display embedded image (%dx%d)\n", TEST_IMG_W, TEST_IMG_H);
    tft.fillScreen(COLOR_BLACK);

    // 图片居中显示
    int img_x = (W - TEST_IMG_W) / 2;
    int img_y = (H - TEST_IMG_H) / 2;
    tft.pushImage(img_x, img_y, TEST_IMG_W, TEST_IMG_H, TEST_IMG);

    wait_ms(2000);

    // ---- 5. 显示文字 (居中) ----
    printf("Step 4: Display text\n");
    tft.fillScreen(0x2104);   // 深灰蓝底色

    // 标题 — 大字白色居中
    tft.setTextColor(COLOR_WHITE);
    tft.setTextSize(3);
    tft.setTextDatum(textdatum_t::middle_center);
    tft.drawString("Hello ESP32-S3!", CX, CY - 40);

    // 分隔线
    tft.fillRect(CX - 120, CY, 240, 2, COLOR_CYAN);

    // 信息行
    tft.setTextColor(COLOR_GRAY);
    tft.setTextSize(1);
    tft.drawString("ST7789 TFT 240x320  |  LovyanGFX + ESP-IDF", CX, CY + 20);

    // 底部署名
    tft.setTextColor(COLOR_YELLOW);
    tft.drawString("Image Display Demo", CX, CY + 45);

    printf("Demo complete! Screen should be showing text.\n");

    // ---- 6. 保持显示 ----
    while (1) {
        wait_ms(1000);
    }
}
