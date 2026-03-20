#include "bsp_adc.h"

extern ADC_HandleTypeDef hadc2;

uint16_t adc_values[4];  // 0=IN2编码器, 1=IN3编码器, 2=IN4编码器, 3=IN5编码器

/**
 * @brief 读取所有4个编码器(ADC Rank1-4, 通道IN2/3/4/5)的值
 * 采用单通道轮询策略代替扫描模式，避免无DMA时的通道覆盖问题
 */
void Read_All_Pots(void)
{
  ADC_ChannelConfTypeDef sConfig = {0};
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES_5; // 延长一点采样时间增加稳定性

  HAL_ADC_Init(&hadc2);
  HAL_ADCEx_Calibration_Start(&hadc2);
  
  uint32_t channels[4] = {ADC_CHANNEL_2, ADC_CHANNEL_3, ADC_CHANNEL_4, ADC_CHANNEL_5};

  for(int i = 0; i < 4; i++)
  {
      // 每次循环中，将对应的通道配置到Rank 1进行转换
      sConfig.Channel = channels[i];
      if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) == HAL_OK)
      {
          HAL_ADC_Start(&hadc2);
          if (HAL_ADC_PollForConversion(&hadc2, 100) == HAL_OK)
          {
              adc_values[i] = HAL_ADC_GetValue(&hadc2);
          }
          HAL_ADC_Stop(&hadc2);
      }
  }
}