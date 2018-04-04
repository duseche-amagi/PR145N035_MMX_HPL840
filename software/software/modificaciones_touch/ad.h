/////////////////////////ad.h/////////////////////////////
#ifndef AD_H
	#define AD_H
	#define NUMERO_MEDIDAS 32
	#define ADC1_CHANNEL_TOUCH		7
	#define ADC_GetBufferRight(n)	(*((&(ADC1->DB0RH))+n*2))*256+(*((&(ADC1->DB0RL))+n*2))
	#ifdef COMPILAR_PIROLISIS
		#ifdef COMPILAR_3_TECLAS
			#define NUMERO_CANALES_AD 7
		#elif COMPILAR_5_TECLAS
			#define NUMERO_CANALES_AD 7 
		#endif
		#define MEDIDAS_POTENCIOMETRO 8
		extern uint16_t TemperaturaConsigna_ADC[MEDIDAS_POTENCIOMETRO];
	#else
		#ifdef COMPILAR_3_TECLAS
			#define NUMERO_CANALES_AD 3
		#elif COMPILAR_5_TECLAS
			#define NUMERO_CANALES_AD 5 
		#endif
	#endif
	extern void LeeAD(ADC1_Channel_TypeDef ADC1_Channel);
	extern void PromediaMedidasADCX(void);
	extern uint16_t ValorInstantaneoADC0[NUMERO_CANALES_AD];
	#ifdef COMPILAR_PIROLISIS
		extern uint16_t TemperaturaHorno_ADC;
	#endif
#endif