#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "micro.h"
#include "ad.h"
#include "keyb.h"
#include "touch.h"

//Scan de las teclas touch control
//Cada tecla produce una tensión analógica que depende de lo que tiene alrededor
//Al acercar el dedo la tensión sube, pero también por componentes cercanos, chapas, calor, etc.
//Hay que guardar un valor de tensión de reposo para comparar con el valor instantáneo
//Si el valor instantáneo es mucho mayor que el de reposo se entiende tecla pulsada
//Solo se puede medir la tensión de 1 tecla cada vez, hay que seleccionar la tecla a medir
//y esperar un tiempo para que se estabilice el multiplexor analógico y el amplificador.


//unsigned char EstadoTouch;
//static unsigned char EstadoTouchAnterior;
//static _Bool f_ValorInstantaneoTouchActualizado;
//static unsigned char TeclaDireccionada;
//unsigned int ValorReposoTouch[NUMERO_TOUCH];
//unsigned int ValorInstantaneoTouch[NUMERO_TOUCH];
//static unsigned int TimeoutCalibracion;
//static unsigned int TimeoutCalibracionInicial;
//#define TIMEOUT_CALIBRACION_TOUCH_LIBRE		(1*60*(1000/BASE_TIEMPOS))//5sg
//#define TIMEOUT_CALIBRACION_TOUCH_PULSADO	(3*60*(1000/BASE_TIEMPOS))//3 minutos
//#define TIMEOUT_CALIBRACION_TOUCH_INICIAL	(3000/BASE_TIEMPOS)//2 segundo

