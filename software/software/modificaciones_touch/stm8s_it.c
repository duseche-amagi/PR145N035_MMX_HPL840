/**
  ******************************************************************************
  * @file     stm8s_it.c
  * @author   MCD Application Team
  * @version  V2.1.0
  * @date     18-November-2011
  * @brief    Main Interrupt Service Routines.
  *           This file provides template for all peripherals interrupt service
  *           routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "compiler.h"
#include "iodefine.h"
#include "stm8s_it.h"
#include "main.h"
#include "keyb.h"
#include "touch.h"
#include "sci.h"
#include "hora.h"
#include "display.h"
#include "ad.h"
#include "io.h"

//uint8_t TimerRebotes;
uint8_t Timer1ms;
uint8_t TouchActual;
//uint8_t MCOActual;

//uint8_t Contador;
/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/* Public functions ----------------------------------------------------------*/
#ifndef NDEBUG	//1 para depurar interrupciones, 0 para quitarlo
	uint8_t ContadorDebug;
	void Debug(void)
	{
  		ContadorDebug++;
	}
#else
	#define Debug()
#endif

//al número de touch se le suman dos canales: el de la sonda de temperatura y el del selector de temperatura
const uint8_t ADCScan[NUMERO_CANALES_AD]=
{
#ifdef COMPILAR_PIROLISIS
	#ifdef COMPILAR_5_TECLAS	
		ADC1_CHANNEL_7,
		ADC1_CHANNEL_6,
		ADC1_CHANNEL_5,
		ADC1_CHANNEL_4,
		ADC1_CHANNEL_3,
		ADC1_CHANNEL_2,
		ADC1_CHANNEL_1
	#endif
	#ifdef COMPILAR_3_TECLAS    
		ADC1_CHANNEL_3,//P2
		ADC1_CHANNEL_2,//P3
		ADC1_CHANNEL_7,//P4	
		ADC1_CHANNEL_1,//SONDA
		ADC1_CHANNEL_5,//lectura dummy
		ADC1_CHANNEL_5,//lectura dummy
		ADC1_CHANNEL_5//POTENCIOMETRO
	#endif
#else
	#ifdef COMPILAR_5_TECLAS	
		ADC1_CHANNEL_7,
		ADC1_CHANNEL_6,
		ADC1_CHANNEL_5,
		ADC1_CHANNEL_4,
		ADC1_CHANNEL_3,
		ADC1_CHANNEL_2,
		ADC1_CHANNEL_1
	#endif
	#ifdef COMPILAR_3_TECLAS	
		ADC1_CHANNEL_3,//P2
		ADC1_CHANNEL_2,//P3
		ADC1_CHANNEL_7//P4
	#endif
#endif
};
	
#ifdef _COSMIC_
/**
  * @brief Dummy Interrupt routine
  * @par Parameters:
  * None
  * @retval
  * None
*/
INTERRUPT_HANDLER(NonHandledInterrupt, 25)
{
	Debug();
}
#endif /*_COSMIC_*/

/**
  * @brief TRAP Interrupt routine
  * @param  None
  * @retval None
*/
INTERRUPT_HANDLER_TRAP(TRAP_IRQHandler)
{
	Debug();
}

