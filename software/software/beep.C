//Beep.C
//Control del zumbador
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "micro.h"
#include "beep.h"


//1 beeps largo de 3s ON, 100ms OFF
#define NUMERO_BEEPS_BLOQUEO			(1)
#define TIEMPO_ON_BEEP_BLOQUEO			(3000/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_BLOQUEO			(100/BASE_TIEMPOS)

//2 beeps seguidos de 220ms ON, 120ms OFF
#define NUMERO_BEEPS_OK					(2)
#define TIEMPO_ON_BEEP_OK				(200/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_OK				(100/BASE_TIEMPOS)

//60 beeps cada 20 segundos-->360 en 2 minutos, 3 por segundo, 1 cada 0.340s, 220ms ON, 120ms OFF
//queremos que dure 90 segundos --> 90/0,34 = 265
#define NUMERO_BEEPS_AVISO				(265)
#define TIEMPO_ON_BEEP_AVISO			(200/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_AVISO			(100/BASE_TIEMPOS)

#define NUMERO_BEEPS_PIROLISIS		(3)
#define TIEMPO_ON_BEEP_PIROLISIS 	(100/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_PIROLISIS	(100/BASE_TIEMPOS)

//60 beeps cada 20 segundos-->360 en 2 minutos, 3 por segundo, 1 cada 0.340s, 220ms ON, 120ms OFF
#define TIEMPO_ON_BEEP_PRECALENTAMIENTO		(5)
#define TIEMPO_OFF_BEEP_PRECALENTAMIENTO	(200/BASE_TIEMPOS)
#define NUMERO_BEEPS_PRECALENTAMIENTO		(100/BASE_TIEMPOS)

//1 beeps seguidos de 220ms ON, 120ms OFF
#define NUMERO_BEEPS_TECLA				(1)
#define TIEMPO_ON_BEEP_TECLA			(100/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_TECLA			(100/BASE_TIEMPOS)

//1 beep de 50ms
#define NUMERO_BEEPS_CORTO				(1)
#define TIEMPO_ON_BEEP_CORTO			(50/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_CORTO			(50/BASE_TIEMPOS)

//3 beep de 200ms
#define NUMERO_BEEPS_TEST_OCULTO		(3)
#define TIEMPO_ON_BEEP_TEST_OCULTO		(200/BASE_TIEMPOS)
#define TIEMPO_OFF_BEEP_TEST_OCULTO		(100/BASE_TIEMPOS)

#if 1
__tiny FlagsBeep_t FlagsBeep;
#else
_Bool f_BeepAviso;
_Bool f_BeepOK;
_Bool f_BeepBloqueo;
_Bool f_BeepTecla;
_Bool f_BeepPrecalentamiento; //cuenta el numero de veces que se repite el pitido
_Bool f_BeepTestOculto;
_Bool f_BeepON;
_Bool f_BeepHydro;
#endif
static uint8_t TiempoON;
static uint8_t TiempoOFF;
static uint16_t  NumeroBeeps;
static uint8_t TimeoutBeep;
static uint8_t EstadoBeepHydro;
#ifdef COMPILAR_CHEF
uint8_t RepeticionesBeepPrecalentamiento;
#endif
void ResetBeepX(void)
{
#ifdef COMPILAR_CHEF
    RepeticionesBeepPrecalentamiento=0;
#endif
	TiempoON=0;
	TiempoOFF=0;
	NumeroBeeps=0;
	TimeoutBeep=0;
	FlagsBeep.Todos=0;
//	f_BeepAviso=0;
//	f_BeepOK=0;
//	f_BeepBloqueo=0;
//	f_BeepTecla=0;
//	f_BeepON=0;
//	f_BeepHydro=0;
	EstadoBeepHydro=0;
//	f_BeepPrecalentamiento=0;

	BeepOFF();
}


void BeepX(void)
{
	if (NumeroBeeps||TimeoutBeep)//Generar la secuencia de beeps
	{
		if (TimeoutBeep)
			TimeoutBeep--;
		else
		{
			if (f_BeepON)
			{
				NumeroBeeps--;
				TimeoutBeep=TiempoOFF;
				f_BeepON=0;
				BeepOFF();
			}
			else
			{
				TimeoutBeep=TiempoON;
				f_BeepON=1;
				BeepON();
			}
		}
	}
	else if (f_BeepBloqueo)
	{
		f_BeepBloqueo=0;
		TiempoON=TIEMPO_ON_BEEP_BLOQUEO;
		TiempoOFF=TIEMPO_OFF_BEEP_BLOQUEO;
		NumeroBeeps=NUMERO_BEEPS_BLOQUEO;
	}
	else if (f_BeepOK)//Comprobar si hay que iniciar beeps
	{
		f_BeepOK=0;
		TiempoON=TIEMPO_ON_BEEP_OK;
		TiempoOFF=TIEMPO_OFF_BEEP_OK;
		NumeroBeeps=NUMERO_BEEPS_OK;
	}
	else if (f_BeepAviso)
	{
		f_BeepAviso=0;
		TiempoON=TIEMPO_ON_BEEP_AVISO;
		TiempoOFF=TIEMPO_OFF_BEEP_AVISO;
		NumeroBeeps=NUMERO_BEEPS_AVISO;
	}
	else if (f_BeepTecla)
	{
		f_BeepTecla=0;
		TiempoON=TIEMPO_ON_BEEP_TECLA;
		TiempoOFF=TIEMPO_OFF_BEEP_TECLA;
		NumeroBeeps=NUMERO_BEEPS_TECLA;
	}
	else if(f_BeepPrecalentamiento)
	{
	 	f_BeepPrecalentamiento=0;
		TiempoON=TIEMPO_ON_BEEP_PRECALENTAMIENTO;
		TiempoOFF=TIEMPO_OFF_BEEP_PRECALENTAMIENTO;
		NumeroBeeps=NUMERO_BEEPS_PRECALENTAMIENTO;
	}
	else if(f_BeepTestOculto)
	{
		f_BeepTestOculto=0;
		TiempoON=TIEMPO_ON_BEEP_TEST_OCULTO;
		TiempoOFF=TIEMPO_OFF_BEEP_TEST_OCULTO;
		NumeroBeeps=NUMERO_BEEPS_TEST_OCULTO;
	}
#ifdef COMPILAR_CHEF
        else if(RepeticionesBeepPrecalentamiento)
        {
        RepeticionesBeepPrecalentamiento--;
        TimeoutBeep = (600/BASE_TIEMPOS);
        f_BeepPrecalentamiento=1;
        }
#endif
	if(f_BeepHydro)
	{
		switch(EstadoBeepHydro)
		{
			case 0:
				TiempoON=(1000/BASE_TIEMPOS);
				TiempoOFF=(200/BASE_TIEMPOS);
				NumeroBeeps=2;
				EstadoBeepHydro++;
			break;
			case 1:
				if((NumeroBeeps==0) && 	(TimeoutBeep==0))
				{
					f_BeepOK=1;
					f_BeepHydro=0;
					EstadoBeepHydro=0;
				}
			break;
		}
	}
}

