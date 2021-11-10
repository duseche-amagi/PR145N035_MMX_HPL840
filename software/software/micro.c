/////////////////////micro.c////////////////////////
#include "compiler.h"
#include "micro.h"
#include "ad.h"


void IniMicro(void)
{
	uint32_t FrecuenciaLSI=128000;
	uint16_t tIni=0;
	uint16_t tFin=0;
//No se mira la causa del reset porque se hace en el bootloader
	//	uint8_t CausaReset=RST->SR;
//	RST_GetFlagStatus(RST_FLAG_EMCF+RST_FLAG_ILLOPF+RST_FLAG_IWDGF+RST_FLAG_SWIMF+RST_FLAG_WWDGF);
//	if (RST_GetFlagStatus(RST_FLAG_EMCF		)!=RESET)RST_ClearFlag(RST_FLAG_EMCF	);
//	if (RST_GetFlagStatus(RST_FLAG_SWIMF	)!=RESET)RST_ClearFlag(RST_FLAG_SWIMF	);
//	if (RST_GetFlagStatus(RST_FLAG_ILLOPF	)!=RESET)RST_ClearFlag(RST_FLAG_ILLOPF	);
//	if (RST_GetFlagStatus(RST_FLAG_IWDGF	)!=RESET)RST_ClearFlag(RST_FLAG_IWDGF	);
//	if (RST_GetFlagStatus(RST_FLAG_WWDGF	)!=RESET)RST_ClearFlag(RST_FLAG_WWDGF	);

//########################################################################################################
//####################################### Medir LSI 128KHz con MASTER 16MHz ##############################
//########################################################################################################
	//Reloj a 16MHz, tanto CPU como periféricos, para medir la frecuencia del LSI. Después se baja.
	CLK_DeInit();
	CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);	//HSI=16MHz, prescaler=1, 16MHz/1=16MHz. Esta es la frecuencia de los periféricos.
	CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV2);		//HSIDIV=16MHz, precaler=2, 16MHz/2=8MHz. Esta es la frecuencia de la CPU.
	AWU->CSR |= AWU_CSR_MSR;						//Llevar LSI 128KHz al input compare 1 de TIM1 o TIM3 según el micro
#if defined (STM8S903) || defined (STM8S103) || defined (STM8S003)
	TIM1_ICInit(TIM1_CHANNEL_1, TIM1_ICPOLARITY_RISING, TIM1_ICSELECTION_DIRECTTI, TIM1_ICPSC_DIV8, 0);
	TIM1_Cmd(ENABLE);
	while ((TIM1->SR1 & TIM1_FLAG_CC1) != TIM1_FLAG_CC1);
	tIni = TIM1_GetCapture1();//Primera medida se tira porque no funciona bien
	TIM1_ClearFlag(TIM1_FLAG_CC1);

	while ((TIM1->SR1 & TIM1_FLAG_CC1) != TIM1_FLAG_CC1);
	tIni = TIM1_GetCapture1();//Inicio del periodo medido
	TIM1_ClearFlag(TIM1_FLAG_CC1);
	while ((TIM1->SR1 & TIM1_FLAG_CC1) != TIM1_FLAG_CC1);
	tFin = TIM1_GetCapture1();//Fin del periodo medido

	TIM1_DeInit();
#else
	TIM3_ICInit(TIM3_CHANNEL_1, TIM3_ICPOLARITY_RISING, TIM3_ICSELECTION_DIRECTTI, TIM3_ICPSC_DIV8, 0);
	TIM3_Cmd(ENABLE);

	while ((TIM3->SR1 & TIM3_FLAG_CC1) != TIM3_FLAG_CC1);
	tIni = TIM3_GetCapture1();//Primera medida se tira porque no funciona bien
	TIM3_ClearFlag(TIM3_FLAG_CC1);

	while ((TIM3->SR1 & TIM3_FLAG_CC1) != TIM3_FLAG_CC1);
	tIni = TIM3_GetCapture1();//Inicio del periodo medido
	TIM3_ClearFlag(TIM3_FLAG_CC1);
	while ((TIM3->SR1 & TIM3_FLAG_CC1) != TIM3_FLAG_CC1);
	tFin = TIM3_GetCapture1();//Fin del periodo medido

	TIM3_DeInit();
#endif
	AWU->CSR&=(uint8_t)(~AWU_CSR_MSR);//Desconectar LSI del TIMx_IC1
	
	FrecuenciaLSI=(8*16000000)/(tFin-tIni);//Calcular la frecuencia del LSI a partir de 2 valores medidos a 16MHz separados 8 flancos

//########################################################################################################
//############################## IWDG Intependent WatchDog (con LSI) #####################################             
//########################################################################################################
#ifdef NDEBUG	//no usar mientras se depura
	#if 1 //Sin bootloader hay que configurar y habilitar el watchdog
	IWDG->KR =0xCC;//IWDG_KEY_ENABLE;		habilitar wtachdog para que vuelva al bootloader si la aplicación no funciona por estar mal grabada
	IWDG->KR =0x55;//KEY_ACCESS				permite escribir en PR y RLR hasta que se escribe otra cosa en KR
	IWDG->PR =0x06;//IWDG_Prescaler_256		P=2^(2+PR)=2^(2+6)=2^8=256
	IWDG->RLR=0xFF;//Reload value			R=255
	IWDG->KR =0xAA;//IWDG_KEY_REFRESH		T=2*P*R/f=2*256*255/128KHz=1,02s
	#else //Con bootloader ya está iniciado el IWG, solo hay que refrescarlo, no configurarlo
	IWDG->KR =0xAA;//IWDG_KEY_REFRESH
	#endif