/**
  * @brief Top Level Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(TLI_IRQHandler, 0)
{
	Interrupcion50Hz60Hz();
	if(f_InicioLecturaAD && !f_ValorInstantaneoActualizado){f_InicioLecturaAD=0;LeeAD(ADC1_CHANNEL_3);}
	Debug();
}

/**
  * @brief Auto Wake Up Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(AWU_IRQHandler, 1)
{
	AWU_GetFlagStatus();//Leer flag de interrupción para que se borre
	Debug();
}
/**
  * @brief Clock Controller Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(CLK_IRQHandler, 2)
{
	Debug();
}

/**
  * @brief External Interrupt PORTA Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EXTI_PORTA_IRQHandler, 3)//Interrupción PUL1, PUL2, PUL3
{
	Debug();
}

/**
  * @brief External Interrupt PORTB Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EXTI_PORTB_IRQHandler, 4)
{
	Debug();
}

/**
  * @brief External Interrupt PORTC Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EXTI_PORTC_IRQHandler, 5)//Interrupción PUL6
{
	Debug();
}

/**
  * @brief External Interrupt PORTD Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EXTI_PORTD_IRQHandler, 6)//Interrupción PUL4, PUL5
{
	Debug();
}

/**
  * @brief External Interrupt PORTE Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EXTI_PORTE_IRQHandler, 7)
{
	Debug();

}

#ifdef STM8S903
/**
  * @brief External Interrupt PORTF Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(EXTI_PORTF_IRQHandler, 8)
 {
	Debug();
 }
#endif /*STM8S903*/

#if defined (STM8S208) || defined (STM8AF52Ax)
/**
  * @brief CAN RX Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(CAN_RX_IRQHandler, 8)
 {
	Debug();
 }

/**
  * @brief CAN TX Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(CAN_TX_IRQHandler, 9)
 {
	Debug();
 }
#endif /*STM8S208 || STM8AF52Ax */

/**
  * @brief SPI Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(SPI_IRQHandler, 10)
{
	Debug();
}

/**
  * @brief Timer1 Update/Overflow/Trigger/Break Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(TIM1_UPD_OVF_TRG_BRK_IRQHandler, 11)
{
//	TIM1_ClearITPendingBit(TIM1_IT_UPDATE);//Borrar flag que ha causado la interrupción
//	if(f_ON){f_ON=0;MCO_1();}
//	else	{f_ON=1;MCO_0();}
//	if(--Contador==0){TIM1_Cmd(DISABLE);}
	Debug();
}

/**
  * @brief Timer1 Capture/Compare Interrupt routine.
  * @param  None
  * @retval None
  */

INTERRUPT_HANDLER(TIM1_CAP_COM_IRQHandler, 12)//Interrupción de todos los canales de TIM1
{
	Debug();
}

#ifdef STM8S903
/**
  * @brief Timer5 Update/Overflow/Break/Trigger Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM5_UPD_OVF_BRK_TRG_IRQHandler, 13)
 {
	Debug();
 }

/**
  * @brief Timer5 Capture/Compare Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM5_CAP_COM_IRQHandler, 14)
 {
	Debug();
 }

#else /*STM8S208, STM8S207, STM8S105 or STM8S103 or STM8AF62Ax or STM8AF52Ax or STM8AF626x */
/**
  * @brief Timer2 Update/Overflow/Break Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM2_UPD_OVF_BRK_IRQHandler, 13)
 {
	TIM2->SR1&=TIM2_SR1_UIF;
	Debug();
 }

/**
  * @brief Timer2 Capture/Compare Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM2_CAP_COM_IRQHandler, 14)
 {
	Debug();
 }
#endif /*STM8S903*/

#if defined (STM8S208) || defined(STM8S207) || defined(STM8S007) || defined(STM8S105) || \
    defined(STM8S005) ||  defined (STM8AF62Ax) || defined (STM8AF52Ax) || defined (STM8AF626x)
/**
  * @brief Timer3 Update/Overflow/Break Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM3_UPD_OVF_BRK_IRQHandler, 15)
 {
    TIM3->SR1=0;//Borrar flag que ha causado la interrupción
    TIM3_ITConfig(TIM3_IT_UPDATE,DISABLE);
    TIM3_Cmd(DISABLE);
#ifdef COMPILAR_5_TECLAS											
    LeeAD(ADC1_CHANNEL_7);
#endif
#ifdef COMPILAR_3_TECLAS
    LeeAD(ADC1_CHANNEL_3);
#endif
        Debug();
 }

/**
  * @brief Timer3 Capture/Compare Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM3_CAP_COM_IRQHandler, 16)
 {
	Debug();
 }
#endif /*STM8S208, STM8S207 or STM8S105 or STM8AF62Ax or STM8AF52Ax or STM8AF626x */

