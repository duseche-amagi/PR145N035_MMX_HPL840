///////////////////////////////ad.c////////////////////////////
#include "compiler.h"
#include "iodefine.h"
#include "ad.h"
#include "touch.h"

uint32_t ValorInstantaneoADC[NUMERO_CANALES_AD];
#ifdef COMPILAR_PIROLISIS
	uint16_t TemperaturaConsigna_ADC[MEDIDAS_POTENCIOMETRO];
	uint16_t TemperaturaHorno_ADC;
#endif
void LeeAD(ADC1_Channel_TypeDef ADC1_Channel)
{
	//IO2_1();//!!!!!!!!!!!!!!!    
	/*-----------------CR1 & CSR configuration --------------------*/

    /* Configure the conversion mode and the channel to convert
    respectively according to ADC1_ConversionMode & ADC1_Channel values  &  ADC1_Align values */
    ADC1_ConversionConfig(ADC1_CONVERSIONMODE_SINGLE, ADC1_Channel, ADC1_ALIGN_RIGHT);
    /* Select the prescaler division factor according to ADC1_PrescalerSelection values */
    ADC1_PrescalerConfig(ADC1_PRESSEL_FCPU_D6);

    /*-----------------CR2 configuration --------------------*/
    /* Configure the external trigger state and event respectively
    according to NewState, ADC1_ExtTrigger */
    ADC1_ExternalTriggerConfig(ADC1_EXTTRIG_TIM, DISABLE);

    /* Enable the ADC1 peripheral */
    ADC1->CR1 |= ADC1_CR1_ADON;
}


