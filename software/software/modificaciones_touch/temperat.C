//Lectura de la sonda de temperatura del horno y de la sonda de carne
#ifdef COMPILAR_PIROLISIS
#include "compiler.h"
#include "iodefine.h"
#include "ad.h"
#include "temperat.h"
#include "control.h"

//--------------------Variables de la medida de temperatura del horno---------------------------------
//La temperatura se calcula con ecuaciones lineales por tramos de la forma:
//Temperatura=ValorAD*GananciaProducto/GananciaDivision-Offset
//La temperatura real en el centro del horno depende de las funciones activadas
//Por ejemplo con el grill activado la temperatura medida es mayor que la real
#define NUMERO_TRAMOS_SONDA		10
#define TEMPERATURA_HORNO_MAXIMA		500
uint16_t TemperaturaHorno;
uint16_t TemperaturaMinMedida;
int16_t VariacionTemperatura;

//--------------------Variables genéricas de la tarea de medida de temperaturas-----------------------
uint8_t c;
int16_t i;
//--------------------Variables temporales para calcular la temperatura partiendo del A/D-------------
static uint16_t ValorAD;
static uint16_t Temperatura;
static uint8_t Tramo;

//const uint16_t LimiteSuperiorTramo	[NUMERO_TRAMOS_SONDA]={255,372,475,565,644,718,784,843,897,946};
//const uint8_t GananciaProducto	[NUMERO_TRAMOS_SONDA]={3,38,33,5,50,25,25,50,25,50};
//const uint8_t GananciaDivision	[NUMERO_TRAMOS_SONDA]={8,89,68,9,79,37,33,59,27,49};
//const uint16_t Offset			[NUMERO_TRAMOS_SONDA]={46,59,81,114,158,185,244,314,381,465};

const uint16_t LimiteSuperiorTramo	[NUMERO_TRAMOS_SONDA]={264,380,481,572,652,725,790,849,903,953};
const uint8_t GananciaProducto	[NUMERO_TRAMOS_SONDA]={3,25,45,50,5,50,10,50,25,1};
const uint8_t GananciaDivision	[NUMERO_TRAMOS_SONDA]={8,58,91,91,8,73,13,59,27,1};
const uint16_t Offset			[NUMERO_TRAMOS_SONDA]={49,64,88,114,158,197,258,319,386,453};

