#include "adc.h"

void adc_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	ADC_CommonInitTypeDef Adc_Common_Value;
	ADC_InitTypeDef Adc_Value;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_AN;
	Gpio_Value.GPIO_OType = GPIO_OType_PP;
	Gpio_Value.GPIO_Pin =GPIO_Pin_0;
	Gpio_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &Gpio_Value);
	
	Adc_Common_Value.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
	Adc_Common_Value.ADC_Mode = ADC_Mode_Independent;
	Adc_Common_Value.ADC_Prescaler = ADC_Prescaler_Div8;
	Adc_Common_Value.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_20Cycles;
	ADC_CommonInit(&Adc_Common_Value);
	
	Adc_Value.ADC_ContinuousConvMode = DISABLE;
	Adc_Value.ADC_DataAlign = ADC_DataAlign_Right;
	Adc_Value.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T1_CC1;
	Adc_Value.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	Adc_Value.ADC_NbrOfConversion = 10;
	Adc_Value.ADC_Resolution = ADC_Resolution_12b;
	Adc_Value.ADC_ScanConvMode = DISABLE;
	ADC_Init(ADC1, &Adc_Value);
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_10, 1, ADC_SampleTime_84Cycles);
	
	ADC_Cmd(ADC1, ENABLE);
}

void adc_start(void)
{
	ADC_SoftwareStartConv(ADC1);
}

void adc_wait(void)
{
	while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
}

int adc_get_value(void)
{
	return (int)ADC_GetConversionValue(ADC1);
}