//////////////////////////////////////////////////////////////////////////////////////////////////
uint8_t PausaTouch;
uint8_t EstadoTouch;
_Bool f_ValorInstantaneoActualizado;
_Bool f_ValorInstantaneoActualizado2;
uint8_t NumeroDeMedida;
#ifdef COMPILAR_PIROLISIS
	uint16_t  ValorReposo[NUMERO_TOUCH+4];
	uint16_t  ValorReposo0[NUMERO_TOUCH+4];
	uint16_t  ValorReposo1[NUMERO_TOUCH+4];
	uint16_t  ValorReposo2[NUMERO_TOUCH+4];
	uint16_t  ValorReposo3[NUMERO_TOUCH+4];
	uint16_t  ValorReposo4[NUMERO_TOUCH+4];

	uint16_t ValorInstantaneo[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneo0[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneo1[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneo2[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneo3[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneo4[NUMERO_TOUCH+4];

	uint16_t ValorInstantaneoTouch0[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneoTouch1[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneoTouch2[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneoTouch3[NUMERO_TOUCH+4];
	uint16_t ValorInstantaneoTouch4[NUMERO_TOUCH+4];

	int16_t VariacionTouch[NUMERO_TOUCH+4];
	int16_t VariacionTouch0[NUMERO_TOUCH+4];
	int16_t VariacionTouch1[NUMERO_TOUCH+4];
	int16_t VariacionTouch2[NUMERO_TOUCH+4];
	int16_t VariacionTouch3[NUMERO_TOUCH+4];
	int16_t VariacionTouch4[NUMERO_TOUCH+4];
#else
	uint16_t  ValorReposo[NUMERO_TOUCH+2];
	uint16_t  ValorReposo0[NUMERO_TOUCH+2];
	uint16_t  ValorReposo1[NUMERO_TOUCH+2];
	uint16_t  ValorReposo2[NUMERO_TOUCH+2];
	uint16_t  ValorReposo3[NUMERO_TOUCH+2];
	uint16_t  ValorReposo4[NUMERO_TOUCH+2];

	uint16_t ValorInstantaneo[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneo0[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneo1[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneo2[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneo3[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneo4[NUMERO_TOUCH+2];

	uint16_t ValorInstantaneoTouch0[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneoTouch1[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneoTouch2[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneoTouch3[NUMERO_TOUCH+2];
	uint16_t ValorInstantaneoTouch4[NUMERO_TOUCH+2];

	int16_t VariacionTouch[NUMERO_TOUCH+2];
	int16_t VariacionTouch0[NUMERO_TOUCH+2];
	int16_t VariacionTouch1[NUMERO_TOUCH+2];
	int16_t VariacionTouch2[NUMERO_TOUCH+2];
	int16_t VariacionTouch3[NUMERO_TOUCH+2];
	int16_t VariacionTouch4[NUMERO_TOUCH+2];
#endif

static uint8_t TimerTouchPositivo[NUMERO_TOUCH];
static uint8_t TimerTouchNegativo[NUMERO_TOUCH];
int16_t VariacionTotalTouch;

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
	  //5, //S2
	  //5, //S3
	  //5  //S4
	  10, //S2
	  10, //S3
	  10  //S4
	#else
        #ifdef COMPILAR_3340609
            9,//10-1,//15, //S2 // En el ETNA 3340609 han solicitado más sensibilidad
            9,//15-1,//15, //S3
            9 //12-1,//15  //S4
        #else
            11,//10-1,//15, //S2
            11,//15-1,//15, //S3
            11 //12-1,//15  //S4
        #endif
	#endif
#endif
};




#define	HISTERESIS 0
#ifdef COMPILAR_5_TECLAS
	#define	NUMERO_ADYACENCIAS	8
	const unsigned int Adyacencias[3*NUMERO_ADYACENCIAS]=
	{//Diferencia máxima de señal entre 2 teclas adyacentes para considerar que la menor está pulsada

		0	,	1	,	3	,	//	S0	sobre	S1
		1	,	0	,	3	,	//	S1	sobre	S0
		1	,	2	,	3	,	//	S1	sobre	S2
		2	,	1	,	3	,	//	S2	sobre	S1
		2	,	3	,	3	,	//	S2	sobre	S3
		3	,	3	,	3	,	//	S3	sobre	S2
		3	,	4	,	5	,	//	S3	sobre	S4
		4	,	3	,	5	,	//	S4	sobre	S3
	};
#endif
#ifdef COMPILAR_3_TECLAS
	#define	NUMERO_ADYACENCIAS	4
	const unsigned int Adyacencias[3*NUMERO_ADYACENCIAS]=
	{//Diferencia máxima de señal entre 2 teclas adyacentes para considerar que la menor está pulsada
			0	,	1	,	20,	//	S1	sobre	S2
			1	,	0	,	20,	//	S2	sobre	S1
			1	,	2	,	20,	//	S2	sobre	S3
			2	,	1       ,	20	//	S3	sobre	S2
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

void ResetTouchX(void)
{
	uint8_t c;

	PausaTouch=(300/BASE_TIEMPOS);
	EstadoTouch=0;
	for(c=0;c<NUMERO_TOUCH;c++)
	{
		//ValorInstantaneo	[c]=0;
		ValorReposo			[c]=0;
		TimerTouchPositivo	[c]=0;
		TimerTouchNegativo	[c]=0;
	}
	f_ValorInstantaneoActualizado=0;
	NumeroDeMedida=0;
//	LeeAD(ADC1_CHANNEL_TOUCH);//empezamos el muestreo de los touch.
//	DireccionaTecla();
}

void ScanTouch(void)
{
	uint8_t c;

	if (!f_ValorInstantaneoActualizado)return;//Esperar que se lean todos los datos desde la interrupcion
	for(c=0;c<NUMERO_CANALES_AD;c++)
	{
		ValorInstantaneo0[c]=ValorInstantaneoTouch0[c]/(NUMERO_MEDIDAS);
		ValorInstantaneo1[c]=ValorInstantaneoTouch1[c]/(NUMERO_MEDIDAS);
		ValorInstantaneo2[c]=ValorInstantaneoTouch2[c]/(NUMERO_MEDIDAS);
		ValorInstantaneo3[c]=ValorInstantaneoTouch3[c]/(NUMERO_MEDIDAS);
		ValorInstantaneo4[c]=ValorInstantaneoTouch4[c]/(NUMERO_MEDIDAS);
		ValorInstantaneoTouch0[c]=0;
		ValorInstantaneoTouch1[c]=0;
		ValorInstantaneoTouch2[c]=0;
		ValorInstantaneoTouch3[c]=0;
		ValorInstantaneoTouch4[c]=0;
		ValorInstantaneo[c]=(ValorInstantaneo0[c]+ValorInstantaneo1[c]+ValorInstantaneo2[c]+ValorInstantaneo3[c]+ValorInstantaneo4[c])/5;
		VariacionTouch[c]=ValorInstantaneo[c]-ValorReposo[c];
		VariacionTouch0[c]=ValorInstantaneo0[c]-ValorReposo0[c];
		VariacionTouch1[c]=ValorInstantaneo1[c]-ValorReposo1[c];
		VariacionTouch2[c]=ValorInstantaneo2[c]-ValorReposo2[c];
		VariacionTouch3[c]=ValorInstantaneo3[c]-ValorReposo3[c];
		VariacionTouch4[c]=ValorInstantaneo4[c]-ValorReposo4[c];
	}
#ifdef COMPILAR_PIROLISIS
	#ifdef COMPILAR_5_TECLAS
		for(c=1;c<MEDIDAS_POTENCIOMETRO;c++)
		{
			TemperaturaConsigna_ADC[c]=TemperaturaConsigna_ADC[c-1]	;
		}
		TemperaturaConsigna_ADC[0]=ValorInstantaneo[0]/(NUMERO_MEDIDAS*5);
		TemperaturaHorno_ADC=ValorInstantaneo[3];
		//ValorInstantaneo[5]=ValorInstantaneo[6]=0;
	#endif
	#ifdef COMPILAR_3_TECLAS
		for(c=1;c<MEDIDAS_POTENCIOMETRO;c++)
		{
			TemperaturaConsigna_ADC[c]=TemperaturaConsigna_ADC[c-1]	;
		}
		TemperaturaConsigna_ADC[0]=ValorInstantaneo[NUMERO_CANALES_AD-1];
		TemperaturaHorno_ADC=ValorInstantaneo[3];
	#endif
#endif

	f_ValorInstantaneoActualizado=0;
	f_ValorInstantaneoActualizado2=1;
}

void TouchX(void)
{
	uint8_t c;
	uint8_t d;
//	signed char RuidoComun;
	ScanTouch();
	if (PausaTouch)
		PausaTouch--;
	else if (f_ValorInstantaneoActualizado2)
	{
		f_ValorInstantaneoActualizado2=0;
		if (ValorReposo[0]==0)
		{//Guardar los valores de referencia de cada tecla
			for(c=0;c<NUMERO_TOUCH;c++)
			{
				ValorReposo[c]=ValorInstantaneo[c];
				ValorReposo0[c]=ValorInstantaneo0[c];
				ValorReposo1[c]=ValorInstantaneo1[c];
				ValorReposo2[c]=ValorInstantaneo2[c];
				ValorReposo3[c]=ValorInstantaneo3[c];
				ValorReposo4[c]=ValorInstantaneo4[c];
			}
		}
		else if (EstadoTouch==0)
		{//Hasta ahora no hay tecla pulsada
			for(VariacionTotalTouch=0,c=0;c<NUMERO_TOUCH;c++)
			{
				//VariacionTouch[c]=ValorInstantaneo[c]-ValorReposo[c];
				VariacionTotalTouch+=VariacionTouch0[c];
			}

//			if (VariacionTotalTouch/32<0)
//				RuidoComun=0;
//			else if (VariacionTotalTouch/32<256)
//				RuidoComun=(unsigned char)(VariacionTotalTouch/32);
//			else
//				RuidoComun=255;


			for(c=0;c<NUMERO_TOUCH;c++)
			{//Comprobar si se pulsa alguna tecla
				if (((ValorInstantaneo0[c]>ValorReposo0[c])&&(VariacionTouch0[c]>ValorUmbral[c]))&&
					((ValorInstantaneo1[c]>ValorReposo1[c])&&(VariacionTouch1[c]>ValorUmbral[c]))&&
					((ValorInstantaneo2[c]>ValorReposo2[c])&&(VariacionTouch2[c]>ValorUmbral[c]))&&
					((ValorInstantaneo3[c]>ValorReposo3[c])&&(VariacionTouch3[c]>ValorUmbral[c]))&&
					((ValorInstantaneo4[c]>ValorReposo4[c])&&(VariacionTouch4[c]>ValorUmbral[c]))&&
					((ValorInstantaneo[c]>ValorReposo[c])&&(VariacionTouch[c]>ValorUmbral[c])))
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
						d=ValorReposo[c]-ValorInstantaneo[c];
//						if (d>0)
						{
							TimerTouchNegativo[c]++;
//							if ((d>ValorUmbral[c]/2)||(TimerTouchNegativo[c]>=(400/BASE_TIEMPOS)))
//							{//Si la bajada es abrupta durante más de (puede ser que se haya calibrado antes con el dedo puesto)
//
//								ValorReposo[c]--;	//si es suave, esperar unos 400ms antes de calibrar
//								TimerTouchNegativo[c]=0;
//							}
							if (TimerTouchNegativo[c]>=(120/BASE_TIEMPOS))
							{
								ValorReposo[c]--;	//si es suave, esperar unos 400ms antes de calibrar
								ValorReposo0[c]--;
								ValorReposo1[c]--;
								ValorReposo2[c]--;
								ValorReposo3[c]--;
								ValorReposo4[c]--;
								TimerTouchNegativo[c]=0;
							}
//							if (d>ValorUmbral[c]/2)
//							{//Si la bajada es abrupta durante más de (puede ser que se haya calibrado antes con el dedo puesto)
//								if (TimerTouchNegativo[c]>=(100/BASE_TIEMPOS))
//								{
//									ValorReposo[c]--;	//si es suave, esperar unos 400ms antes de calibrar
//									TimerTouchNegativo[c]=0;
//								}
//							}


						}
					 	TimerTouchPositivo[c]=0;
					}
					else if (ValorInstantaneo[c]>ValorReposo[c])
					{//Si la señal sube, puede haber pulsación, calibrar lentamente
						d=ValorInstantaneo[c]-ValorReposo[c];
//						if (d>0)
						{
							TimerTouchPositivo[c]++;
							if (TimerTouchPositivo[c]>=120/BASE_TIEMPOS)//cada unos 2s se ajusta la referencia una unidad
							{
								ValorReposo[c]++;
								ValorReposo0[c]++;
								ValorReposo1[c]++;
								ValorReposo2[c]++;
								ValorReposo3[c]++;
								ValorReposo4[c]++;
								TimerTouchPositivo[c]=0;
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
								ValorReposo0[c]=ValorInstantaneo0[c];
								ValorReposo1[c]=ValorInstantaneo1[c];
								ValorReposo2[c]=ValorInstantaneo2[c];
								ValorReposo3[c]=ValorInstantaneo3[c];
								ValorReposo4[c]=ValorInstantaneo4[c];
							}
						}
					}
				}
			}
//			EstadoTouch=0;
			for(c=0;c<NUMERO_TOUCH;c++)						//Comprobar las pulsaciones de las teclas
			{
				d=0;
				if (ValorInstantaneo[c]>ValorReposo[c])
					d=ValorInstantaneo[c]-ValorReposo[c];
				if (d>ValorUmbral[c])
					EstadoTouch|=FlagsTecla[c];
				else if (d<ValorUmbral[c]-HISTERESIS)
					EstadoTouch&=(~FlagsTecla[c]);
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
		//LeeAD(ADC1_CHANNEL_3);
	}
	//LeeAD(ADC1_CHANNEL_3);
}