//	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
//	IWDG_SetPrescaler(IWDG_Prescaler_256);//128KHz/256=500Hz=1/2ms
//
//	//1 ciclo de entrada al IWDG dura prescaler/FrecuenciaLSI=256/128KHz=2ms
//	//Si queremos 0.5s hay que contar 0.5s/(prescaler/128KHz)=0.5s/(256/128KHz)=128KHz/(256*2)=128KHz/512=250
//	//IWDG_SetReload((uint8_t)(FrecuenciaLSI/512));//128000/512=250
//	//El tiempo máximo es 256ciclos*prescaler/FrecuenciaLSI=256*256/128KHz=0.512s
//	IWDG_SetReload(0xFF);//Máximo
//	IWDG_ReloadCounter();
//	IWDG_Enable();//Al habilitar el IWDG también se habilita el LSI
#endif

//########################################################################################################
//############################## AWU Auto Wakeup Unit ####################################################
//########################################################################################################
//Vale para que el micro esté dormido un tiempo y después se despierte.
//No vale para despertar periódicamente sino para dormir un tiempo fijo.
	AWU_LSICalibrationConfig(FrecuenciaLSI);//Medir el oscilador LSI de 128KHz con un timer para compensar AWU. Medir a 16MHz!!!
	AWU_Init(AWU_TIMEBASE_16MS);//Para dormir el micro usar "halt();" y se despertará tras este tiempo

//########################################################################################################
//############################################## BEEP ####################################################
//########################################################################################################
//	BEEP_DeInit();
//	BEEP_LSICalibrationConfig(FrecuenciaLSI);//Medir el oscilador LSI de 128KHz con un timer para compensar BEEP. Medir a 16MHz!!!
//	BEEP_Cmd(DISABLE);
//	BEEP_Init(BEEP_FREQUENCY_4KHZ);
//	//Para que el BEEP salga por el pin, hay que configurar 

//########################################################################################################
//#################################### CONFIGURACION DEL RELOJ ###########################################
//########################################################################################################
//El reloj se configura con option bytes y con registros. Los option bytes se establecen con el grabador
//en EEPROM y además pueden ser modificados por el software
//Hay 3 osciladores:
//HSE=1-24MHz
//HSI=16MHz	--> prescaler /1 /2 /4 /8 --> HSIDIV=2MHz,4MHz,8MHz,16MHz
//LSI=128KHz
//Se elige 1 de estos 3 (HSE,HSIDIV,LSI) para obtener MASTER
//MASTER --> Prescaler /1 /2 /4 /8 /16 /32 /64 /128 --> CPU
//MASTER --> periféricos
//LSI --> IWD
//LSI o (HSE+prescaler) --> AWU (debe ser 128KHz en cualquier caso)

	CLK_DeInit();
	CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV2);	//HSI=16MHz, prescaler=2, 16MHz/2=8MHz. Esta es la frecuencia de los periféricos.
	CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);		//HSIDIV=8MHz, precaler=1, 8MHz/1=8MHz. Esta es la frecuencia de la CPU.
//no hace falta    (void)CLK_ClockSwitchConfig(CLK_SWITCHMODE_AUTO,CLK_SOURCE_HSE,DISABLE,CLK_CURRENTCLOCKSTATE_DISABLE);//para pasar de HSI a HSE y deshabilitar HSI
//no hace falta    (void)CLK_ClockSwitchConfig(CLK_SWITCHMODE_AUTO,CLK_SOURCE_HSI,DISABLE,CLK_CURRENTCLOCKSTATE_DISABLE);//para pasar de HSE a HSI y deshabilitar HSI
//	CLK_ClockSwitchCmd cambia de reloj manualmente
	//PIN CLK_CCO, puede ser cualquiera de los relojes disponibles con cualquier prescaler disponible
//	GPIO_Init(GPIOE,GPIO_PIN_0,GPIO_MODE_OUT_PP_HIGH_FAST);
//	CLK_CCOConfig(CLK_OUTPUT_HSIRC		);CLK_CCOCmd(DISABLE);//16MHz
//	CLK_CCOConfig(CLK_OUTPUT_HSI		);CLK_CCOCmd(DISABLE);//4MHz HSIDIV
//	CLK_CCOConfig(CLK_OUTPUT_MASTER		);CLK_CCOCmd(DISABLE);//4MHz	SAcar la frecuencia por el pin CLK_CCO para poder medir
//	CLK_CCOConfig(CLK_OUTPUT_CPU		);CLK_CCOCmd(DISABLE);//1MHz	No tiene duty cycle 50%, es un pulso a 0 de cada 4
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV2	);CLK_CCOCmd(DISABLE);//500KHz
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV4	);CLK_CCOCmd(DISABLE);//250KHz
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV8	);CLK_CCOCmd(DISABLE);//125KHz
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV16	);CLK_CCOCmd(DISABLE);//62.5
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV32	);CLK_CCOCmd(DISABLE);//31.125
//	CLK_CCOConfig(CLK_OUTPUT_CPUDIV64	);CLK_CCOCmd(DISABLE);//
//	CLK_CCOConfig(CLK_OUTPUT_LSI		);//128KHz

//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C  	,ENABLE);
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_SPI   	,ENABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART2 	,ENABLE);
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER1	,ENABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER2	,ENABLE);
#ifdef STM8S105
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER3	,ENABLE);//SÍ existe en STM8S105
#endif
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER3	,DISABLE);//no existe en STM8S003
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER4	,ENABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_AWU   	,ENABLE);
	CLK_PeripheralClockConfig(CLK_PERIPHERAL_ADC   	,ENABLE);
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART2 	,DISABLE);//no existe en STM8S003
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART3 	,DISABLE);//no existe en STM8S003
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER5	,DISABLE);//no existe en STM8S003
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER6	,DISABLE);//no existe en STM8S003
//	CLK_PeripheralClockConfig(CLK_PERIPHERAL_CAN   	,DISABLE);//no existe en STM8S003

//	CLK_AdjustHSICalibrationValue
//	CLK_ClearITPendingBit
//	CLK_ClockSecuritySystemEnable
//	CLK_ClockSwitchConfig
//	CLK_FastHaltWakeUpCmd
//	CLK_GetClockFreq
//	CLK_GetFlagStatus
//	CLK_GetITStatus
//	CLK_GetSYSCLKSource
//	CLK_HSECmd
//	CLK_HSICmd
//	CLK_ITConfig
//	CLK_LSICmd
//	CLK_SlowActiveHaltWakeUpCmd
//	CLK_SWIMConfig
//	CLK_SYSCLKEmergencyClear


