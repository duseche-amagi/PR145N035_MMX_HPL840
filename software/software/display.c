//----------------------------------------------------------------------------------------
// display.c --> el software escribe los datos a mostrar en MapaDisplay, la tarea de
// DisplayX hace intermitencias, InterrupcionDisplayX lleva el estado lógico al hardware
// Hay 6 bancos pero se pueden usar como 4 porque 1-4 y 5-6 no tienen segmentos comunes
//----------------------------------------------------------------------------------------
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "mat.h"
#include "display.h"
#include "control.h"
#include "stm8s_it.h"
#include "test.h"

//Variable que tiene el estado de cada LED, 2 valores para hacer intermitencias:
uint16_t MapaDisplay[SIZE_MAPA_DISPLAY];
uint16_t MapaDisplayInstantaneo[SIZE_MAPA_DISPLAY];

_Bool f_DisplayIntermitente1s;
_Bool f_DisplayIntermitente500ms;
_Bool f_BajarLuminosidad;
uint8_t TimerPausaDisplay=0;

static uint8_t Timer500ms;

static _Bool f_DisplayCicloON;
static uint8_t Banco;
  signed char CicloDisplay;
uint8_t EstadoBancos;

const uint8_t IndiceSegmento[]=
{//Parte de EstadoLED que hay que leer en cada ciclo
	0,	 //1
	1,	 //2
	2,	 //3
	3,	 //4
	4	 //5
	//6
	//7
	//8
	//9
	//10
	//11
	//12
	//13
	//14
	//15
	//16
	//17
	//18
	//19
	//20
};
const uint16_t MaskSegmento[]=
{//
	0xFFFF 	,//1
	0xFFFF 	,//2
	0xFFFF 	,//3
	0xFFFF 	,//4
	0xFFFF 	//5
//	0xFFFF 	,//6
//	0xFFFF 	,//7
//	0xFFFF 	,//8
//	0xFFFF 	,//9
//	0xFFFF 	,//10
//	0xFFFF 	,//11
//	0xFFFF 	,//12
//	0xFFFF 	,//13
//	0xFFFF 	,//14
//	0xFFFF 	,//15
//	0xFFFF 	,//16
//	0xFFFF 	,//17
//	0xFFFF 	,//18
//	0xFFFF 	,//19
//	0x0700 	//20
};

void DisplayX(void)
{//Copia uno de los mapas de display al estado instantáneo de los LED
	uint8_t c;

	for(c=0;c<SIZE_MAPA_DISPLAY;c++)
	{
		MapaDisplayInstantaneo[c]=MapaDisplay[c];
		MapaDisplay[c]=0;
	}

	//Intermitencias:
	if (Timer500ms)
		Timer500ms--;
	else
		f_DisplayIntermitente500ms=1;
}

void Display1sX(void)
{
	f_DisplayIntermitente1s=!f_DisplayIntermitente1s;
	f_DisplayIntermitente500ms=0;
	Timer500ms=500/BASE_TIEMPOS;
}

//Variables de la multiplexación del display

