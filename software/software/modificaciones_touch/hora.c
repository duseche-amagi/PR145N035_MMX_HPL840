//Para medir la frecuencia de red hay que tener en cuenta que la frecuencia del oscilador
//tiene una tolerancia que puede hacer que la medida sea errónea. Según especificaciones,
//la frecuencia de red puede variar un 7%, y el oscilador interno tiene hasta un 5% de
//tolerancia a temperaturas altas. 50Hz+7%=53.5Hz.  53.5Hz+5%=56.175-->se confunde con 60Hz
//A temperatura ambiente la tolerancia del oscilador es del 2%: (50+7%)+2%=54,57Hz OK
//Para evitar medidas erróneas se podría hacer un algoritmo que mida la fecuencia sólo cuando
//la temperatura en el micro es baja, que será cuando el horno esté apagado. Cuando la frecuencia
//esté mucho tiempo sin cambiar se puede dar como buena.
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "display.h"
#include "hora.h"
#include "ad.h"
#include "touch.h"


_Bool f_HoraNoValida;				//Flag para indicar que después de reset no se ha puesto en hora
//_Bool f_1ms;
_Bool f_20ms;						//Flag activado cada 20ms desde la interrupción de 1ms
//_Bool f_26ms;						//Flag activado cada 26ms desde la interrupción de 1ms
_Bool f_1s;							//Flag activado cada 1s desde la interrupción IRQ1 externa
_Bool f_1m;							//Flag activado cada 60s desde RelojX cuando SegundosActual es 0
_Bool f_60Hz;						//Indica si se detectan 50Hz (0) o 60Hz (1)
uint16_t  HoraActual;		//Reloj: de 0 a 23*60+59 minutos (incluye las horas en minutos)
uint8_t SegundosActual;	//Reloj: de 0 a 59 segundos

//MEDIDA DE LA FRECUENCIA DE RED:
//Desde la interrupción de 1ms se incrementa TiempoCiclo50Hz60Hz para saber el tiempo entre interrupciones y rechazar las
//que son demasiado rápidas, tiene que haber 15ms como mínimo
uint8_t TiempoCiclo50Hz60Hz;
#define CICLO_MINIMO_50Hz60Hz 15	//1/60Hz=16.6ms, con 10% de margen de error-->15ms mínimo
//Con Tics20ms se miden 3s con el reloj interno. 
uint8_t Tics20ms;
//Mientras tanto con Interrupts50Hz se cuentan las interrupciones que llegan en los 3s
uint8_t Interrupts50Hz;
//Si llegan más de 50Hz+7% se activa f_60Hz para saber que no hay 50Hz
//Desde la interrupción de la tensión de red se cuentan 50 o 60 según f_60Hz y se activa el flag f_1s
uint8_t Tics50Hz60Hz;
uint8_t Timer20ms;
uint8_t FrecuenciaRed;

//Interrupción de la red eléctrica, configurar IRQ1 como interrupción por flanco de bajada con pull-up
//La señal de entrada será una onda cuadrada de 50 o 60Hz.
void Interrupcion50Hz60Hz(void)	//Interrupción de la red eléctrica
{
	if (TiempoCiclo50Hz60Hz>=CICLO_MINIMO_50Hz60Hz)//Hacer caso a la interrupción sólo si ha
	{												//pasado más de medio ciclo para evitar ruido
//		TIM1_CtrlPWMOutputs(ENABLE);
		TiempoCiclo50Hz60Hz=0;
		Interrupts50Hz++;
		if (++Tics50Hz60Hz>=(f_60Hz?60:50))			//Cuando han llegado 50 o 60 ciclos
		{											//se marca el flag de 1s para que las tareas
			Tics50Hz60Hz=0;							//incrementen sus temporizadores
			f_1s=1;									//Los 50/60Hz se determinan con la interrupción
		}											//de timer de 20ms													
//		TIM3_ITConfig(TIM3_IT_UPDATE,ENABLE);
//		TIM3_Cmd(ENABLE);
//#ifdef COMPILAR_5_TECLAS											
//		LeeAD(ADC1_CHANNEL_7);
//#endif
//#ifdef COMPILAR_3_TECLAS
//		LeeAD(ADC1_CHANNEL_3);
//#endif
	}
}

void Interrupcion1ms(void)
{
	TiempoCiclo50Hz60Hz++;
}

void Interrupcion20ms(void)
{
	f_20ms=1;		//Habilitar la ejecución de tareas cada 20ms desde main()
	if (++Tics20ms>=(3000/BASE_TIEMPOS))
	{
		Tics20ms=0;
		f_60Hz=0;
		if (Interrupts50Hz>=164)	//54.65*3=163.95=164
			f_60Hz=1;
		FrecuenciaRed=Interrupts50Hz;
		Interrupts50Hz=0;
	}
}

void ResetRelojX(void)
{
	//__________________________________________________________Inicializar variables del módulo
	HoraActual=12*60;
	SegundosActual=0;
	Tics50Hz60Hz=0;
	Tics20ms=0;
	Interrupts50Hz=0;
	TiempoCiclo50Hz60Hz=0;
	Timer20ms=0;
	f_1m=0;
	f_20ms=0;
	f_1s=0;
	f_HoraNoValida=1;
}

void RelojX(void)
{
	if ((++SegundosActual)>=60)
	{
		SegundosActual=0;
		if (HoraActual<(24*60-1))
			HoraActual++;
		else
			HoraActual=0;
		f_1m=1;
	}
}

void IncTiempoReloj(_Bool f_Horas)
{
	SegundosActual=0;
	if(f_Horas)
	{
		HoraActual+=60;
		if (HoraActual>(24*60-1))
		{
			HoraActual-=(24*60);
		}

	}
	else
	{ 
		if (HoraActual<(24*60-1))
			HoraActual++;
		else
			HoraActual=0;
	}
}

void DecTiempoReloj(_Bool f_Horas)
{
	SegundosActual=0;
	if(f_Horas)
	{
		if(HoraActual<60)
		{
			HoraActual+=((24*60))-60; 	
		}
		else{HoraActual-=60;}
			
	}
	else
	{
		if (HoraActual)
			HoraActual--;
		else 
			HoraActual=(24*60)-1; 
	}
}