//########################################################################################################
//############################### GPIO configuración de los pines ########################################
//########################################################################################################
#ifdef STM8S003
	GPIO_Init(GPIOA,GPIO_PIN_1,GPIO_MODE_IN_PU_NO_IT		);//NC
	GPIO_Init(GPIOA,GPIO_PIN_2,GPIO_MODE_IN_PU_NO_IT		);//NC
	GPIO_Init(GPIOA,GPIO_PIN_3,GPIO_MODE_OUT_PP_LOW_FAST	);//TP1
	GPIO_Init(GPIOB,GPIO_PIN_4,GPIO_MODE_OUT_OD_HIZ_FAST	);//SCL
	GPIO_Init(GPIOB,GPIO_PIN_5,GPIO_MODE_OUT_OD_HIZ_FAST	);//SDA
	GPIO_Init(GPIOC,GPIO_PIN_3,GPIO_MODE_OUT_PP_LOW_FAST	);//TP2
	GPIO_Init(GPIOC,GPIO_PIN_4,GPIO_MODE_IN_PU_NO_IT		);//NC
	GPIO_Init(GPIOC,GPIO_PIN_5,GPIO_MODE_IN_PU_NO_IT		);//NC
	GPIO_Init(GPIOC,GPIO_PIN_6,GPIO_MODE_OUT_PP_LOW_FAST	);//TP3
	GPIO_Init(GPIOC,GPIO_PIN_7,GPIO_MODE_IN_PU_NO_IT		);//NC
	GPIO_Init(GPIOD,GPIO_PIN_1,GPIO_MODE_IN_PU_NO_IT		);//DEBUG
	GPIO_Init(GPIOD,GPIO_PIN_2,GPIO_MODE_IN_PU_IT			);//NC
	GPIO_Init(GPIOD,GPIO_PIN_3,GPIO_MODE_IN_PU_IT			);//NC
	GPIO_Init(GPIOD,GPIO_PIN_4,GPIO_MODE_OUT_PP_LOW_FAST	);//MCO
	GPIO_Init(GPIOD,GPIO_PIN_5,GPIO_MODE_IN_FL_NO_IT		);//P1
	GPIO_Init(GPIOD,GPIO_PIN_6,GPIO_MODE_IN_FL_NO_IT		);//IR
#endif
#ifdef STM8S105
	GPIO_Init(GPIOA,GPIO_PIN_1,GPIO_MODE_OUT_PP_LOW_FAST	);//RELE1
	GPIO_Init(GPIOA,GPIO_PIN_2,GPIO_MODE_OUT_PP_HIGH_FAST	);//hm
	GPIO_Init(GPIOA,GPIO_PIN_4,GPIO_MODE_OUT_PP_LOW_FAST	);//RELE2
	GPIO_Init(GPIOA,GPIO_PIN_5,GPIO_MODE_OUT_PP_LOW_FAST	);//RELE3
	GPIO_Init(GPIOA,GPIO_PIN_6,GPIO_MODE_OUT_PP_LOW_FAST	);//RELE4
																				
	GPIO_Init(GPIOB,GPIO_PIN_0,GPIO_MODE_OUT_PP_LOW_FAST	);//DEC0
	GPIO_Init(GPIOB,GPIO_PIN_1,GPIO_MODE_IN_FL_NO_IT		);//SONDA
	GPIO_Init(GPIOB,GPIO_PIN_2,GPIO_MODE_IN_FL_NO_IT		);//P3
	GPIO_Init(GPIOB,GPIO_PIN_3,GPIO_MODE_IN_FL_NO_IT		);//P2
	GPIO_Init(GPIOB,GPIO_PIN_4,GPIO_MODE_IN_FL_NO_IT		);//P1
#ifdef COMPILAR_PIROLISIS
	GPIO_Init(GPIOB,GPIO_PIN_5,GPIO_MODE_IN_FL_NO_IT		);//IN_POT
#else
	GPIO_Init(GPIOB,GPIO_PIN_5,GPIO_MODE_IN_PU_NO_IT		);//IN_POT
#endif
	GPIO_Init(GPIOB,GPIO_PIN_6,GPIO_MODE_IN_FL_NO_IT		);//P5
	GPIO_Init(GPIOB,GPIO_PIN_7,GPIO_MODE_IN_FL_NO_IT		);//P4
																				
	GPIO_Init(GPIOC,GPIO_PIN_1,GPIO_MODE_OUT_PP_HIGH_FAST	);//am
	GPIO_Init(GPIOC,GPIO_PIN_2,GPIO_MODE_OUT_PP_HIGH_FAST	);//MCO
	GPIO_Init(GPIOC,GPIO_PIN_3,GPIO_MODE_OUT_PP_HIGH_FAST	);//bm
	GPIO_Init(GPIOC,GPIO_PIN_5,GPIO_MODE_OUT_PP_HIGH_FAST	);//cm
	GPIO_Init(GPIOC,GPIO_PIN_6,GPIO_MODE_OUT_PP_HIGH_FAST	);//dm
	GPIO_Init(GPIOC,GPIO_PIN_7,GPIO_MODE_OUT_PP_HIGH_FAST	);//em
																				
	GPIO_Init(GPIOD,GPIO_PIN_0,GPIO_MODE_IN_PU_NO_IT		);//DOOR/TERM	
	GPIO_Init(GPIOD,GPIO_PIN_1,GPIO_MODE_IN_PU_NO_IT		);//SWIM
	GPIO_Init(GPIOD,GPIO_PIN_2,GPIO_MODE_IN_PU_NO_IT		);//SEL0
	GPIO_Init(GPIOD,GPIO_PIN_3,GPIO_MODE_IN_PU_NO_IT		);//SEL1
	GPIO_Init(GPIOD,GPIO_PIN_4,GPIO_MODE_OUT_PP_HIGH_FAST	);//ZUM	
	//GPIO_Init(GPIOD,GPIO_PIN_5,GPIO_MODE_IN_PU_NO_IT		);//SEL2/TX
	GPIO_Init(GPIOD,GPIO_PIN_5,GPIO_MODE_OUT_PP_LOW_FAST	);//SEL2/TX
	GPIO_Init(GPIOD,GPIO_PIN_6,GPIO_MODE_IN_PU_NO_IT		);//SEL3/RX
	GPIO_Init(GPIOD,GPIO_PIN_7,GPIO_MODE_IN_PU_IT			);//SYNC_50HZ
																				
	GPIO_Init(GPIOE,GPIO_PIN_0,GPIO_MODE_OUT_PP_HIGH_FAST	);//km
	GPIO_Init(GPIOE,GPIO_PIN_1,GPIO_MODE_OUT_PP_HIGH_FAST	);//jm
	GPIO_Init(GPIOE,GPIO_PIN_2,GPIO_MODE_OUT_PP_HIGH_FAST	);//im
	GPIO_Init(GPIOE,GPIO_PIN_5,GPIO_MODE_OUT_PP_LOW_FAST	);//DEC1
	GPIO_Init(GPIOE,GPIO_PIN_6,GPIO_MODE_OUT_PP_LOW_FAST	);//DEC2
																				
	GPIO_Init(GPIOG,GPIO_PIN_0,GPIO_MODE_OUT_PP_HIGH_FAST	);//fm
	GPIO_Init(GPIOG,GPIO_PIN_1,GPIO_MODE_OUT_PP_HIGH_FAST	);//gm
