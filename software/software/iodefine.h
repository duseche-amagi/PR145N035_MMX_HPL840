#include "compiler.h"
#include "conmutador.h"

#ifndef IODEFINE_H
#define IODEFINE_H

#define	RELE1_0()	(GPIO_WriteLow(GPIOA,GPIO_PIN_1))			
#define	hm_0()		(GPIO_WriteLow(GPIOA,GPIO_PIN_2))		
#define	RELE2_0()	(GPIO_WriteLow(GPIOA,GPIO_PIN_4))			
#define	RELE3_0()	(GPIO_WriteLow(GPIOA,GPIO_PIN_5))			
#define	RELE4_0()	(GPIO_WriteLow(GPIOA,GPIO_PIN_6))			
#define	DEC0_0()	(GPIO_WriteLow(GPIOB,GPIO_PIN_0))		
#define	SONDA_0()	(GPIO_WriteLow(GPIOB,GPIO_PIN_1))			
#define	P3_0()		(GPIO_WriteLow(GPIOB,GPIO_PIN_2))			
#define	P2_0()		(GPIO_WriteLow(GPIOB,GPIO_PIN_3))		
#define	P1_0()		(GPIO_WriteLow(GPIOB,GPIO_PIN_4))		
#define	IN_POT_0()	(GPIO_WriteLow(GPIOB,GPIO_PIN_5))		
#define	P5_0()		(GPIO_WriteLow(GPIOB,GPIO_PIN_6))		
#define	P4_0()		(GPIO_WriteLow(GPIOB,GPIO_PIN_7))		
#define	am_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_1))		
#define	MCO_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_2))		
#define	bm_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_3))		
#define	cm_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_5))		
#define	dm_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_6))		
#define	em_0()		(GPIO_WriteLow(GPIOC,GPIO_PIN_7))		
#define	DOOR_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_0))			
#define	SWIM_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_1))			
#define	SEL0_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_2))			
#define	SEL1_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_3))			
#define	ZUM_0()		(GPIO_WriteLow(GPIOD,GPIO_PIN_4))		
#define	SEL2_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_5))			
#define	SEL3_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_6))			
#define	SYNC50_0()	(GPIO_WriteLow(GPIOD,GPIO_PIN_7))			
#define	km_0()		(GPIO_WriteLow(GPIOE,GPIO_PIN_0))		
#define	jm_0()		(GPIO_WriteLow(GPIOE,GPIO_PIN_1))		
#define	im_0()		(GPIO_WriteLow(GPIOE,GPIO_PIN_2))		
#define	DEC1_0()	(GPIO_WriteLow(GPIOE,GPIO_PIN_5))		
#define	DEC2_0()	(GPIO_WriteLow(GPIOE,GPIO_PIN_6))		
#define	fm_0()		(GPIO_WriteLow(GPIOG,GPIO_PIN_0))		
#define	gm_0()		(GPIO_WriteLow(GPIOG,GPIO_PIN_1))		
		