//static  int8_t OffsetAO;
uint16_t LeeTemperaturaHorno(void)
{
	ValorAD=TemperaturaHorno_ADC;
	//ValorAD-=OffsetAO;//No hay posibilidad de desbordamiento porque se restan 10ºC como mucho y el AO no puede medir menos de 25ºC

	for (Tramo=0;Tramo<NUMERO_TRAMOS_SONDA;Tramo++)
	{
		if (ValorAD<LimiteSuperiorTramo[Tramo])
			break;
	}
	if (Tramo>=NUMERO_TRAMOS_SONDA)
		ValorAD=TEMPERATURA_HORNO_MAXIMA;
	else
	{
		ValorAD*=GananciaProducto[Tramo];
		ValorAD/=GananciaDivision[Tramo];
		if(ValorAD>Offset[Tramo]){ValorAD-=Offset[Tramo];}
		else{ValorAD=0;}
		
	}
	Temperatura=ValorAD;
	if(ValorAD>0x1F4)
		Temperatura=0x1F4;//prevenir desbordamientos
	return Temperatura;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//--------------------Variables de la medida de temperatura del horno---------------------------------
//La temperatura se calcula con ecuaciones lineales por tramos de la forma:
//Temperatura=ValorAD*GananciaProducto/GananciaDivision-Offset
//La temperatura real en el centro del horno depende de las funciones activadas
//Por ejemplo con el grill activado la temperatura medida es mayor que la real
#define NUMERO_MEDIDAS_HORNO			4
int16_t HistoriaTemperaturaHorno[NUMERO_MEDIDAS_HORNO];


//IMPORTANTE: LA COMPENSACIÓN NO PUEDE SER MENOS QUE -4 PORQUE CON CONSIGNA 250 NUNCA SE APAGARÍA (255-5=250)
//IMPORTANTE: LA COMPENSACIÓN NO PUEDE SER MENOS QUE -4 PORQUE CON CONSIGNA 250 NUNCA SE APAGARÍA (255-5=250)
const uint8_t	Temperatura_TurboHK				[]={150,160,170,180,190,200,210,220,230,240};
const int8_t	Compensacion_TurboHK			[]={0,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10};
//const uint8_t	Temperatura_TurboH600	 		[]={50,100,125,140,150,163,175,187,200,225,230,235,238,242,245};
//const int8_t	Compensacion_TurboH600			[]={5,6,7,8,7,6,5,4,3,2,1,0,-1,-2,-3,-4};
//const uint8_t	Temperatura_TurboH600	 		[]={64,70,76,90,112,120,125,130,134,136,139,142,145,146,147,150,152,154,157,159,162,165,185,192,197,200,204,207,210,213,215,217,219,220,222,224,225,227,228,230,232,234,235,236,237,239,241,240,244,245,247,248,250};
//const int8_t	Compensacion_TurboH600			[]={11,10,9,8,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0,-1,-2,-3,-4};
//const uint8_t	Temperatura_TurboH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,195,199,202,206,209,213,216,220,223,227,230	};//U221,U222
//const int8_t	Compensacion_TurboH600			[]={4 ,5 ,6 ,7 ,8 ,9 ,10,11,12 ,11 ,10 ,9  ,10 ,9  ,8  ,7  ,6  ,5  ,4  ,3  ,2  ,1  		};//U221,U222
const uint8_t	Temperatura_PiroH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,195,199,202,206,209,213,216,220,223,227,230	};//U223
const int8_t	Compensacion_PiroH600			[]={4 ,5 ,6 ,7 ,8 ,9 ,10,11,12 ,11 ,10 ,9  ,10 ,9  ,8  ,7  ,6  ,5  ,4  ,3  ,2  ,1  		};//U223
//const uint8_t	Temperatura_TurboH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,195,199,202,206,209,213,216,220,223,227,230	};//U223
//const int8_t	Compensacion_TurboH600			[]={-11,-10,-9,-8,-7,-6,-5,-4,-3,-4,-5,-6,-5,-6,-7,-8,-9,-10,-11,-12,-13,-14			};//U223
//const uint8_t	Temperatura_TurboH600	 		[]={90,117,143,170,180,190,200,210,220,230,240};//U008
//const int8_t	Compensacion_TurboH600			[]={3 ,2  ,1  ,0  ,-1 ,-2 ,-3 ,-4 ,-5 ,-6 ,-7,-8};//U008
const uint8_t	Temperatura_TurboH600	 		[]={90 ,117,143,170,180,190,200,210,220,230,240};//U009
const int8_t	Compensacion_TurboH600			[]={-7 ,-8 ,-9 ,-10,-11,-12,-13,-14,-15,-16,-17,-18};//U009

												   
//const uint8_t	Temperatura_ECO_H600	 		[]={0};
//const int8_t	Compensacion_ECO_H600			[]={0,0};U229
//const int8_t	Compensacion_ECO_H600			[]={10,10};

//const uint8_t	Temperatura_EstaticoH600 		[]={50,65,75,80,85,88,90,95,100,150,175,200,225,250};
//const uint8_t	Compensacion_EstaticoH600		[]={10,11,12,13,14,15,16,17,18,19,20,19,18,19,20};
//const uint8_t	Temperatura_EstaticoH600 		[]={90,95,97,100,102,104,105,108,110,113,114,117,120,130,134,136,138,140,141,142,143,145,146,147,148,150,151,152,153,155,156,157,158,160,162,164,166,167,168,170,173,175,180,183,187,200,210,215,217,220,222,224,226,228,230,232,234,236,237,238,239,240,242,244,246,248,250};
//const uint8_t	Compensacion_EstaticoH600		[]={30,31,30,29,28,27,26,25,24,23,22,21,20,19,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29};
//const uint8_t	Temperatura_EstaticoH600 		[]={70,75,80,85,90,95,100,105,110,115,120,125,130,135,138,141,143,146,149,151,154,157,159,162,165,168,170,173,176,178,188,190,192,195,197,199,201,203,205,207,209,211,213,216,218,220,222,224,226,228,230,232,234,237,239};//U221,U222
//const uint8_t	Compensacion_EstaticoH600		[]={8 ,9 ,10,11,12,13,14, 15 ,16 ,17 ,18 ,19 ,20 ,21 ,22 ,23 ,24 ,25 ,26 ,27 ,28 ,29 ,30 ,31 ,32 ,33 ,34 ,35 ,36 ,37 ,38 ,39 ,38 ,37 ,36 ,35 ,34 ,33 ,32 ,31 ,30 ,29 ,28 ,27 ,26 ,25 ,24 ,23 ,22 ,21 ,20 ,19 ,18 ,17};//U221,U222
//const uint8_t	Temperatura_EstaticoH600 		[]={70,75,80,85,90,95,100,105,110,115,120,125,130,140,150,160,170,177,185,192,200,217	};//U223
//const uint8_t	Compensacion_EstaticoH600		[]={8 ,9 ,10,11,12,13,14 ,15 ,16 ,17 ,18 ,19 ,20 ,21 ,22 ,23 ,24 ,23 ,22 ,21 ,20 ,19 ,18};//U223
const uint8_t	Temperatura_EstaticoH600 		[]={83,97,112,126,141,155,170,184,199,213,228};
const uint8_t	Compensacion_EstaticoH600		[]={17,18,19 ,20 ,21 ,22 ,23 ,24 ,25 ,26 ,27,28	};
	