#endif
        
//########################################################################################################
//############################### Interrupciones externas (EXTI) #########################################
//########################################################################################################
//	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOA,EXTI_SENSITIVITY_RISE_FALL);
//	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOB,EXTI_SENSITIVITY_RISE_FALL);
//	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOC,EXTI_SENSITIVITY_RISE_FALL);
//	EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOD,EXTI_SENSITIVITY_FALL_ONLY);
	EXTI_SetTLISensitivity(EXTI_TLISENSITIVITY_FALL_ONLY);

//########################################################################################################
//############################## TIMERS: TIM1, TIM2, TIM4 ################################################             
//########################################################################################################
	//TIM1 16 bits 4 canales, 100KHz para el MCO de los touch
	TIM1_DeInit();
	//8MHz/(1+1)=4MHz PeriodoDeseado/2Mhz=100Khz
	TIM1_TimeBaseInit(1,TIM1_COUNTERMODE_UP,22,0);//periodo original Benjamín 11
	TIM1_OC2Init(TIM1_OCMODE_PWM1,TIM1_OUTPUTSTATE_ENABLE,TIM1_OUTPUTNSTATE_ENABLE,1,TIM1_OCPOLARITY_HIGH,
				TIM1_OCNPOLARITY_HIGH,TIM1_OCIDLESTATE_RESET,TIM1_OCNIDLESTATE_RESET);

	TIM1_Cmd(ENABLE); 
	TIM1_CtrlPWMOutputs(ENABLE);
	//16MHz/16=1MHz 1Mhz/5=200Khz 
//	TIM1_TimeBaseInit(16,TIM1_COUNTERMODE_UP,4,0);	
//	TIM1_ITConfig(TIM1_IT_UPDATE,ENABLE);
//	TIM1_Cmd(ENABLE); 
	
//	//TIM2 16 bits 3 canales, reloj de entrada fMASTER=16MHz!!!! con prescaler 1 (debe estar entre 2^0 y 2^7)
//	//Prescaler					Tmínimo(1)						Tmáximo(65535)
//	//1		16MHz/1	 = 16MHz  	 16MHz/(1+1)=   8MHz-->0,125us	 16MHz/(65535+1)=244,1Hz-->  4096us
//	//2		16MHz/2	 =  8MHz	  8MHz/(1+1)=   4MHz-->0,25us	  8MHz/(65535+1)=122,1Hz-->  8192us
//	//4		16MHz/4	 =  4MHz	  4MHz/(1+1)=   2MHz-->0,5us	  4MHz/(65535+1)= 61,0Hz--> 16384us
//	//8		16MHz/8	 =  2MHz	  2MHz/(1+1)=   1MHz-->1us		  2MHz/(65535+1)= 30,5Hz--> 32768us
//	//16	16MHz/16 =  1MHz	  1MHz/(1+1)= 500KHz-->2us		  1MHz/(65535+1)= 15,3Hz--> 65536us
//	//32	16MHz/32 =500KHz	500KHz/(1+1)= 250KHz-->4us		500KHz/(65535+1)=  7,6Hz-->131072us
//	//64	16MHz/64 =250KHz	250KHz/(1+1)= 125KHz-->8us		250KHz/(65535+1)=  3,8Hz-->262144us
//	//128	16MHz/128=125KHz	125KHz/(1+1)=62,5KHz-->16us		125KHz/(65535+1)=  1,9Hz-->524288us
	//Se usa para generar el PWM de 4Khz para el zumbador. 8Mhz/8=1Mhz
	TIM2_DeInit();
	TIM2_TimeBaseInit(TIM2_PRESCALER_8,249);
	//TIM2_ClearFlag(TIM2_FLAG_UPDATE);
	//TIM2_ITConfig(TIM2_IT_UPDATE,ENABLE);
	TIM2_OC1Init(TIM2_OCMODE_PWM1,TIM2_OUTPUTSTATE_ENABLE,124, TIM2_OCPOLARITY_HIGH);
	TIM2_ARRPreloadConfig(ENABLE);
	TIM2_Cmd(DISABLE);