void InterrupcionDisplayX(void)
//LLamar todo lo deprisa que se pueda, preferiblemente desde interrupción de timer
{
	//unsigned char c;
	uint16_t i;

#if defined(COMPILAR_TEST_COMPROBADOR)&&!defined(COMPILAR_TEST_MANUAL)
	if(f_Test && !f_EncenderArcos) return;
#endif
	if (--CicloDisplay<0)CicloDisplay=sizeof(IndiceSegmento)-1;
	Banco=IndiceSegmento[CicloDisplay];
	i=MapaDisplayInstantaneo[Banco];
	i&=MaskSegmento[CicloDisplay];
	//Apagamos Todos los bancos
	//BANCOS_OFF;
	SEG_A_OFF;
	SEG_B_OFF;
	SEG_C_OFF;
	SEG_D_OFF;
	SEG_E_OFF;
	SEG_F_OFF;
	SEG_G_OFF;
	SEG_H_OFF;
	SEG_I_OFF;
	SEG_J_OFF;
	SEG_K_OFF;

	if(f_BajarLuminosidad && (Banco==3))
		f_DisplayCicloON=!f_DisplayCicloON;
	else if(!f_BajarLuminosidad)
		f_DisplayCicloON=1;

//	if(ValorMedioTension<700)
//		TimerPausaDisplay=200;

	if(TimerPausaDisplay)
	{
		f_DisplayCicloON=0;
		TimerPausaDisplay--;
	}

	if(Banco==0){BA1_ON;}
		else if(Banco==1){BA2_ON;}
		else if(Banco==2){BA3_ON;}
		else if(Banco==3){BA4_ON;}
        else if(Banco==4){BA5_ON;}

	if(f_DisplayCicloON)
	{
		if (i & CTEBITSET0)	SEG_A_ON;else SEG_A_OFF;//a
		if (i & CTEBITSET1)	SEG_B_ON;else SEG_B_OFF;//b
		if (i & CTEBITSET2)	SEG_C_ON;else SEG_C_OFF;//c
		if (i & CTEBITSET3)	SEG_D_ON;else SEG_D_OFF;//d
		if (i & CTEBITSET4)	SEG_E_ON;else SEG_E_OFF;//e
		if (i & CTEBITSET5)	SEG_F_ON;else SEG_F_OFF;//f
		if (i & CTEBITSET6)	SEG_G_ON;else SEG_G_OFF;//g
		if (i & CTEBITSET7)	SEG_H_ON;else SEG_H_OFF;//h
		if (i & CTEBITSET8)	SEG_I_ON;else SEG_I_OFF;//i
		if (i & CTEBITSET9) SEG_J_ON;else SEG_J_OFF;//j
		if (i & CTEBITSET10) SEG_K_ON;else SEG_K_OFF;//k
	}
}

void ResetDisplayX(void)
{//Inicialización del display después de reset
	uint8_t c;

	f_DisplayIntermitente1s=0;
	f_DisplayIntermitente500ms=0;
	CicloDisplay=0;
	Timer500ms=0;
	EstadoBancos=0;
	Banco=1;
	f_DisplayCicloON=1;
	f_BajarLuminosidad=0;
	for(c=0;c<4;c++)
		MapaDisplayInstantaneo[c]=0;
	for(c=0;c<4;c++)
		MapaDisplay[c]=0;
}


