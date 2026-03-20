#ifndef __BSP_OLED_H__
#define __BSP_OLED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define OLED_WIDTH                128U
#define OLED_HEIGHT               64U
#define OLED_I2C_ADDR             (0x3CU << 1)

#define OLED_COLOR_BLACK          0U
#define OLED_COLOR_WHITE          1U

HAL_StatusTypeDef OLED_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef OLED_UpdateScreen(void);
HAL_StatusTypeDef OLED_SetContrast(uint8_t contrast);

void OLED_Fill(uint8_t color);
void OLED_Clear(void);
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color);

uint8_t OLED_SetCursor(uint8_t x, uint8_t y);
uint8_t OLED_WriteChar(char ch);
void OLED_WriteString(const char *str);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_OLED_H__ */