//	TIM2_TimeBaseInit(TIM2_PRESCALER_1,40);
//
//  	/* PWM1 Mode configuration: Channel1 */ 
//  	TIM2_OC1Init(TIM2_OCMODE_PWM1, TIM2_OUTPUTSTATE_ENABLE,5, TIM2_OCPOLARITY_HIGH);
//  	TIM2_OC1PreloadConfig(ENABLE);
//
//  	TIM2_ARRPreloadConfig(ENABLE);
//
//  	/* TIM2 enable counter */
//  	TIM2_Cmd(ENABLE);


	//TIM3 16 bits 3 canales, reloj de entrada fMASTER=16MHz!!!! con prescaler 1 (debe estar entre 2^0 y 2^7)
	TIM3_DeInit();
	TIM3_TimeBaseInit(TIM3_PRESCALER_32,2499);
	//TIM4 8 bits 0 pines, reloj de entrada fMASTER=16MHz!!!! con prescaler 1 (debe estar entre 2^0 y 2^7)
	//Prescaler					Tmínimo(1)						Tmáximo(255)
	//1		16MHz/1	 = 16MHz  	 16MHz/(1+1)=   8MHz-->0,125us	 16MHz/(255+1)=62500Hz-->  16us
	//2		16MHz/2	 =  8MHz	  8MHz/(1+1)=   4MHz-->0,25us	  8MHz/(255+1)=31250Hz-->  32us
	//4		16MHz/4	 =  4MHz	  4MHz/(1+1)=   2MHz-->0,5us	  4MHz/(255+1)=15625Hz-->  64us
	//8		16MHz/8	 =  2MHz	  2MHz/(1+1)=   1MHz-->1us		  2MHz/(255+1)= 7812Hz--> 128us
	//16	16MHz/16 =  1MHz	  1MHz/(1+1)= 500KHz-->2us		  1MHz/(255+1)= 3906Hz--> 256us
	//32	16MHz/32 =500KHz	500KHz/(1+1)= 250KHz-->4us		500KHz/(255+1)= 1953Hz--> 512us
	//64	16MHz/64 =250KHz	250KHz/(1+1)= 125KHz-->8us		250KHz/(255+1)=  976Hz-->1024us
	//128	16MHz/128=125KHz	125KHz/(1+1)=62,5KHz-->16us		125KHz/(255+1)=  488Hz-->2048us
	//1		1MHz/1	 =1MHz	  	  1MHz/(1+1)=  500KHz-->002us	  1MHz/(255+1)=3906Hz-->0,256 ms
	//2		1MHz/2	 =500KHz	500KHz/(1+1)=  250KHz-->004us	500KHz/(255+1)=1953Hz-->0,512 ms
	//4		1MHz/4	 =250KHz	500KHz/(1+1)=  125KHz-->008us	500KHz/(255+1)= 976Hz-->1,024 ms
	//8		1MHz/8	 =500KHz	500KHz/(1+1)= 62,5KHz-->016us	500KHz/(255+1)= 488Hz-->2,048 ms
	//16	1MHz/16	 =500KHz	500KHz/(1+1)=31,25KHz-->032us	500KHz/(255+1)= 244Hz-->4,096 ms
	//32	1MHz/32	 =500KHz	500KHz/(1+1)= 15625Hz-->064us	500KHz/(255+1)= 122Hz-->8,192 ms
	//64	1MHz/64	 =500KHz	500KHz/(1+1)=  7812Hz-->128us	500KHz/(255+1)=  61Hz-->16,384ms
	//128	1MHz/128 =500KHz	500KHz/(1+1)=  3906Hz-->256us	500KHz/(255+1)=30,5Hz-->32,768ms
	//Para 1ms/1KHz-->prescaler 16. 8MHz/32=250KHz, 250KHz/250=1KHz --> contar de 0 a 249
	TIM4_DeInit();

	TIM4_TimeBaseInit(TIM4_PRESCALER_32,249);
	TIM4_ClearFlag(TIM4_FLAG_UPDATE);
	TIM4_ITConfig(TIM4_IT_UPDATE,ENABLE);
	TIM4_Cmd(ENABLE);

//########################################################################################################
//############################### Interrupciones de cualquier tipo #######################################
//########################################################################################################
	//Número más alto es más prioridad. Nivel 2 puede interrumpir a 1 y 0, pero no a nivel 2 y 3 por ejemplo.
	ITC_SetSoftwarePriority(ITC_IRQ_TLI			,ITC_PRIORITYLEVEL_1);//Software interrupt
	ITC_SetSoftwarePriority(ITC_IRQ_AWU         ,ITC_PRIORITYLEVEL_1);//Auto wake up from halt interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_CLK         ,ITC_PRIORITYLEVEL_1);//Clock controller interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_PORTA       ,ITC_PRIORITYLEVEL_1);//Port A external interrupts 
	ITC_SetSoftwarePriority(ITC_IRQ_PORTB       ,ITC_PRIORITYLEVEL_1);//Port B external interrupts 
	ITC_SetSoftwarePriority(ITC_IRQ_PORTC       ,ITC_PRIORITYLEVEL_1);//Port C external interrupts 
	ITC_SetSoftwarePriority(ITC_IRQ_PORTD       ,ITC_PRIORITYLEVEL_1);//Port D external interrupts 
	ITC_SetSoftwarePriority(ITC_IRQ_PORTE       ,ITC_PRIORITYLEVEL_1);//Port E external interrupts 
	ITC_SetSoftwarePriority(ITC_IRQ_SPI         ,ITC_PRIORITYLEVEL_1);//SPI interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_TIM1_OVF    ,ITC_PRIORITYLEVEL_1);//TIM1 update/overflow/underflow/trigger/break interrupt
	ITC_SetSoftwarePriority(ITC_IRQ_TIM1_CAPCOM ,ITC_PRIORITYLEVEL_1);//TIM1 capture/compare interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_TIM2_OVF    ,ITC_PRIORITYLEVEL_1);//TIM2 update /overflow interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_TIM2_CAPCOM ,ITC_PRIORITYLEVEL_1);//TIM2 capture/compare interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_TIM3_OVF    ,ITC_PRIORITYLEVEL_1);//TIM3 update /overflow interrupt
	ITC_SetSoftwarePriority(ITC_IRQ_TIM3_CAPCOM ,ITC_PRIORITYLEVEL_1);//TIM3 update /overflow interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_UART2_TX    ,ITC_PRIORITYLEVEL_1);//USART1 TX interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_UART2_RX    ,ITC_PRIORITYLEVEL_3);//USART1 RX interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_I2C         ,ITC_PRIORITYLEVEL_1);//I2C interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_ADC1        ,ITC_PRIORITYLEVEL_2);//ADC1 interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_TIM4_OVF    ,ITC_PRIORITYLEVEL_3);//TIM4 update /overflow interrupt 
	ITC_SetSoftwarePriority(ITC_IRQ_EEPROM_EEC  ,ITC_PRIORITYLEVEL_1);//Flash interrupt 

