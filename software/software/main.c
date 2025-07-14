#include "compiler.h"
#include "iodefine.h"
#include "micro.h"
#include "control.h"
#include "keyb.h"
#include "stm8s_it.h"
#include "mat.h"
#include "display.h"
#include "test.h"
//#include "flash.h"
//#include "eeprom.h"
#include "avisador.h"
#include "cocinado.h"
#include "hora.h"
#include "beep.h"
#include "touch.h"
#include "SCI.h"
#include "chopper.h"
#ifdef COMPILAR_PIROLISIS
	#include "temperat.h"
#endif

 uint8_t rele1_state;
 uint8_t rele2_state;
 uint8_t rele3_state;
 uint8_t rele4_state;

void main(void)
{
    IniMicro();
//	IniFlashX();
//	port_init();
	ResetDisplayX();
	ResetTecladoX();
	ResetAvisadorX();
	ResetProgramacionX();
    CHOPPERInit();
	ResetControlX();
	ResetBeepX();
	ResetTouchX();
	ResetRelojX();
#ifdef COMPILAR_PIROLISIS
	ResetMedidaTemperaturaX();
	ResetControlTemperaturaX();
#endif
#ifdef COMPILAR_TEST_MANUAL
	IniTestManualX();
#elif defined(COMPILAR_TEST_COMPROBADOR)
	IniTestX();
#endif
	enableInterrupts();
	for(;;)
	{
		CLRWDT();//Watchdog
		if(f_20ms)
		{
			f_20ms=0;
			//FlashX();
			//IniTestX();
			TecladoX();
			BeepX();
			TouchX();
			RecepcionX();
                        
                       
#ifdef COMPILAR_TEST_MANUAL
			if(f_TestManual)TestManualX();
#elif defined(COMPILAR_TEST_COMPROBADOR)
			if(f_Test)
			{
				TestX();
				if(f_EncenderArcos)DisplayX();
			}
#else
			if (0){}
#endif
			else
			{
				ControlX();//Desde aquí se puede activar el test;                           
#ifdef COMPILAR_GAS_ETRON
		   		GasX();
#endif
                DisplayX();
			}
			TransmisionX();
#ifdef COMPILAR_PIROLISIS
#if defined(COMPILAR_TEST_COMPROBADOR)
			if(!f_Test)
	#endif
				ControlTemperaturaX();
#endif
		   	if (f_1s)
		   	{
		   		f_1s=0;
		   		AvisadorX();
#ifdef COMPILAR_TEST_MANUAL
				if (!f_TestManual)
#else
		   		if (!f_Test)
#endif
                    ProgramacionX();
		   		Display1sX();
		   		Control1sX();
#ifdef COMPILAR_PIROLISIS
		   		MedidaTemperaturaX();
#endif
		   		ECOX();
		   		RelojX();
                CHOPPERX();
		   	}
		}
	}
}