#define	RELE1_1()	(GPIO_WriteHigh(GPIOA,GPIO_PIN_1))				
#define	hm_1()		(GPIO_WriteHigh(GPIOA,GPIO_PIN_2))			
#define	RELE2_1()	(GPIO_WriteHigh(GPIOA,GPIO_PIN_4))				
#define	RELE3_1()	(GPIO_WriteHigh(GPIOA,GPIO_PIN_5))				
#define	RELE4_1()	(GPIO_WriteHigh(GPIOA,GPIO_PIN_6))				
#define	DEC0_1()	(GPIO_WriteHigh(GPIOB,GPIO_PIN_0))			
#define	SONDA_1()	(GPIO_WriteHigh(GPIOB,GPIO_PIN_1))				
#define	P3_1()		(GPIO_WriteHigh(GPIOB,GPIO_PIN_2))				
#define	P2_1()		(GPIO_WriteHigh(GPIOB,GPIO_PIN_3))			
#define	P1_1()		(GPIO_WriteHigh(GPIOB,GPIO_PIN_4))			
#define	IN_POT_1()	(GPIO_WriteHigh(GPIOB,GPIO_PIN_5))			
#define	P5_1()		(GPIO_WriteHigh(GPIOB,GPIO_PIN_6))			
#define	P4_1()		(GPIO_WriteHigh(GPIOB,GPIO_PIN_7))			
#define	am_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_1))			
#define	MCO_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_2))			
#define	bm_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_3))			
#define	cm_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_5))			
#define	dm_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_6))			
#define	em_1()		(GPIO_WriteHigh(GPIOC,GPIO_PIN_7))			
#define	DOOR_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_0))				
#define	SWIM_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_1))				
#define	SEL0_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_2))				
#define	SEL1_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_3))				
#define	ZUM_1()		(GPIO_WriteHigh(GPIOD,GPIO_PIN_4))			
#define	SEL2_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_5))				
#define	SEL3_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_6))				
#define	SYNC50_1()	(GPIO_WriteHigh(GPIOD,GPIO_PIN_7))				
#define	km_1()		(GPIO_WriteHigh(GPIOE,GPIO_PIN_0))			
#define	jm_1()		(GPIO_WriteHigh(GPIOE,GPIO_PIN_1))			
#define	im_1()		(GPIO_WriteHigh(GPIOE,GPIO_PIN_2))			
#define	DEC1_1()	(GPIO_WriteHigh(GPIOE,GPIO_PIN_5))			
#define	DEC2_1()	(GPIO_WriteHigh(GPIOE,GPIO_PIN_6))			
#define	fm_1()		(GPIO_WriteHigh(GPIOG,GPIO_PIN_0))			
#define	gm_1()		(GPIO_WriteHigh(GPIOG,GPIO_PIN_1))			

#define	RELE1	(GPIO_ReadInputPin(GPIOA,GPIO_PIN_1))					
#define	hm		(GPIO_ReadInputPin(GPIOA,GPIO_PIN_2))				
#define	RELE2	(GPIO_ReadInputPin(GPIOA,GPIO_PIN_4))					
#define	RELE3	(GPIO_ReadInputPin(GPIOA,GPIO_PIN_5))					
#define	RELE4	(GPIO_ReadInputPin(GPIOA,GPIO_PIN_6))					
#define	DEC0	(GPIO_ReadInputPin(GPIOB,GPIO_PIN_0))				
#define	SONDA	(GPIO_ReadInputPin(GPIOB,GPIO_PIN_1))					
#define	P3		(GPIO_ReadInputPin(GPIOB,GPIO_PIN_2))					
#define	P2		(GPIO_ReadInputPin(GPIOB,GPIO_PIN_3))				
#define	P1		(GPIO_ReadInputPin(GPIOB,GPIO_PIN_4))				
#define	IN_POT	(GPIO_ReadInputPin(GPIOB,GPIO_PIN_5))				
#define	P5		(GPIO_ReadInputPin(GPIOB,GPIO_PIN_6))				
#define	P4		(GPIO_ReadInputPin(GPIOB,GPIO_PIN_7))				
#define	am		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_1))				
#define	MCO		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_2))				
#define	bm		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_3))				
#define	cm		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_5))				
#define	dm		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_6))				
#define	em		(GPIO_ReadInputPin(GPIOC,GPIO_PIN_7))				
#define	DOOR	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_0))					
#define	SWIM	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_1))	
#define	ZUM		(GPIO_ReadInputPin(GPIOD,GPIO_PIN_4))

#ifndef COMPILAR_SIN_SENAL_CONMUTADOR
    #define	SEL0	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_2))					
    #define	SEL1	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_3))					
    #define	SEL2	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_5))					
    #define	SEL3	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_6))
#endif

#define	SYNC50	(GPIO_ReadInputPin(GPIOD,GPIO_PIN_7))					
#define	km		(GPIO_ReadInputPin(GPIOE,GPIO_PIN_0))				
#define	jm		(GPIO_ReadInputPin(GPIOE,GPIO_PIN_1))				
#define	im		(GPIO_ReadInputPin(GPIOE,GPIO_PIN_2))				
#define	DEC1	(GPIO_ReadInputPin(GPIOE,GPIO_PIN_5))				
#define	DEC2	(GPIO_ReadInputPin(GPIOE,GPIO_PIN_6))				
#define	fm		(GPIO_ReadInputPin(GPIOG,GPIO_PIN_0))				
#define	gm		(GPIO_ReadInputPin(GPIOG,GPIO_PIN_1))				