//JUEGO DE CARACTERES DEFINIDOS PARA EL DISPLAY DE 7 SEGMENTOS
const uint8_t Mapa7Segmentos[NUMERO_CARACTERES_7SEGMENTOS]=
{
//      A
//   +++++++
//  F+     +B
//   +  G  +
//   +++++++
//  E+     +C
//   +     +
//   +++++++
//      D
            //  0GFEDCBA
    0x3F,   //0 00111111     0
    0x06,   //1 00000110     1
    0x5B,   //2 01011011     2
    0x4F,   //3 01001111     3
    0x66,   //4 01100110     4
    0x6D,   //5 01101101     5
    0x7D,   //6 01111101     6
    0x07,   //7 00000111     7
    0x7F,   //8 01111111     8
    0x6F,   //9 01101111     9
    0x77,   //A 01110111     10
    0x7C,   //B 01111100     11
    0x39,   //C 00111001     12
    0x5E,   //D 01011110     13
    0x79,   //E 01111001     14
    0x71,   //F 01110001     15
    0x08,   //_ 00001000     16
    0x00,   //  00000000     17
    0x73,   //P 01110011     18
    0x50,   //r 01010000     19
    0x78,   //t 01111000     20
    0x1C,   //u 00011100     21
    0x54,   //n 01010100     22
    0x38,   //L 00111000     23
    0x74,   //h 01110100     24
    0x5E,   //d 01011110     25
    0x3E,   //U 00111110     26
    0x76,   //H 01110110     27
    0x04,   //i 00000100     28
    0x7C,   //b 01111100     29
    0x63,   //º 01100011     30
    0x5C,   //o 01011100     31
	0x10,   //, 00010000     32
	0x20,   //' 00100000     33
    0x40,   //' 01000000     34  
};
void DisplayDigito7Segmentos(uint8_t display,uint8_t caracter)
{//Escribe en el mapa de memoria, en el dígito indicado por NumeroDigito, el contenido de Digito7Segmentos
	uint8_t NBit;
	NBit=display*16;
	if(Mapa7Segmentos[caracter] & CTEBITSET0){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET1){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET2){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET3){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET4){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET5){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
	if(Mapa7Segmentos[caracter] & CTEBITSET6){SetLED(NBit);}else{ClrLED(NBit);}NBit++;
}

void DisplayHHMM(uint16_t tiempo,uint8_t edicion)
//Pinta en el display numérico de 4 dígitos de 7 segmentos un número de minutos
//pasándolo a horas y minutos
{
	uint16_t t;

	t=0;
	while(tiempo>=60)
	{
		tiempo-=60;
		t+=100;
	}
	t+=tiempo;
	int2BCD(t);
	if(miles==0)
#if defined(COMPILAR_B3)
        miles=CARACTER_0;
#else
		miles=CARACTER_ESPACIO;
#endif
	if((edicion==1) && f_DisplayIntermitente500ms){}
	else
	{
		DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,miles);
		DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,centenas);
	}
	if((edicion==2) && f_DisplayIntermitente500ms){}
	else
	{
		DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
		DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
	}
	if(f_Punto)
	{
		if (f_PuntoIntermitente && f_DisplayIntermitente1s)
		{
			SetLED(DISPLAY_HORAS_DP1);
			SetLED(DISPLAY_HORAS_DP2);
		}
		else if(!f_PuntoIntermitente)
		{
			SetLED(DISPLAY_HORAS_DP1);
			SetLED(DISPLAY_HORAS_DP2);
		}
	}
}

void DisplayH_MM(uint16_t tiempo,uint8_t segundos)
//Pinta en el display numérico de 4 dígitos de 7 segmentos un número de minutos
//pasándolo a horas y minutos
{
	//unsigned int t;

	int2BCD(tiempo);

	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,unidades);
	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
	int2BCD(segundos);
	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
}

void DisplayAviso(uint16_t tiempo)
//Pinta en el display numérico de 4 dígitos de 7 segmentos un número de minutos
//pasándolo a horas y minutos
{
	uint16_t t;

	t=0;
	while(tiempo>=60)
	{
		tiempo-=60;
		t+=100;
	}
	t+=tiempo;
	int2BCD(t);
	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,miles);
	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,centenas);
	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
	if(f_Punto)
	{
		if (f_PuntoIntermitente && f_DisplayIntermitente1s)
		{
			SetLED(DISPLAY_HORAS_DP1);
			SetLED(DISPLAY_HORAS_DP2);
		}
		else if(!f_PuntoIntermitente)
		{
			SetLED(DISPLAY_HORAS_DP1);
			SetLED(DISPLAY_HORAS_DP2);
		}
	}
}
#ifdef COMPILAR_PIROLISIS
void Display_Espera()
{
    SetLED(DISPLAY_MILES_G);
    SetLED(DISPLAY_CENTENAS_G);
    SetLED(DISPLAY_DECENAS_G);
    SetLED(DISPLAY_UNIDADES_G);
    SetLED(LED_dp1);
    SetLED(LED_dp2);
}
#endif

void Display_HMM_Piro(uint16_t segundospiro)
{
	uint8_t c;

	c=(segundospiro/60);
	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_ESPACIO);
	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,c/60);
	int2BCD(c%60);
	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
	SetLED(DISPLAY_HORAS_DP1);
	SetLED(DISPLAY_HORAS_DP2);
}

void DisplayNumeroHEX(uint16_t numero)
{
//	uint8_t c;
	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES		,numero/0x1111);
	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS	,(0xFFF & numero)/0x111);
	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS	,(0x0FF	& numero)/0x11);
	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES	, 0x00F	& numero);
}