#if defined (STM8S208) || defined(STM8S207) || defined(STM8S007) || defined(STM8S103) || \
    defined(STM8S003) ||  defined (STM8AF62Ax) || defined (STM8AF52Ax) || defined (STM8S903)
/**
  * @brief UART1 TX Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(UART1_TX_IRQHandler,17)
{
	Debug();
}

/**
  * @brief UART1 RX Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(UART1_RX_IRQHandler, 18)
{
	Debug();
}
#endif /*STM8S208 or STM8S207 or STM8S103 or STM8S903 or STM8AF62Ax or STM8AF52Ax */

/**
  * @brief I2C Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(I2C_IRQHandler, 19)
{
	Debug();
}

#if defined(STM8S105) || defined(STM8S005) ||  defined (STM8AF626x)
/**
  * @brief UART2 TX interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(UART2_TX_IRQHandler, 20)
 {
  	if (FrenteBufferTX!=ColaBufferTX)
	{//Si hay datos en el buffer se envían 1 y se incrementa la cola del buffer
			UART2->DR=(BufferTX[ColaBufferTX++]);
			if (ColaBufferTX>=SIZE_BUFFER_TX)
			ColaBufferTX=0;
	}
	else //Si no hay datos se deshabilita la interrupción de transmisión
		UART2_ITConfig(UART2_IT_TXE,DISABLE);
  	Debug();
 }

/**
  * @brief UART2 RX interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(UART2_RX_IRQHandler, 21)
 {
  	(void)UART2->SR;
	BufferRX[FrenteBufferRX]=UART2->DR;
	//if((Estado & (SCI2S1_OR_MASK|SCI2S1_NF_MASK|SCI2S1_FE_MASK|SCI2S1_PF_MASK))==0)
	{
		FrenteBufferRX++;
		if (FrenteBufferRX>=SIZE_BUFFER_RX)
			FrenteBufferRX=0;
	}
  	Debug();
 }
#endif /* STM8S105 or STM8AF626x */

#if defined(STM8S207) || defined(STM8S007) || defined(STM8S208) || defined (STM8AF52Ax) || defined (STM8AF62Ax)
/**
  * @brief UART3 TX interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(UART3_TX_IRQHandler, 20)
 {
  	Debug();
 }

/**
  * @brief UART3 RX interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(UART3_RX_IRQHandler, 21)
 {
  	Debug();
 }
#endif /*STM8S208 or STM8S207 or STM8AF52Ax or STM8AF62Ax */

#if defined(STM8S207) || defined(STM8S007) || defined(STM8S208) || defined (STM8AF52Ax) || defined (STM8AF62Ax)
/**
  * @brief ADC2 interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(ADC2_IRQHandler, 22)
 {
  	Debug();
 }
#else /*STM8S105, STM8S103 or STM8S903 or STM8AF626x */
/**
  * @brief ADC1 interrupt routine.
  * @par Parameters:
  * None
  * @retval
  * None
  */