#define BANCOS_OFF {DEC0_1();DEC1_1();DEC2_1();}

#define BA1_ON	DEC0_0();DEC1_0();DEC2_0()
#define BA2_ON	DEC0_1();DEC1_0();DEC2_0()
#define BA3_ON	DEC0_0();DEC1_1();DEC2_0()
#define BA4_ON	DEC0_1();DEC1_1();DEC2_0()
#define BA5_ON	DEC0_0();DEC1_0();DEC2_1()

#define SEG_A_ON	am_0()
#define SEG_B_ON	bm_0()
#define SEG_C_ON	cm_0()
#define SEG_D_ON	dm_0()
#define SEG_E_ON	em_0()
#define SEG_F_ON	fm_0()
#define SEG_G_ON	gm_0()
#define SEG_H_ON	hm_0()
#define SEG_I_ON	im_0()
#define SEG_J_ON	jm_0()
#define SEG_K_ON	km_0()

#define SEG_A_OFF	am_1()
#define SEG_B_OFF	bm_1()
#define SEG_C_OFF	cm_1()
#define SEG_D_OFF	dm_1()
#define SEG_E_OFF	em_1()
#define SEG_F_OFF	fm_1()
#define SEG_G_OFF	gm_1()
#define SEG_H_OFF	hm_1()
#define SEG_I_OFF	im_1()
#define SEG_J_OFF	jm_1()
#define SEG_K_OFF	km_1()

#define PUERTO_D	GPIO_ReadInputData(GPIOD)

#define RELE_PRINCIPAL_ON		RELE1_0()
#define RELE_PRINCIPAL_OFF		RELE1_1()
#define RELE_CALOR_OFF			RELE3_0()
#define RELE_CALOR_ON			RELE3_1()
#define RELE_VENTILADOR_ON		RELE2_1()
#define RELE_VENTILADOR_OFF		RELE2_0()
#define RELE_BLOQUEO_PUERTA_ON	RELE4_1()
#define RELE_BLOQUEO_PUERTA_OFF	RELE4_0()

#define RELE_VENTILADOR_IS_ON 	((GPIO_ReadOutputData(GPIOA) & B00010000)>>4)
#define RELE_CALOR_IS_ON 		((GPIO_ReadOutputData(GPIOA) & B00100000)>>5)

#define PD1_IS_1	(SWIM==1)
#define PD1_IS_0	(SWIM==0)

#define ENTRADA_SELECCION_CAVIDAD	GPIO_ReadInputPin(GPIOB,GPIO_PIN_5) 

#define TERMICO	DOOR

#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
#define SEL0_Pin			GPIO_PIN_2
#define SEL0_GPIO_Port		GPIOD
#define SEL1_Pin			GPIO_PIN_3
#define SEL1_GPIO_Port		GPIOD
#define SEL2_Pin			GPIO_PIN_5
#define SEL2_GPIO_Port		GPIOD
#define SEL3_Pin			GPIO_PIN_6
#define SEL3_GPIO_Port		GPIOD

#define	GPIO_PORT_SEL0		SEL0_GPIO_Port
#define	GPIO_PORT_SEL1		SEL1_GPIO_Port
#define	GPIO_PORT_SEL2		SEL2_GPIO_Port
#define	GPIO_PORT_SEL3		SEL3_GPIO_Port
#define	GPIO_PIN_SEL0		SEL0_Pin
#define	GPIO_PIN_SEL1		SEL1_Pin
#define GPIO_PIN_SEL2		SEL2_Pin
#define	GPIO_PIN_SEL3		SEL3_Pin
#define SEL0				((GPIO_PORT_SEL0->IDR & GPIO_PIN_SEL0)?0:Sel0)
#define SEL1				((GPIO_PORT_SEL1->IDR & GPIO_PIN_SEL1)?0:Sel1)
#define SEL2				((GPIO_PORT_SEL2->IDR & GPIO_PIN_SEL2)?0:Sel2)
#define SEL3				((GPIO_PORT_SEL3->IDR & GPIO_PIN_SEL3)?0:Sel3)
#define SEL0_SEL1_SEL2_SEL3	(SEL0|SEL1|SEL2|SEL3)
#endif

#endif