//const uint8_t	Temperatura_EstaticoHK			[]={50,60,75,82,90,97,102,110,115,120,126,133,140,145,150,155,160,165,170,175,177,180,184,186,188,190,193,196,200,210,212,214};
//const uint8_t	Compensacion_EstaticoHK			[]={8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,36,35,34};
const uint8_t	Temperatura_EstaticoHK			[]={100,108,117,125,133,142,150,158,167,175,183,192,200};
const uint8_t	Compensacion_EstaticoHK			[]={17,18,19,20,21,22,23,24,25,26,27,28,29,30};

//const uint8_t	Temperatura_ECO_HK				[]={0};
//const uint8_t	Compensacion_ECO_HK				[]={0,0};


int8_t CompensacionTemperatura;
//static int16_t  SumaCompensacionTemperatura;
//static uint8_t NumeroCompensacionTemperatura;
static int8_t compensacion;
static uint8_t TimeoutCompensacion;

//uint16_t TemperaturaConsigna_ADC_Anterior;

#define TIMEOUT_COMPENSACION_APAGADO	60	//Tiempo que tarda en pasar de compensación de una función a apagado
#define TIMEOUT_COMPENSACION			1	//Tiempo que tarda en cambiar 1ºC de compensación

void ResetMedidaTemperaturaX(void)
{
	TemperaturaHorno=LeeTemperaturaHorno();
	for(c=0;c<NUMERO_MEDIDAS_HORNO;c++)
	{
		HistoriaTemperaturaHorno[c]=TemperaturaHorno;
	}
}

