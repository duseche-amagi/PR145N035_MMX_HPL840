#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "micro.h"
#include "ad.h"
#include "keyb.h"
#include "mat.h"
#include "touch.h"
#include <string.h>

//Scan de las teclas touch control
//Cada tecla produce una tensión analógica que depende de lo que tiene alrededor
//Al acercar el dedo la tensión sube, pero también por componentes cercanos, chapas, calor, etc.
//Hay que guardar un valor de tensión de reposo para comparar con el valor instantáneo
//Si el valor instantáneo es mucho mayor que el de reposo se entiende tecla pulsada
//Solo se puede medir la tensión de 1 tecla cada vez, hay que seleccionar la tecla a medir
//y esperar un tiempo para que se estabilice el multiplexor analógico y el amplificador.

//Hay 5 teclas con 2 MCO y 3 canales ADC. Las teclas se miden en 2 ciclos de red, en cada ciclo se activa un MCO diferente.
//Desde la interrupción de SYNC se inicia el ADC si InicioLecturaAD!=0 y ya ha terminado la lectura anterior
//La interrupción del ADC salta en cada medida de cada canal, si ya ha hecho el número de medidas necesarias deja de medir y avisa a TouchX
//Desde TouchX se analizan las medidas y se habilita el inicio de la medida siguiente en la próxima interrupción de SYNC.

//////////////////////////////////////////////////////////////////////////////////////////////////
uint8_t EstadoTouch;
uint16_t ValorInstantaneo	[NUMERO_TOUCH];//Valor medido de cada tecla
uint16_t ValorReposo		[NUMERO_TOUCH];//Seguidor del valor medido cuando no hay pulsación
 int16_t VariacionTouch		[NUMERO_TOUCH];//ValorInstantaneo-ValorReposo
uint8_t  UmbralAdicional	[NUMERO_TOUCH];//Se suma al umbral en caso de ruido

int16_t VariacionTotalTouch;
uint8_t TimerTouchPositivo[NUMERO_TOUCH];
uint8_t TimerTouchNegativo[NUMERO_TOUCH];
uint8_t PausaTouch;

_Bool f_InicioLecturaAD;
_Bool f_ValorInstantaneoActualizado;

//Valor que tiene que aumentar la tensión de una tecla para interpretarla como detectada
const uint16_t ValorUmbral[NUMERO_TOUCH]=	
{//Valor que debe superar una señal, respecto a su valor de reposo, para considerarla pulsada	
#ifdef COMPILAR_5_TECLAS
	9, //S1
	10, //S2
	9, //S3
	10, //S4
	9//S5
#endif
#ifdef COMPILAR_3_TECLAS
	#ifdef COMPILAR_B3
	  5, //S2
	  5, //S3
	  5  //S4
	#else	
	  20, //S2
	  20, //S3
	  20  //S4
	#endif	  
#endif
};


#define	HISTERESIS 2

#if 0 //para depurar
#define	NUMERO_ADYACENCIAS	8
const unsigned int Adyacencias[3*NUMERO_ADYACENCIAS]=
{//Diferencia máxima de señal entre 2 teclas adyacentes para considerar que la menor está pulsada

	0	,	1	,	1	,	//	S0	sobre	S1
	1	,	0	,	1	,	//	S1	sobre	S0
	1	,	2	,	1	,	//	S1	sobre	S2
	2	,	1	,	1	,	//	S2	sobre	S1
	2	,	3	,	1	,	//	S2	sobre	S3
	3	,	2	,	1	,	//	S3	sobre	S2
	3	,	4	,	1	,	//	S3	sobre	S4
	4	,	3	,	1	,	//	S4	sobre	S3
};
#endif

const uint8_t FlagsTecla[NUMERO_TOUCH]=
{
#ifdef COMPILAR_5_TECLAS
	TOUCH_S1,
	TOUCH_S2,
	TOUCH_S3,
	TOUCH_S4,
	TOUCH_S5
#endif
#ifdef COMPILAR_3_TECLAS
	TOUCH_S2,	
	TOUCH_S3,
	TOUCH_S4
#endif
};

