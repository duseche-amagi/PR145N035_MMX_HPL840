////////////////////////////////////////////////////////////////////
//
//    NOMBRE: TECLADO.C
//
//    DESCRIPTION: RUTINAS ASOCIADAS AL CONTROL DEL TECLADO
////////////////////////////////////////////////////////////////////
//LeeTeclado(): devuelve el código de la tecla detectada o sin tecla
//Devuelve el código 1 sola vez nada más pulsar, y después la repite 
//periódicamente mientras sigue pulsada
//EstadoTeclado(): devuelve el código de la tecla detectada o sin tecla, 
//lo devuelve mientras la tecla está pulsada y pone TECLA_LIBRE cuando se suelta

#include "compiler.h"
#include "iodefine.h"
#include "touch.h"
#include "keyb.h"
#include "beep.h"
#include "control.h"
//El Touch.C se pone a 1 en EstadoTouch los bits de las teclas pulsadas
//En TecladoX se mira el tiempo que están los bits activos y se generan códigos de tecla, combinaciones de tecla,
//y pulsaciones prolongadas.
//Se devuelve un código de pulsación de 8 bits, que puede ser una pulsación simple, larga, combinación de teclas...
//Hay teclas en las que la pulsación se genera antes de soltar la tecla, otras en las que se espera que se suelte.

#define TIMEOUT_REPETICION_LENTA	(500/BASE_TIEMPOS)
#define REPETICIONES_LENTAS			(5)					//A las 10 teclas aumentar velocidad de repetición
#define TIMEOUT_REPETICION_MEDIA 	(200/BASE_TIEMPOS)
#define REPETICIONES_MEDIAS			(20)				//A las 20 teclas aumentar velocidad de repetición
#define TIMEOUT_REPETICION_RAPIDA	(60/BASE_TIEMPOS)
#define REPETICIONES_RAPIDAS		(250)				//A las 250 teclas aumentar velocidad de repetición 
#define TIMEOUT_REBOTES				(100/BASE_TIEMPOS)

uint8_t TiempoPulsacion;//Variable que se establece desde otra tarea para indicar el tiempo mínimo de pulsación

//bank2 static uchar EstadoTeclado;	//Estado anterior del teclado
//bank2 static uchar TimerTecla;		//Tiempo que lleva el teclado sin cambiar
static uint8_t TeclaPulsada;	//Código de tecla validada, TECLA_LIBRE si no hay ninguna pulsada
static uint8_t PosibleTeclaPulsada;
static uint8_t TimeoutTecla;	//igual que TiempoPulsacion pero de uso interno, se modifica para acelerar la repetición
       uint8_t RepeticionesTecla;
//bank1 static int TimeoutPulsacionProlongada;
//bank1 static int TimeoutPulsacionMuyProlongada;
//bank1 static char TimerEntreCambios;
static char ScanTecladoAnterior;
static char TiempoTecladoEstable;
//_Bool f_TeclaDesconocida;

void TecladoReposo(void)
{
//	TimeoutTecla=TIMEOUT_REBOTES;
	TimeoutTecla=0;
//	TimeoutPulsacionProlongada=TIMEOUT_PULSACION_LARGA;
//	TimeoutPulsacionMuyProlongada=TIMEOUT_PULSACION_MUY_LARGA;
	RepeticionesTecla=0;
	TiempoTecladoEstable=0;
}

void ResetTecladoX(void)
{
//	TiempoPulsacion=TIMEOUT_PULSACION_CORTA;

//	EstadoTeclado=TECLA_LIBRE;
//	TimerTecla=0;
	TeclaPulsada=TECLA_LIBRE;
//	TimeoutTecla=TIMEOUT_PULSACION_CORTA;
	TecladoReposo();
}