void MedidaTemperaturaX(void)//Ejecutar cada 1s
{
	c=NUMERO_MEDIDAS_HORNO;
	while(--c)
	{
		HistoriaTemperaturaHorno[c]=HistoriaTemperaturaHorno[c-1];
	}
	HistoriaTemperaturaHorno[0]=LeeTemperaturaHorno();
/////////////////////////
	switch(FuncionCocinado)
	{
		case ESTATICO_H600:
		case HYDROCLEAN_H600:
			c=sizeof(Compensacion_EstaticoH600);
			do compensacion=Compensacion_EstaticoH600[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_EstaticoH600[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
		case TURBO_H600:
		case DEFROST_H600:
		case ECO1_H600:
		case ECO2_H600:
		//case PIRO_H600:
			c=sizeof(Compensacion_TurboH600);
			do compensacion=Compensacion_TurboH600[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_TurboH600[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
		//case ECO1_H600:
		//case ECO2_H600:
		//	c=sizeof(Compensacion_ECO_H600);
		//	do compensacion=Compensacion_ECO_H600[--c];
		//	while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_ECO_H600[c-1]));
		//	TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		//break;
		case PIRO_H600:
			c=sizeof(Compensacion_PiroH600);
			do compensacion=Compensacion_PiroH600[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_PiroH600[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;	
		break;
		case ESTATICO_HK:
		case HYDROCLEAN_HK:
			c=sizeof(Compensacion_EstaticoHK);
			do compensacion=Compensacion_EstaticoHK[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_EstaticoHK[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
		case TURBO_HK:
		case DEFROST_HK:
		case ECO1_HK:
		case ECO2_HK:
		case PIRO_HK:
			c=sizeof(Compensacion_TurboHK);
			do compensacion=Compensacion_TurboHK[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_TurboHK[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
		//case ECO1_HK:
		//case ECO2_HK:
		//	c=sizeof(Compensacion_ECO_HK);
		//	do compensacion=Compensacion_ECO_HK[--c];
		//	while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_ECO_HK[c-1]));
		//	TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		//break;
			default:
			if (TimeoutCompensacion)
				TimeoutCompensacion--;
			else
			{
				if (compensacion>0)
					compensacion--;
				else if (compensacion<0)
					compensacion++;
				TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
			}
			break;
	}

//////////////////////////////////////////////////////////////////////////
//	SumaCompensacionTemperatura+=compensacion;
//	if (++NumeroCompensacionTemperatura>=TIMEOUT_COMPENSACION)
//	{
//		NumeroCompensacionTemperatura=0;
//		if (SumaCompensacionTemperatura>(CompensacionTemperatura*TIMEOUT_COMPENSACION))
//			CompensacionTemperatura++;
//		else if (SumaCompensacionTemperatura<(CompensacionTemperatura*TIMEOUT_COMPENSACION))
//			CompensacionTemperatura--;
//		SumaCompensacionTemperatura=0;
//	}

//	HistoriaTemperaturaHorno[0]+=CompensacionTemperatura;
//	if (HistoriaTemperaturaHorno[0]<CompensacionTemperatura)//desbordamiento
//   		HistoriaTemperaturaHorno[0]=0xFF;
//	i=0;
//	for (c=0;c<NUMERO_MEDIDAS_HORNO;c++)
//	{
//		i+=HistoriaTemperaturaHorno[c];
//	}
//	TemperaturaHorno=i/NUMERO_MEDIDAS_HORNO;
//////////////////////////////////////////////////////////////////////////
	//TemperaturaHorno=HistoriaTemperaturaHorno[0];
//////////////////////////////////////////////////////////////////////////
//	VariacionTemperatura=0;
	if(TemperaturaMinMedida>HistoriaTemperaturaHorno[0]){TemperaturaMinMedida=HistoriaTemperaturaHorno[0];VariacionTemperatura=0;}
    else{VariacionTemperatura=HistoriaTemperaturaHorno[0]-TemperaturaMinMedida;}
//	VariacionTemperatura=HistoriaTemperaturaHorno[0]-TemperaturaMinMedida;
	if (compensacion>CompensacionTemperatura)
		CompensacionTemperatura++;
	else if (compensacion<CompensacionTemperatura)
		CompensacionTemperatura--;

	HistoriaTemperaturaHorno[0]+=CompensacionTemperatura;
	TemperaturaHorno=HistoriaTemperaturaHorno[0];
}
//const uint16_t TramosSondaConsigna[42]={100,239,254,269,284,299,314,329,344,359,374,389,404,419,434,449,464,479,494,509,524,539,554,569,584,599,614,629,644,659,674,689,704,719,734,749,764,779,794,809,824,839};
//const uint16_t TramosSondaConsigna[42]={112,129,146,163,180,197,214,231,248,265,282,299,316,333,350,367,384,401,418,435,452,469,486,503,520,537,554,571,588,605,622,639,656,673,690,707,724,741,758,775,792,805};
//const uint16_t TramosSondaConsigna[42]={112,128,144,160,176,192,208,224,240,256,272,288,304,320,336,352,368,384,400,416,432,448,464,480,496,512,528,544,560,576,592,608,624,640,656,672,688,704,720,736,752,768};
//const uint16_t TramosSondaConsigna[42]={300,314,328,342,356,370,384,398,412,426,440,454,468,482,496,510,524,538,552,566,580,594,608,622,636,650,664,678,692,706,720,734,748,762,776,790,804,818,832,846,860,874};
const uint16_t TramosSondaConsigna[42]={153,173,193,214,234,254,274,295,315,335,356,376,396,417,437,457,478,498,518,538,559,579,599,620,640,660,681,701,721,742,762,782,802,823,843,863,884,904,924-8,945-16,965-24,985-32};


uint16_t ValorADCConsigna;
uint16_t RepeticionValor;
uint16_t RepeticionValorAnterior;

uint8_t LeeTemperaturaConsigna(void)
{
	uint16_t i=0;
	uint8_t c;
	for(c=0;c<MEDIDAS_POTENCIOMETRO;c++){i+=TemperaturaConsigna_ADC[c];}
	RepeticionValor=i/MEDIDAS_POTENCIOMETRO;

	if(RepeticionValor>=RepeticionValorAnterior){i=RepeticionValor-RepeticionValorAnterior;}
	else{i=RepeticionValorAnterior-RepeticionValor;}
	
	if(i>7)
	{
		ValorADCConsigna=0;
		for(c=0;c<42;c++)
		{
			if(RepeticionValor>=TramosSondaConsigna[c]){ValorADCConsigna=c;}
		}
                RepeticionValorAnterior=RepeticionValor;
	}
        if(ValorADCConsigna==0){i=20;}
	else{i=((ValorADCConsigna-1)*5)+50;}
	return i;
}
#endif