const uint8_t TiempoMaximoPulsacion[NUMERO_TOUCH]=
{//Tiempo que tiene que estar pulsada una tecla para entender que NO es un dedo (suciedad, ruido, etc)
#ifdef COMPILAR_5_TECLAS
	10	,	//1
	80  ,
	10	,
	80	,
	10
#endif
#ifdef COMPILAR_3_TECLAS
	80  ,
	10	,
	80	
#endif
};

typedef struct{
	uint16_t  Valor		;	//Valor del seguidor retrasado respecto al valor instantáneo
	uint8_t   TimerUp	;	//Para medir el tiempo que tarda en subir 1 unidad
	uint8_t   TimerDown	;	//Para medir el tiempo que tarda en bajar 1 unidad
}TouchSeguidor_t;

#define SOLO_INMUNIDAD_RADIADA(...)	//__VA_ARGS__
SOLO_INMUNIDAD_RADIADA(TouchSeguidor_t TouchReposoLento[NUMERO_TOUCH];)
//TouchSeguidor_t TouchReposo		[NUMERO_TOUCH];

void CalculaSeguidor(TouchSeguidor_t* seguidor, uint16_t ValorInstantaneo,uint8_t TimerUp, uint8_t TimerDown)
{
	if (	seguidor->Valor	<ValorInstantaneo){		//Reposo<Instantáneo-->subir reposo
		if (seguidor->TimerUp++>=TimerUp){			//tras un tiempo
			seguidor->TimerUp=0;					//
			seguidor->Valor++;						//1 unidad
		}
	}else if (seguidor->Valor>ValorInstantaneo){	//Reposo<Instantáneo-->subir reposo
		if (seguidor->TimerDown++>=TimerDown){		//tras un tiempo
			seguidor->TimerDown=0;					//
			seguidor->Valor--;						//1 unidad
		}
	}
}

void ResetTouch(void)
{
	uint8_t c;
	PausaTouch=(1000/BASE_TIEMPOS);
	EstadoTouch=0;
	for(c=0;c<NUMERO_TOUCH;c++)
	{
		ValorInstantaneo	[c]=0;
		ValorReposo			[c]=0;
		UmbralAdicional		[c]=0;
		TimerTouchPositivo	[c]=0;
		TimerTouchNegativo	[c]=0;
		//ValorInstantaneoADC0[c]=0xFFFF;
	}
	f_ValorInstantaneoActualizado=0;
	f_InicioLecturaAD=1;
}

