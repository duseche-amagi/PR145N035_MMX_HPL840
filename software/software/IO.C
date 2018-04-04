//IO.C
//Control de entradas
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "keyb.h"
#include "hora.h"
#include "display.h"
 
//__________________________________ENTRADAS_____________________________________________
//_Bool f_EnComprobador;//Indica si el conmutador está dando tensión al horno
_Bool f_FlancoPositivoOK;
uchar ContadorConmutadorON;
uchar ContadorConmutadorOFF;
uchar TermicoPasosPorCero;
#define TIEMPO_DETECCION_CONMUTADOR_OFF		250	//ms, durante este tiempo debe llegar un pulso a 0 para detectar conmutador
#define TIEMPO_DETECCION_CONMUTADOR_ON_50	8	//ms, durante este tiempo debe llegar un pulso a 0 para detectar conmutador

_Bool f_TermicoON;//Indica si el termostato está dando tensión a las resistencias
uint16_t ContadorTermicoOFF;
uint16_t ContadorTermicoON;
uint8_t ContadorConmutadorTiempoCero;
#define TIEMPO_DETECCION_TERMICO_OFF	250	//ms, durante este tiempo debe llegar un pulso a 0 para detectar conmutador
#define TIEMPO_DETECCION_TERMICO_ON_50	5	//ms, tiempo que debe estar a 0 para detectar señal
#define TIEMPO_DETECCION_TERMICO_ON_60	4	//ms, tiempo que debe estar a 0 para detectar señal

#define NUMERO_DETECCIONES_PASO_POR_CERO	20

void ResetIO(void) 
{
	//f_ConmutadorON=0;
	//ContadorConmutadorON=0;
	//ContadorConmutadorOFF=0;
	f_TermicoON=1;
	ContadorTermicoON=0;
	ContadorTermicoOFF=0;	TermicoPasosPorCero=0;
}

void IO(void)
{//llamar cada 1ms desde interrupción
   if (TERMICO || SYNC50)
	{
		if(f_60Hz)ContadorTermicoON=TIEMPO_DETECCION_TERMICO_ON_60;
		else      ContadorTermicoON=TIEMPO_DETECCION_TERMICO_ON_50;
				if (ContadorTermicoOFF)
			ContadorTermicoOFF--;
		else
		{
			f_TermicoON=0;
			TermicoPasosPorCero=0;
		}
	}
	else
	{
		ContadorTermicoOFF=TIEMPO_DETECCION_TERMICO_OFF;
		if(ContadorTermicoON)
			ContadorTermicoON--;
		else
		{
			if(TermicoPasosPorCero<NUMERO_DETECCIONES_PASO_POR_CERO)
			{
				TermicoPasosPorCero++;
			}
		}
		if(TermicoPasosPorCero>NUMERO_DETECCIONES_PASO_POR_CERO-1)
			f_TermicoON=1;
	}
/*	//lectura de sincronismo por el pin PA1/SWIM para ver si está en el comprobador.
	if (PD1_IS_1)
	{ 
		if((ContadorConmutadorON>7)&&(ContadorConmutadorON<10)){f_EnComprobador=1;}
		else													{f_EnComprobador=0;}
		ContadorConmutadorON=0;
		f_FlancoPositivoOK=0;
		if(++ContadorConmutadorOFF>20){f_EnComprobador=0;}
	}
	else
	{
		if((ContadorConmutadorOFF>7)&&(ContadorConmutadorOFF<10)){f_FlancoPositivoOK=1;}
		else													{f_FlancoPositivoOK=0;}
		ContadorConmutadorOFF=0;
		if(f_FlancoPositivoOK)
		{
			if(++ContadorConmutadorON>20){f_EnComprobador=0;}
		}
		else{f_EnComprobador=0;}
	}*/
}





