#include "stm8s.h"

 /* register access macros */
#define in16(var,l,h)  (var = ((word)(l)) | (((word)(h)) << 8))
#define out16(l,h,val) { l = (byte)(val); h = (byte)((val) >> 8); }
#define output(P, V) (P = (V))
#define input(P) (P)

#define NOP()					nop()
#define IWDG_KEY_REFRESH    	((uint8_t)0xAA)  //This value written in the Key register prevent the watchdog reset
#define IWDG_KEY_ENABLE     	((uint8_t)0xCC)  //This value written in the Key register start the watchdog counting down
#define	CLRWDT()				(IWDG->KR=IWDG_KEY_REFRESH)
//FREESCALE#define __DI()					asm(sei;)			//Disable interrupts
//FREESCALE#define __disable_interrupt() 	__DI()
//FREESCALE#define __EI() 					asm(cli;)      		//Enable interrupts
//FREESCALE#define __enable_interrupt()  	__EI()
//FREESCALE#define _Stop 					asm(stop;)  		//Bajo consumo STOP, bit SOPT1_STOPE debe estar a 1
//FREESCALE#define PowerSave()	 			__asm("STOP")
//FREESCALE#define _Wait 					asm(wait;)  		//Bajo consumo WAIT
//FREESCALE#define Iddle()  	 			__asm("WAIT")
#define ILOP_RESET() 			__asm("DC8 0x75")
//FREESCALE#define SaveStatusReg()			{ asm PSHA; asm TPA; asm SEI; asm STA CCR_reg; asm PULA; } /* This macro is used by Processor Expert. It saves CCR register and disable global interrupts. */
//FREESCALE#define RestoreStatusReg()  	{ asm PSHA; asm LDA CCR_reg; asm TAP; asm PULA; } /* This macro is used by Processor Expert. It restores CCR register saved in SaveStatusReg(). */
//FREESCALE#define EnterCritical()     	SaveStatusReg()
//FREESCALE#define ExitCritical()      	RestoreStatusReg()
//FREESCALE#define ISR(x) 					__interrupt void x(void)

#ifdef COMPILAR_WATCHDOG
#define WatchDog()	CLRWDT()
#else
#define WatchDog()
#endif