void TouchX(void)
{
	uint8_t c;
	uint8_t d;
//	if(PausaTouch)
//	{
//		PausaTouch--;
//		if(f_ValorInstantaneoActualizado)
//		{
//			PromediaMedidasADCX();
//			f_ValorInstantaneoActualizado=0;
//			InicioLecturaAD=1;
//		}
//	}
//	if(!f_ValorInstantaneoActualizado||PausaTouch)return;
	if(PausaTouch)
	{
		PausaTouch--;
		if(f_ValorInstantaneoActualizado)
		{
			PromediaMedidasADCX();
			f_ValorInstantaneoActualizado=0;
			f_InicioLecturaAD=1;
SOLO_INMUNIDAD_RADIADA(for(c=0;c<NUMERO_TOUCH;c++)TouchReposoLento[c].Valor=(TouchReposoLento[c].Valor==0)?ValorInstantaneo[c]:(ValorInstantaneo[c]+TouchReposoLento[c].Valor*3)/4;)
//			for(c=0;c<NUMERO_TOUCH;c++)TouchReposo     [c].Valor=(TouchReposo     [c].Valor==0)?ValorInstantaneo[c]:(ValorInstantaneo[c]+TouchReposo     [c].Valor*3)/4;
			if (ValorReposo[0]==0)	for(c=0;c<NUMERO_TOUCH;c++)ValorReposo[c]= ValorInstantaneo[c];
			else					for(c=0;c<NUMERO_TOUCH;c++)ValorReposo[c]=(ValorInstantaneo[c]+ValorReposo[c]*3)/4;
		}
	}
	else
	{
		if(!f_ValorInstantaneoActualizado)return;
		else PromediaMedidasADCX();
SOLO_INMUNIDAD_RADIADA(for(c=0;c<NUMERO_TOUCH;c++)CalculaSeguidor(&TouchReposoLento[c],ValorInstantaneo[c],5000/BASE_TIEMPOS,5000/BASE_TIEMPOS);)

		memset(UmbralAdicional,0,sizeof(UmbralAdicional));
		//En la prueba de inmunidad radiada vertical se pulsa la tecla S1=Stop. La tecla S2=Menos recibe un ruido parecido pero como tiene más umbral no se pulsa.
		//El resto de teclas no reciben casi nada de ruido en esta prueba. Para evitar que se pulse S1=Stop se sube su umbral con la variación de S2=Menos.
		//Lo mismo se hace con S2=Menos, se sube su umbral con la variación de S1=Stop por si acaso se pulsa durante la prueba.
		//Esta protección seguramente impide pulsar simultáneamente ambas teclas pero no importa porque por ahora no se usa.
//	#if defined(COMPILAR_K160907V10)
		UmbralAdicional[0]+=min8(0,VariacionTouch[1]);
		UmbralAdicional[1]+=min8(0,VariacionTouch[0]);
//	#else
//		UmbralAdicional[0]+=min8(40,VariacionTouch[1]);
//		UmbralAdicional[1]+=min8(40,VariacionTouch[0]);
//	#endif

		if (ValorReposo[0]==0)
		{//Guardar los valores de referencia de cada tecla
			for(c=0;c<NUMERO_TOUCH;c++){/*TouchReposoLento[c].Valor=*/ValorReposo[c]=ValorInstantaneo[c];}
		}
		else if (EstadoTouch==0)
		{//Hasta ahora no hay tecla pulsada
			for(c=0;c<NUMERO_TOUCH;c++)
			{//Comprobar si se pulsa alguna tecla
				if ((ValorInstantaneo[c]>ValorReposo[c])&&(VariacionTouch[c]>ValorUmbral[c]+UmbralAdicional[c]))
SOLO_INMUNIDAD_RADIADA(if (ValorReposo[c]>TouchReposoLento[c].Valor)if (ValorReposo[c]-TouchReposoLento[c].Valor>ValorUmbral[c]*2)VariacionTouch[c]=0;else)	//Cuando ValorReposo sube mucho se supone que está en la prueba de inmunidad radiada y se ignoran las pulsaciones.
					EstadoTouch|=FlagsTecla[c];
			}
			if (EstadoTouch>0)
			{//Cuando se inicia la pulsación de una tecla se empieza a medir el tiempo de pulsación
				for(c=0;c<NUMERO_TOUCH;c++)
				{
					TimerTouchNegativo[c]=0;
					TimerTouchPositivo[c]=0;
				}
			}
			else
			{//Cuando no hay ninguna tecla pulsada, ajustar el valor de referencia
				for(c=0;c<NUMERO_TOUCH;c++)
				{//Al pulsar una tecla, la tensión sube.
					if (ValorReposo[c]>ValorInstantaneo[c])
					{//Si la señal baja, no hay pulsación, modificar la referencia dependiendo del tiempo que lleva por debajo y de la bajada
						{
							TimerTouchNegativo[c]++;
							if (TimerTouchNegativo[c]>=(20/BASE_TIEMPOS))
							{
								ValorReposo[c]--;	//si es suave, esperar unos 400ms antes de calibrar
								TimerTouchNegativo[c]=0;
							}
						}
					 	TimerTouchPositivo[c]=0;
					}
					else if (ValorInstantaneo[c]>ValorReposo[c])
					{//Si la señal sube, puede haber pulsación, calibrar lentamente
						d=ValorInstantaneo[c]-ValorReposo[c];
						{
							TimerTouchPositivo[c]++;
							if (TimerTouchPositivo[c]>=100/BASE_TIEMPOS)
							{
								ValorReposo[c]++;
								TimerTouchPositivo[c]=40/BASE_TIEMPOS;
							}
						}
						TimerTouchNegativo[c]=0;
					}
					else
					{
					 	TimerTouchNegativo[c]=0;
					 	TimerTouchPositivo[c]=0;
					}
				}
			}
		}
		else
		{//Hay alguna tecla pulsada.
			for(c=0;c<NUMERO_TOUCH;c++)
			{											//Cada tecla tiene su tiempo de recalibración pulsada, dependiendo de la
				if (EstadoTouch & FlagsTecla[c])		//funcionalidad del horno. Las teclas MAS y MENOS se tienen que recalibrar
				{										//pasado mucho tiempo, pero el resto no.
					TimerTouchNegativo[c]++;			//Medir el tiempo que lleva pulsada la tecla
					if (TimerTouchNegativo[c]>=1000/BASE_TIEMPOS)
					{									//para calibrar en caso de que lleve mucho tiempo pulsada
						TimerTouchNegativo[c]=0;		//ya que puede ser que se detecte pulsación pero sea por ruido
						TimerTouchPositivo[c]++;
						if (TimerTouchPositivo[c]>=TiempoMaximoPulsacion[c])
						{								//Si se detecta una pulsación demasiado larga se recalibra todo el teclado
							for(c=0;c<NUMERO_TOUCH;c++)	//por ha variado el nivel de todas las teclas en conjunto, para no retrasar + y -
							{
								ValorReposo[c]=ValorInstantaneo[c];
							}
						}
					}
				}
			}
			for(c=0;c<NUMERO_TOUCH;c++)						//Comprobar las pulsaciones de las teclas
			{
			  {
				d=0;
				if (ValorInstantaneo[c]>ValorReposo[c])
					d=ValorInstantaneo[c]-ValorReposo[c];
				if (d>ValorUmbral[c]+UmbralAdicional[c])
					EstadoTouch|=FlagsTecla[c];
				else if (d<ValorUmbral[c]+UmbralAdicional[c]-HISTERESIS)
					EstadoTouch&=(~FlagsTecla[c]);
			  }
			}
			if (EstadoTouch==0)								//Si ya no queda ninguna tecla pulsada, reiniciar los temporizadores
			{
				for(c=0;c<NUMERO_TOUCH;c++)
				{
					TimerTouchNegativo[c]=0;
					TimerTouchPositivo[c]=0;
				}
			}
	#if (NUMERO_ADYACENCIAS>0)
				else
				{
					for(c=0;c<NUMERO_ADYACENCIAS;c++)
					{//Comprobar si están pulsadas 2 teclas adyacentes
						d=c*3;
						if (EstadoTouch & FlagsTecla[Adyacencias[d]])		//Está pulsada la tecla perturbadora A?
							if (EstadoTouch & FlagsTecla[Adyacencias[d+1]])	//Está pulsada la tecla perturbada   B?
								if (VariacionTouch[Adyacencias[d]]>VariacionTouch[Adyacencias[d+1]]+Adyacencias[d+2])
								{							//El efecto de A en B, es la señal de A menos una constante medida experimentalmente
									EstadoTouch&=(~FlagsTecla[Adyacencias[d+1]]);//Si la señal de B, no supera al efecto de A en B, quitar la pulsación de B
								}
					}
				}
	#endif
		}
		f_ValorInstantaneoActualizado=0;
		f_InicioLecturaAD=1;
	}
}