//########################################################################################################
//############################################### I2C ####################################################
//########################################################################################################
//	I2C->FREQR 	= 	16;						//Set I2C Freq value (16MHz), reloj que entra al I2C en MHz (1-24) !!!!cambiar si cambia el reloj
//	#define I2C_CCR_VALUE	4
//	I2C->CCRL	=	I2C_CCR_VALUE & I2C_CCRL_CCR;	//Clock control register (Master), Periodo(HL): standard=CCR*tMASTER+CCR*tMASTER, fast(DUTY=0)=CCR*tMASTER+2*CCR*tMASTER, fast(DUTY=1)=9*CCR*tMASTER+16*CCR*tMASTER
//	I2C->CCRH	=	((I2C_CCR_VALUE/256) & I2C_CCRH_CCR)	+	//fMASTER=4MHz, fI2C=400KHz, 4MHz/400KHz=10	DUTY=0-->/3, DUTY=1-->/25, 10/3=3.33333
//					0*I2C_CCRH_DUTY		+	//fI2C=4MHz/4/3=333333Hz
//					0*I2C_CCRH_FS		;	//I2C master mode selection, 1=Fast, 0=Standard
//											//CCRmin=4 si DUTY=0, CCRmin=1 si DUTY=1
//	I2C->TRISER	=	2;						//Maximum rise time in Fast/Standard mode (Master). Número de ciclos de fMASTER +1 de tiempo de subida máxima. Standard:1000ns, Fast: 300ns
//											//300ns*4MHz=1.2-->TRISE=2
//
//	I2C->CR1	= 	1*I2C_CR1_PE		+	//Peripheral enable, ejecutar al final porque hay registros que solo pueden modificar cuando está apagado
//					0*I2C_CR1_NOSTRETCH +	//Clock stretching disable (alargar SCL como esclavo para que el master espere)
//					0*I2C_CR1_ENGC		;	//General call enable
//	I2C->CR2	=	0*I2C_CR2_START		+	//Start generation
//					0*I2C_CR2_STOP		+	//Stop generation
//					1*I2C_CR2_ACK		+	//Acknowledge enable
//					0*I2C_CR2_POS		+	//Acknowledge position, 0=bit ACK se aplica al byte actual, 1=al siguiente
//					0*I2C_CR2_SWRST		;	//Software reset
//
//	#ifdef I2C_slave_7Bits_Address
//	I2C->OARL 	=	I2C_ADDRESS_PLACA_FUENTE;	//Own address register L, bit 0 solo se usa con dirección de 10 bits
//	I2C->OARH 	=	0*I2C_OARH_ADDMODE 	+	//0=7 bits dirección, 1=10 bits
//					1*I2C_OARH_ADDCONF	;	//poner siempre a 1
//	#endif
//	#ifdef I2C_slave_10Bits_Address
//	I2C->OARL 	=	(I2C_ADDRESS_PLACA_FUENTE & 0xFF);	//Own address register L, bit 0 solo se usa con dirección de 10 bits
//	I2C->OARH 	= 	1*I2C_OARH_ADDMODE 	+	//0=7 bits dirección, 1=10 bits
//					1*I2C_OARH_ADDCONF	+	//poner siempre a 1
//					((I2C_ADDRESS_PLACA_FUENTE >> 7) & I2C_OARH_ADD);	// Set 10bits address mode and address MSB
//	#endif
//	//I2C_SR1_TXE 	Data register empty
//	//I2C_SR1_RXNE 	Data register not empty
//	//I2C_SR1_STOPF Stop detection (Slave), se borra leyendo SR1 y escribiendo SR2
//	//I2C_SR1_ADD10 10-bit header sent (master)
//	//I2C_SR1_BTF 	Byte transfer finished
//	//I2C_SR1_ADDR 	Address sent (master) o Address matched (slave)
//	//I2C_SR1_SB	Start Bit (Master)
//	//I2C_SR2_WUFH 	Wakeup from Halt
//	//I2C_SR2_OVR 	Overrun/underrun
//	//I2C_SR2_AF 	Acknowledge failure
//	//I2C_SR2_ARLO 	Arbitration lost (master)
//	//I2C_SR2_BERR	Bus error
//	//I2C_SR3_GENCALL General call header 
//	//I2C_SR3_TRA	Transmitter/receiver
//	//I2C_SR3_BUSY	Bus busy
//	//I2C_SR3_MSL	Master/Slave
//	I2C->ITR	=	0*I2C_ITR_ITBUFEN	+ 	//Buffer interrupt enable, TXE Y RXNE generan interrupción
//					0*I2C_ITR_ITEVTEN 	+	//Event interrupt enable, genera interrupción con flags: Master(SB,ADD10,ADDR), Slave(ADDR,STOPF), BTF(sin TXE ni RXNE), TXE(con ITBUFEN), WUFH
//					0*I2C_ITR_ITERREN	;   //Error interrupt enable, genera interrupción con flags: BERR, ARLO, AF, OVR
//	I2C_DeInit();
//	I2C_Init(400000,SLAVE_ADDRESS,I2C_DUTYCYCLE_16_9,I2C_ACK_CURR,I2C_ADDMODE_7BIT,4);//fI2C=400KHz, address, 16:9 o 1:2, ACK este o siguiente byte, 7 o 10 bits dirección, 4MHz entrada