uint8_t NumeroMedidasTouch;
uint16_t ValorADCanterior[NUMERO_CANALES_AD];
INTERRUPT_HANDLER(ADC1_IRQHandler, 22)
{//Copiar los datos del buffer del ADC a RAM
	uint16_t i;
	uint8_t c;
	ADC1_ClearITPendingBit(ADC1_IT_EOC);
	i=ADC1_GetConversionValue();
//--------Inicio limitador de picos, impide un cambio mayor que X unidades entre 2 medidas consecutivas
//	#define VARMAX 5	//Si la diferencia respecto a la medida anterior supera este valor limita el cambio a este valor.
//	if (ValorADCanterior[TouchActual]!=0)
//		if (i>ValorADCanterior[TouchActual]){if (i-ValorADCanterior[TouchActual]>VARMAX)i=ValorADCanterior[TouchActual]+VARMAX;}else
//		if (i<ValorADCanterior[TouchActual]){if (ValorADCanterior[TouchActual]-i>VARMAX)i=ValorADCanterior[TouchActual]-VARMAX;}
//	ValorADCanterior[TouchActual]=i;
//--------Fin limitador de picos
	if (ValorInstantaneoADC0[TouchActual]>i)
		ValorInstantaneoADC0[TouchActual]=i;//Guardar el valor mínimo medido para evitar el ruido de las microondas	
//	ValorInstantaneoADC0[TouchActual]=i;
	if((NumeroMedidasTouch<NUMERO_MEDIDAS) && !f_ValorInstantaneoActualizado)
	{
		TouchActual++;
		if(TouchActual>=NUMERO_CANALES_AD)
		{
			TouchActual=0;
			NumeroMedidasTouch++;
		}
		//ADC1_ConversionConfig(ADC1_CONVERSIONMODE_SINGLE,ADCScan[TouchActual],ADC1_ALIGN_RIGHT);
		c=ADC1->CSR;
		c&=B11110000;
		c+=ADCScan[TouchActual];
	    ADC1->CSR = c;
		ADC1->CR1 |= ADC1_CR1_ADON;
	}		
	else
	{
		NumeroMedidasTouch=0;
		TouchActual=0;
		f_ValorInstantaneoActualizado=1;
//		if(++MCOActual>4){MCOActual=0;f_ValorInstantaneoActualizado=1;}
//		TIM1_DeInit();
//		switch(MCOActual)
//		{
//			case 0:TIM1_TimeBaseInit(3,TIM1_COUNTERMODE_UP,11,0);break;
//			case 1:TIM1_TimeBaseInit(3,TIM1_COUNTERMODE_UP,12,0);break;
//			case 2:TIM1_TimeBaseInit(3,TIM1_COUNTERMODE_UP,13,0);break;
//			case 3:TIM1_TimeBaseInit(3,TIM1_COUNTERMODE_UP,14,0);break;
//			case 4:TIM1_TimeBaseInit(3,TIM1_COUNTERMODE_UP,15,0);break;
//		}
//		TIM1_OC2Init(TIM1_OCMOºDE_PWM1,TIM1_OUTPUTSTATE_ENABLE,TIM1_OUTPUTNSTATE_ENABLE,1,TIM1_OCPOLARITY_HIGH,
//				TIM1_OCNPOLARITY_HIGH,TIM1_OCIDLESTATE_RESET,TIM1_OCNIDLESTATE_RESET);
//		TIM1_Cmd(ENABLE); 
//		TIM1_CtrlPWMOutputs(ENABLE);
//		f_InicioLecturaAD=1;
	}
	Debug();
}
#endif /*STM8S208 or STM8S207 or STM8AF52Ax or STM8AF62Ax */

#ifdef STM8S903
/**
  * @brief Timer6 Update/Overflow/Trigger Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM6_UPD_OVF_TRG_IRQHandler, 23)
 {
	Debug();
 }
#else /*STM8S208, STM8S207, STM8S105 or STM8S103 or STM8AF52Ax or STM8AF62Ax or STM8AF626x */
/**
  * @brief Timer4 Update/Overflow Interrupt routine.
  * @param  None
  * @retval None
  */
 INTERRUPT_HANDLER(TIM4_UPD_OVF_IRQHandler, 23)
 {
	TIM4->SR1=0;//Borrar flag que ha causado la interrupción
	//Timer1ms++;
	if(++Timer1ms>=20)
	{
		Timer1ms=0;
		Interrupcion20ms();
	}
	Interrupcion1ms();
	InterrupcionDisplayX();
#ifndef COMPILAR_PIROLISIS
	IO();
#endif
	Debug();
 }
#endif /*STM8S903*/

/**
  * @brief Eeprom EEC Interrupt routine.
  * @param  None
  * @retval None
  */
INTERRUPT_HANDLER(EEPROM_EEC_IRQHandler, 24)
{
	Debug();
}

/**
  * @}
  */

/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/