void TecladoX(void)
{
//	static _Bool f_CambioTecla;
//	unsigned char ScanTeclado;

//	f_CambioTecla=0;
	#define ScanTeclado EstadoTouch
	//////////////////
//	if (EstadoTeclado!=ScanTeclado)
//		f_CambioTecla=1;
	
	
	if (ScanTecladoAnterior!=ScanTeclado)		TecladoReposo();		else
	if (TiempoTecladoEstable<(60/BASE_TIEMPOS)) TiempoTecladoEstable++; else
	switch(ScanTeclado)
	{
		case TECLA_MENOS	://Teclas con pulsación corta y repetición
		case TECLA_MAS		:
			if (TimeoutTecla)	TimeoutTecla--;
			if (TimeoutTecla==0)
			{
				TeclaPulsada=ScanTeclado;
				if (++RepeticionesTecla<REPETICIONES_LENTAS)
					TimeoutTecla=TIMEOUT_REPETICION_LENTA;
				else if (RepeticionesTecla<REPETICIONES_MEDIAS)
					TimeoutTecla=TIMEOUT_REPETICION_MEDIA;
				else if (RepeticionesTecla<REPETICIONES_RAPIDAS)
					TimeoutTecla=TIMEOUT_REPETICION_RAPIDA;
				else
					RepeticionesTecla=REPETICIONES_RAPIDAS;
			}
//			if ((f_CambioTecla==0) && (TimeoutTecla==0))
//			{
//				TeclaPulsada=EstadoTeclado;
//				if (++RepeticionesTecla<REPETICIONES_LENTAS)
//				{
//					TimeoutTecla=TIMEOUT_REPETICION_LENTA;
//				}
//				else if (RepeticionesTecla<REPETICIONES_MEDIAS)
//					TimeoutTecla=TIMEOUT_REPETICION_MEDIA;
//				else if (RepeticionesTecla<REPETICIONES_RAPIDAS)
//					TimeoutTecla=TIMEOUT_REPETICION_RAPIDA;
//				else
//				{	
//					RepeticionesTecla=REPETICIONES_RAPIDAS;
//					TimeoutTecla=0;
//				}
//			}
			break;
		//case TECLA_DURACION://Teclas de pulsación corta Y prolongada
	   	//case TECLA_AVISADOR:
	   	//case TECLA_HORA_FIN:
		//case TECLA_SEGURIDAD:
		case TECLA_DEMO:
		//case TECLA_VERSION:
//#ifdef COMPILAR_PIROLISIS
		case TECLA_OK:
//#endif
		case TECLA_RETARDO_REFRIGERACION:
		case TECLA_TEST_OCULTO:
			PosibleTeclaPulsada=ScanTeclado;
			if (TimeoutTecla<TIMEOUT_PULSACION_LARGA)
			{
				if (++TimeoutTecla==TIMEOUT_PULSACION_LARGA)
				{
					PosibleTeclaPulsada=TECLA_LIBRE;
					TeclaPulsada=ScanTeclado+TECLA_LARGA;
				}
			}
//#ifdef COMPILAR_PIROLISIS
			else{PosibleTeclaPulsada=TECLA_LIBRE;}
//#endif

			break;
//		case TECLA_SEGURIDAD://Teclas de pulsación corta y muy prolongada
//			PosibleTeclaPulsada=ScanTeclado;
//			if (TimeoutTecla<TIMEOUT_PULSACION_MUY_LARGA)
//			{
//				if (++TimeoutTecla==TIMEOUT_PULSACION_MUY_LARGA)
//				{
//					PosibleTeclaPulsada=TECLA_LIBRE;
//					TeclaPulsada=ScanTeclado+TECLA_MUY_LARGA;
//				}
//			}
//		break;
//#ifndef COMPILAR_PIROLISIS
		case TECLA_VERSION://Teclas de pulsación corta únicamente
			if (TimeoutTecla==0)
			{
				TimeoutTecla--;
				TeclaPulsada=ScanTeclado;
			}
			break;
//#endif
		default:
			TeclaPulsada=PosibleTeclaPulsada;
			PosibleTeclaPulsada=TECLA_LIBRE;
			TecladoReposo();
			break;
	}
	ScanTecladoAnterior=ScanTeclado;
//	if (TimeoutTecla)
//		TimeoutTecla--;
//	EstadoTeclado=ScanTeclado;
//	if (f_CambioTecla)
//		TecladoReposo();
}

uint8_t LeeTeclado(void)
{
	uint8_t i;
	i=TeclaPulsada;
	TeclaPulsada=TECLA_LIBRE;
	return i;
}