//########################################################################################################
//################################### ADC Analog/digital converter #######################################             
//########################################################################################################
	//Medida de tensión, corriente y temperatura.
	//La frecuencia del ADC debe estar entre 1MHz y 4MHz (6MHz a 5v)
	//Cada conversión cuesta 14 ciclos de reloj ADC:
	//
//#ifdef STM8S003
	ADC1_DeInit();

	
    ADC1->CR2 =	ADC1_ALIGN_RIGHT+	//alineación RIGHT (------98 76543210) o LEFT (98765432 ------10)
    			0*ADC1_CR2_EXTTRIG+	//external trigger enable
    			ADC1_EXTTRIG_TIM+	//TIM1_TRGO o ADC_ETR
    			0*ADC1_CR2_SCAN;	//Modo SCAN: convierte de canal 0 a canal seleccionado con resultado en buffer
	ADC1->CR1 = ADC1_CONVERSIONMODE_SINGLE +	//MODO CONTINUO/SINGLE
				0*ADC1_CR1_ADON+
				ADC1_PRESSEL_FCPU_D6;			//PRESCALER fMASTER(8MHz!!!!) /2 /3 /4 /6 /8 /10 /12 /18. 8/6=1'333MHz
    ADC1->CSR = 0*ADC1_CSR_EOC	+				//Borrar flag de conversión anterior
				0*ADC1_CSR_AWD	+				//Borrar flag de watchdog anterior
    			1*ADC1_IT_EOCIE	+				//Habilitar interrupción EndOfConversion
    			0*ADC1_IT_AWDIE	+				//Deshabilitar interrupción de watchdog
    			(ADC1_CSR_CH & ADC1_CHANNEL_TOUCH);
	ADC1->TDRH=0;//Siempre 0 porque no hay canales>7
	ADC1->TDRL= (0x01 << ADC1_CHANNEL_TOUCH);	//Deshabilitar la entrada digital de los pines analógicos para que no consuma;

#ifdef COMPILAR_PIROLISIS
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL1,DISABLE);
#endif
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL2,DISABLE);
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL3,DISABLE);
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL4,DISABLE);
#ifdef COMPILAR_PIROLISIS
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL5,DISABLE);
#endif
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL6,DISABLE);
	ADC1_SchmittTriggerConfig(ADC1_SCHMITTTRIG_CHANNEL7,DISABLE);

    ADC1->CR1 |= ADC1_CR1_ADON;	//El primer ADON=1 activa el conversor, hay que esperar el tiempo de 1 conversión para poder usarlo
    ADC1->CR1 |= ADC1_CR1_ADON;	//El segundo ADON=1 inicia la conversión
//#endif
	

	
//	ADC1_AWDChannelConfig
//	ADC1_ClearFlag
//	ADC1_ClearITPendingBit
//	ADC1_Cmd
//	ADC1_ConversionConfig
//	ADC1_DataBufferCmd
//	ADC1_DeInit
//	ADC1_ExternalTriggerConfig
//	ADC1_GetAWDChannelStatus
//	ADC1_GetBufferValue
//	ADC1_GetConversionValue
//	ADC1_GetFlagStatus
//	ADC1_GetITStatus
//	ADC1_Init
//	ADC1_IRQHandler
//	ADC1_ITConfig
//	ADC1_PrescalerConfig
//	ADC1_ScanModeCmd
//	ADC1_SchmittTriggerConfig
//	ADC1_SetHighThreshold
//	ADC1_SetLowThreshold
//	ADC1_StartConversion
  
//########################################################################################################
//############################################### USART1 #################################################
//########################################################################################################
	//Hay que escribir BRR2 antes que BRR1
	//16000000/19200=833=0x0341-->BRR1=0x34, BRR2=01
//	UART1->BRR2=(((16000000/1200)>>8)&0xF0)|((16000000/1200)&0x0F);	//BaudRate[15:12]BaudRate[3:0]
//	UART1->BRR1=(((16000000/1200)>>4)&0xFF);							//BaudRate[11..4]
//
//	UART1->CR3=	0*UART1_CR3_LINEN	+//LIN enable
//				UART1_STOPBITS_1	+//
//				0*UART1_CR3_CKEN	+//sclk pin clock enable
//				0*UART1_CR3_CPOL	+//clock parity, valor en estado idle
//				0*UART1_CR3_CPHA	+//clock phase, captura en flanco 0=1º, 1=2º
//				0*UART1_CR3_LBCL	;//Last bit clock pulse, habilita el reloj para el último bit (MSB)
//
//	//CR2 se debe configurar después de CR3 para que TEN y REN estén a 0 cuando se escribe CR3
//	UART1->CR2=	0*UART1_CR2_TIEN	+//Transmitter interrupt enable
//				0*UART1_CR2_TCIEN	+//Transmission complete interrupt enable
//				1*UART1_CR2_RIEN	+//Receiver interrupt enable
//				0*UART1_CR2_ILIEN	+//IDLE Line interrupt enable
//				0*UART1_CR2_TEN		+//Transmitter enable
//				1*UART1_CR2_REN		+//Receiver enable
//				0*UART1_CR2_RWU		+//Receiver wakeup
//				0*UART1_CR2_SBK		;//Send break
//
//	UART1->CR1=	0*UART1_CR1_R8		+//Receive data bit 8
//				1*UART1_CR1_T8		+//Transmit data bit 8
//				0*UART1_CR1_UARTD	+//UART Disable
//				0*UART1_CR1_M		+//Word length, 0=8bits, 1=9bits
//				0*UART1_CR1_WAKE	+//Wakeup method, 0=idle line, 1=address mark
//				0*UART1_CR1_PCEN	+//Parity control enable
//				0*UART1_CR1_PS		+//Parity selection, 0=par, 1=impar
//    			0*UART1_CR1_PIEN	;//Parity interrupt enable
//	//Hay más registros que se usan para LIN y SmartCard, por eso no se configuran en esta aplicación

	UART2_DeInit();
	//UART2_Init((uint32_t)9600, UART2_WORDLENGTH_8D,UART2_STOPBITS_1,UART2_PARITY_EVEN,UART2_SYNCMODE_CLOCK_DISABLE,UART2_MODE_TXRX_ENABLE);
	UART2_Init((uint32_t)9600, UART2_WORDLENGTH_8D,UART2_STOPBITS_1,UART2_PARITY_NO,UART2_SYNCMODE_CLOCK_DISABLE,UART2_MODE_TXRX_ENABLE);
	UART2_ITConfig(UART2_IT_RXNE,ENABLE);
	UART2_ITConfig(UART2_IT_TXE,DISABLE);
	UART2_Cmd(ENABLE);

//########################################################################################################
//############################## WWDG Window WatchDog (con SYSCLK) #######################################             
//########################################################################################################
	//WWDG es un contador hacia atrás de 6 bits que cuenta con el reloj de la CPU (1MHz!!!!!) con prescaler 12288
	//El contador se recarga con un valor alto que se va decrementando. El bit 6 debe estar siempre a 1 en el contador y el window
	//El tiempo antes de reset es proporcional a este valor.
	//El timeout máximo es: 1MHz/12288/2^6=1,27Hz=786ms, 2MHz/12288/2^6=2,5Hz=393ms, 197ms@4MHz, 98ms@8MHz, 49ms@16MHz
	//TimeoutWatchdog=((COUNTER_INIT & CTEBITCLR6)+1)*1step=(COUNTER_INIT+1)*(12288/1Mhz)=60ms
	//COUNTER_INIT=1MHz/12288*60ms-1=3,88 --> COUNTER_INIT=4 --> TimeoutWatchdog=(4+1)*12288/1MHz=61.4ms
	//Hay un valor window configurable, el contador se debe recargar cuando es menor que este window.
	//TiempoVentanaProhibida=(COUNTER_INIT-WINDOW_VALUE+1)*1step=(COUNTER_INIT-WINDOW_VALUE+1)*12288/1MHz=30ms
	//WINDOW_VALUE=COUNTER_INIT+1-30ms*1MHz/12288=4+1-2.44=2.56 TiempoVentanaProhibida=(4-2+1)*12288/1MHz=36.8ms
	//TiempoVentanaPermitida=WINDOW_VALUE*12288/1MHz=2*12288/1MHz=24.5ms
	#define WWDG_COUNTER_INIT 4
	#define WWDG_WINDOW_VALUE 2
#if 0	//no poner porque se configura en el bootloader
	#ifdef NDEBUG	//no usar mientras se depura
	WWDG_Init(WWDG_COUNTER_INIT,WWDG_WINDOW_VALUE);
	#endif
#endif
	FLASH_DeInit();
}

/**
  * @brief  Measure the LSI frequency using timer IC1 and update the calibration registers.
  * @note   It is recommended to use a timer clock frequency of at least 10MHz in order 
	*         to obtain a better in the LSI frequency measurement.
	* @param  None
  * @retval None
  */
uint32_t LSIMeasurment(void)
{//!!!!!!!!!!solo funciona con fCPU>=4MHz y es conveniente fMASTER=16MHz para tener precisión

	uint32_t lsi_freq_hz=0;
	uint32_t fmaster 	=0;
	uint16_t ICValue1 	=0;
	uint16_t ICValue2 	=0;
	uint8_t c;

	/* Get master frequency */
	fmaster = CLK_GetClockFreq();

	/* Enable the LSI measurement: LSI clock connected to timer Input Capture 1 */
	AWU->CSR |= AWU_CSR_MSR;

#if defined (STM8S903) || defined (STM8S103) || defined (STM8S003)
	/* Measure the LSI frequency with TIMER Input Capture 1 */

	//Habilitar captura del reloj LSI (que está conectado al canal 1 de TIM1) cada 8 flancos de subida
	TIM1_ICInit(TIM1_CHANNEL_1,TIM1_ICPOLARITY_RISING,TIM1_ICSELECTION_DIRECTTI,TIM1_ICPSC_DIV8,0);

	TIM1_Cmd(ENABLE);//Habilitar timer

	for(c=0;c<3;c++)
	{//Medir varias veces para que ya esté estabilizado en la última medida
		while((TIM1->SR1 & TIM1_FLAG_CC1) != TIM1_FLAG_CC1);
		ICValue1 = ICValue2;
		ICValue2 = TIM1_GetCapture1();
		TIM1_ClearFlag(TIM1_FLAG_CC1);
	}

	/* Disable IC1 input capture */
	TIM1->CCER1 &= (uint8_t)(~TIM1_CCER1_CC1E);
	/* Disable timer2 */
	TIM1_Cmd(DISABLE);
  
#else  
	/* Measure the LSI frequency with TIMER Input Capture 1 */

	/* Capture only every 8 events!!! */
	/* Enable capture of TI1 */
	TIM3_ICInit(TIM3_CHANNEL_1, TIM3_ICPOLARITY_RISING, TIM3_ICSELECTION_DIRECTTI, TIM3_ICPSC_DIV8, 0);

	/* Enable TIM3 */
	TIM3_Cmd(ENABLE);

	for(c=0;c<3;c++)
	{//Medir varias veces para que ya esté estabilizado en la última medida
		while ((TIM3->SR1 & TIM3_FLAG_CC1) != TIM3_FLAG_CC1);
		ICValue1 = ICValue2;
		ICValue2 = TIM3_GetCapture1();
		TIM3_ClearFlag(TIM3_FLAG_CC1);
	}
	/* Disable IC1 input capture */
	TIM3->CCER1 &= (uint8_t)(~TIM3_CCER1_CC1E);
	/* Disable timer3 */
	TIM3_Cmd(DISABLE);
#endif /* STM8S903 || STM8S103*/

	/* Compute LSI clock frequency */
	lsi_freq_hz = (8 * fmaster) / (ICValue2 - ICValue1);

	/* Disable the LSI measurement: LSI clock disconnected from timer Input Capture 1 */
	AWU->CSR &= (uint8_t)(~AWU_CSR_MSR);

	return (lsi_freq_hz);
}