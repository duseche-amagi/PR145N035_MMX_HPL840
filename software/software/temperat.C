#include "compiler.h"
#include "temperat.h"

//Lectura de la sonda de temperatura del horno y de la sonda de carne
#ifdef COMPILAR_PIROLISIS
#include "iodefine.h"
#include "ad.h"
#include "control.h"

//--------------------Variables de la medida de temperatura del horno---------------------------------
//La temperatura se calcula con ecuaciones lineales por tramos de la forma:
//Temperatura=ValorAD*GananciaProducto/GananciaDivision-Offset
//La temperatura real en el centro del horno depende de las funciones activadas
//Por ejemplo con el grill activado la temperatura medida es mayor que la real
#define NUMERO_TRAMOS_SONDA		10
#define TEMPERATURA_HORNO_MAXIMA		500
uint16_t TemperaturaHorno;
#ifdef COMPILAR_PIZZAMASTER
uint16_t TemperaturaPT1000;
#endif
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
#if (defined(COMPILAR_HLB820)||defined(COMPILAR_SINTURBO))
	const uint8_t	Temperatura_TurboHK				[]={90,104,118,133,147,161,175,200,225};//B004
	const int8_t	Compensacion_TurboHK			[]={-2+10,-1+10,0+10,1+10,2+10,3+10,4+10,5+10,6+10,7+10};//B004
	
	const uint8_t	Temperatura_PiroH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,195,199,202,206,209,213,216,220,223			};//U223
	const int8_t	Compensacion_PiroH600			[]={4 ,5 ,6 ,7 ,8 ,9 ,10,11,12 ,11 ,10 ,9  ,10 ,9  ,8  ,7  ,6  ,5  ,4  ,3  ,2  ,1  		};//U223
	
	const uint8_t	Temperatura_TurboH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,202,214,226,238,240   };	
	const int8_t	Compensacion_TurboH600			[]={3 ,4 ,5 ,6 ,7 ,8 ,9 ,10,11 ,10 ,9  ,8  ,7  ,6  ,7  ,8  ,9  ,10};
	
	const uint8_t	Temperatura_ECO_H600	 		[]={0};
	const int8_t	Compensacion_ECO_H600			[]={10,10};//b001
	
	const uint8_t	Temperatura_EstaticoH600 		[]={70,75,80,85,90,95,100,105,110,115,120,125,130,140,150,160,170,177,185,192,200,217	};//U223
	const uint8_t	Compensacion_EstaticoH600		[]={8 ,9 ,10,11,12,13,14 ,15 ,16 ,17 ,18 ,19 ,20 ,21 ,22 ,23 ,24 ,23 ,22 ,21 ,20 ,19 ,18};//U223
	
	const uint8_t	Temperatura_EstaticoHK			[]={88,	92,	95,	98,	101,104,108,111,114,117,120,124,127,130,133,136,140,143,146,149,152,156,159,162,165,168,178,186,194,202,210,218,226,234,242		};//b008
	const uint8_t	Compensacion_EstaticoHK			[]={10,	11,	12,	13,	14 ,15 ,16 ,17 ,18 ,19 ,20 ,21 ,22 ,23 ,24 ,25 ,26 ,27 ,28 ,29 ,30 ,31 ,32 ,33 ,34 ,35 ,34 ,33 ,32 ,31 ,30 ,29 ,28 ,27 ,26,25	};//b008
	
	const uint8_t	Temperatura_ECO_HK				[]={155,162,168,175,182,188};	
	const uint8_t	Compensacion_ECO_HK				[]={10 ,11 ,12 ,13 ,14 ,15,16};
#else
	const uint8_t	Temperatura_PiroH600	 		[]={70,74,78,81,85,89,93,96,100,115,130,145,195,199,202,206,209,213,216,220,223,227,230	};//U223
	const int8_t	Compensacion_PiroH600			[]={4 ,5 ,6 ,7 ,8 ,9 ,10,11,12 ,11 ,10 ,9  ,10 ,9  ,8  ,7  ,6  ,5  ,4  ,3  ,2  ,1  		};//U223

//	const uint8_t	Temperatura_TurboH600	 		[]={90 ,117,143,170,180,190,200,210,220,230,240};//U009
//	const int8_t	Compensacion_TurboH600			[]={-7 ,-8 ,-9 ,-10,-11,-12,-13,-14,-15,-16,-17,-18};//U009
#ifdef COMPILAR_PIZZAMASTER 
    #ifdef COMPILAR_33406XX_MPZZ_KAG
        const uint16_t	Temperatura_TurboH600       []={ 56, 68, 81, 93,105,118,130,143,155,168,175,182,189,196,203,210,218,225,232,239,246,253,261,268};
        const int8_t	Compensacion_TurboH600      []={ 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0, -1, -2, -3, -4, -5, -6, -7, -8, -9,-10,-11,-12,-13};    
    #else
        const uint16_t	Temperatura_TurboH600       []={ 53, 64, 75, 86, 97,108,119,130,141,152,163,174,178,183,187,192,197,201,206,211,215,220,225,229,234,238,243,248,252};
        const int8_t	Compensacion_TurboH600      []={  7,  6,  5,  4,  3,  2,  1,  0, -1, -2, -3, -4, -5, -6, -7, -8, -9,-10,-11,-12,-13,-14,-15,-16,-17,-18,-19,-20,-21,-26};          
    #endif
#else
    const uint16_t  Temperatura_TurboH600           []={ 53, 64, 75, 86, 97,108,119,130,141,152,163,174,183,192,201,210,219,228,237,246,255,264};
    const int8_t    Compensacion_TurboH600          []={  7,  6,  5,  4,  3,  2,  1,  0, -1, -2, -3, -4, -5, -6, -7, -8, -9,-10,-11,-12,-13,-14,-15};
    
    const uint8_t	Temperatura_TurboHK				[]={150,160,170,180,190,200,210,220,230,240};
	const int8_t	Compensacion_TurboHK			[]={0,-1,-2,-3,-4,-5,-6,-7,-8,-9,-10};
    
    const uint8_t	Temperatura_EstaticoHK			[]={100,108,117,125,133,142,150,158,167,175,183,192,200};
	const uint8_t	Compensacion_EstaticoHK			[]={17,18,19,20,21,22,23,24,25,26,27,28,29,30};
#endif
    
	const uint8_t	Temperatura_EstaticoH600 		[]={83,97,112,126,141,155,170,184,199,213,228};
	const uint8_t	Compensacion_EstaticoH600		[]={17,18,19 ,20 ,21 ,22 ,23 ,24 ,25 ,26 ,27,28	};	
	

	//V0.17
//    const uint8_t	Temperatura_ECO_H600            []={  0};
//	const int8_t	Compensacion_ECO_H600           []={  7,  7};
    
	const uint8_t	Temperatura_ECO_H600            []={  0};
	const int8_t	Compensacion_ECO_H600           []={  12,  12};
    
#ifdef COMPILAR_PIZZAMASTER
//Comp usanda en pruebas antes del 22/02/23
    //const uint16_t  Temperatura_TurboHK             []={ 51, 65, 79, 94,108,122,137,151,165,180,184,189,193,198,203,207,212,217,221,226,231,235,240,244,249,254,258,263,268,272,277,282,286,291,295,300,305,309,314,319,323,328,333,337,342,346,351,356,360,365,370};
    //const int8_t    Compensacion_TurboHK            []={ -1, -2, -3, -4, -5, -6, -7, -8, -9,-10,-11,-12,-13,-14,-15,-16,-17,-18,-19,-20,-21,-22,-23,-24,-25,-26,-27,-28,-29,-30,-31,-32,-33,-34,-35,-36,-37,-38,-39,-40,-41,-42,-43,-44,-45,-46,-47,-48,-49,-50,-51,-52};
//Usada en pruebas 27/02/23
    //const uint16_t  Temperatura_TurboHK             []={ 77, 98,119,140,161,165,169,173,177,181,185,189,193,197,201,205,209,213,217,221,225,229,233,237,241,245,249,253,257,261,265,269,273,277,281,285,289,293,297,301,305,309,313,317,321,325,329,333,337,341,345,349,353,357,361};
    //const int8_t    Compensacion_TurboHK            []={ 13, 12, 11, 10,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60};

    const uint16_t  Temperatura_TurboHK             []={ 77, 98,119,140,161,165,169,173,177,196,215,234,253,272,291,310,329,348};
    const int8_t    Compensacion_TurboHK            []={ 13, 12, 11, 10,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23}; 
//Usada en pruebas 03/03/23    
    //const uint16_t  Temperatura_EstaticoHK          []={ 51, 66, 81, 96,111,126,141,156,175,194,213,232,251,270,289,308,327,346};
    //const uint8_t   Compensacion_EstaticoHK         []={  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};
    
    const uint16_t  Temperatura_EstaticoHK          []={ 66, 73, 80, 87, 94,101,108,115,122,129,136,143,150,158,166,174,182,190,198,206,214,219,225,231,236,242,248,253,259,265,270,276,282,287,293,299,304,310,316,321,327,333,338,344,350,355,361};
    const uint8_t   Compensacion_EstaticoHK         []={ 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63};    
    
    const uint16_t  Temperatura_GrillSoleraPM       []={ 60, 63, 66, 69, 73, 76, 79, 83, 86, 89, 93, 96, 99,102,106,109,112,116,119,122,126,129,141,153,166,178,191,203,216,228,240,253,265,278,290,303,315,327,340,352,365};
    const uint8_t   Compensacion_GrillSoleraPM      []={  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43};    

//Comp usanda en pruebas antes del 23/02/23    
//    const uint16_t  Temperatura_GrillSoleraPM_HK    []={ 60, 65, 71, 76, 82, 87, 93, 99,104,110,115,121,126,132,138,143,149,154,160,165,171,177,182,188,193,199,204,210,216,220,225,230,235,240,244,249,254,259,264,269,273,278,283,288,293,297,302,307,312,317,322,326,331,336,341,346,350,355,360,365,370};
//    const int8_t   Compensacion_GrillSoleraPM_HK    []={  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0, -1, -2, -3};

    const uint16_t  Temperatura_GrillSoleraPM_HK    []={ 60, 65, 71, 76, 82, 87, 93, 98,104,110,113,117,121,125,129,133,137,140,144,148,152,156,160,164,167,171,175,179,183,187,191,194,198,202,206,210,214,218,221,225,229,233,237,241,245,248,252,256,260,264,268,272,276,279,283,287,291,295,299,303,306,310,314,318,322,326,330,333,337,341,345,349,353,357,360,364};
    const int8_t   Compensacion_GrillSoleraPM_HK    []={  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78};
    
    const uint16_t  Temperatura_PiroHK              []={ 60, 63, 66, 69, 73, 76, 79, 83, 86, 89, 92, 96, 99,102,106,109,112,115,119,122,125,129,217};
    const uint8_t   Compensacion_PiroHK             []={  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};   
#endif
#endif

#ifdef  COMPILAR_SABBAT
//Amagi/imarquez (para bajas temperaturas asociaciadas a función Sabbat)
//const unsigned char	TemperaturaSoleraSabbat			[]={32,45,48,52,59,63,72,75,79,84,90,95};     //V0.03
//const unsigned char	CompensacionSoleraSabbat    	[]={0 , 5, 9, 6, 4, 4, 8, 9,10,12,12,13,14};  //V0.03
const unsigned char	TemperaturaSoleraSabbat			[]={32  ,45  ,48  ,52  ,59  ,63  ,72  ,75  ,79  ,84  ,90  ,95};     //V0.04
const unsigned char	CompensacionSoleraSabbat    	[]={0+5 , 5+5, 9+5, 6+5, 4+5, 4+5, 8+5, 9+5,10+5,12+5,12+5,13+5,14+5};  //V0.04
#endif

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
    SOLO_MPZZ(TemperaturaPT1000=HistoriaTemperaturaHorno[0];)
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
#ifndef  COMPILAR_SABBAT
        case SABBAT_DEFROST_O_CHEF_H600:
#endif        
        
//#if (!defined(COMPILAR_HLB820)&&!defined(COMPILAR_SINTURBO)&&!defined(COMPILAR_PIZZAMASTER))
//		case ECO1_H600:
//		case ECO2_H600:
//#endif
		//case PIRO_H600:
			c=sizeof(Compensacion_TurboH600);
			do compensacion=Compensacion_TurboH600[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_TurboH600[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
//#if (defined(COMPILAR_HLB820)||defined(COMPILAR_SINTURBO)||defined(COMPILAR_PIZZAMASTER))
		case ECO1_H600:
		case ECO2_H600:
			c=sizeof(Compensacion_ECO_H600);
			do compensacion=Compensacion_ECO_H600[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_ECO_H600[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
//#endif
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
        
#ifndef  COMPILAR_SABBAT
        case SABBAT_DEFROST_O_CHEF_HK:
#endif           
		
#if (!defined(COMPILAR_HLB820)&&!defined(COMPILAR_SINTURBO))
		case ECO1_HK:
		case ECO2_HK:
#endif
#ifndef COMPILAR_PIZZAMASTER    //NO ES PIZZAMASTER
		case PIRO_HK:
#endif            
			c=sizeof(Compensacion_TurboHK);
			do compensacion=Compensacion_TurboHK[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_TurboHK[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
#if (defined(COMPILAR_HLB820)||defined(COMPILAR_SINTURBO))
		case ECO1_HK:
		case ECO2_HK:
			c=sizeof(Compensacion_ECO_HK);
			do compensacion=Compensacion_ECO_HK[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_ECO_HK[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
#endif
        
#ifdef  COMPILAR_SABBAT
		case SABBAT_DEFROST_O_CHEF_H600:
		case SABBAT_DEFROST_O_CHEF_HK:
            c=sizeof(CompensacionSoleraSabbat);
			do compensacion=CompensacionSoleraSabbat[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<TemperaturaSoleraSabbat[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
        break;
#endif     

#ifdef COMPILAR_PIZZAMASTER
        case PIRO_HK:      
			c=sizeof(Compensacion_PiroHK);
			do compensacion=Compensacion_PiroHK[--c];
			while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_PiroHK[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
        
		case PIZZAMASTER_H600:                
            c=sizeof(Compensacion_GrillSoleraPM);
            do compensacion=Compensacion_GrillSoleraPM[--c];
            while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_GrillSoleraPM[c-1]));
			TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
		break;
        
        case PIZZAMASTER_HK:          
            c=sizeof(Compensacion_GrillSoleraPM_HK);
            do compensacion=Compensacion_GrillSoleraPM_HK[--c];
            while((c>0)&&(HistoriaTemperaturaHorno[0]<Temperatura_GrillSoleraPM_HK[c-1]));
            TimeoutCompensacion=TIMEOUT_COMPENSACION_APAGADO;
        break;
#endif        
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
#if (!defined(COMPILAR_HLB820)&&!defined(COMPILAR_SINTURBO))
	if(TemperaturaMinMedida>HistoriaTemperaturaHorno[0]){TemperaturaMinMedida=HistoriaTemperaturaHorno[0];VariacionTemperatura=0;}
    else{VariacionTemperatura=HistoriaTemperaturaHorno[0]-TemperaturaMinMedida;}
//	VariacionTemperatura=HistoriaTemperaturaHorno[0]-TemperaturaMinMedida;
#endif
	if (compensacion>CompensacionTemperatura)
		CompensacionTemperatura++;
	else if (compensacion<CompensacionTemperatura)
		CompensacionTemperatura--;

	HistoriaTemperaturaHorno[0]+=CompensacionTemperatura;
	TemperaturaHorno=HistoriaTemperaturaHorno[0];
}

#ifdef COMPILAR_TEMP_275
// SELECTOR DE TEMPERATURA NUEVO QUE VA DESDE 22,5° Angulares HASTA 270° Angulares --> 50°C a 270°C
//const uint16_t TramosSondaConsigna[47]={74,94,113,132,152,171,191,210,229,249,268,288,307,326,346,365,385,404,424,443,462,482,501,521,540,559,579,598,618,637,657,676,695,715,734,754,773,792,812,831,851,870,889,909,928,948,967};
//const uint16_t TramosSondaConsigna[47]={74,93,112,132,151,170,190,209,228,248,267,286,305,325,344,363,383,402,421,441,460,479,499,518,537,557,576,595,614,634,653,672,692,711,730,750,769,788,808,827,846,865,885,904,923,943,953};
const uint16_t TramosSondaConsigna[47]={72,91,111,130,149,169,188,207,226,246,265,284,304,323,342,362,381,400,420,439,458,478,497,516,535,555,574,593,613,632,651,671,690,709,729,748,767,786,806,825,844,864,883,902,922,941,960};
uint16_t ValorADCConsigna;
uint16_t RepeticionValor;
uint16_t RepeticionValorAnterior;

uint16_t LeeTemperaturaConsigna(void)
{
	uint16_t i=0;
	uint16_t c;

	for(c=0;c<MEDIDAS_POTENCIOMETRO;c++){i+=TemperaturaConsigna_ADC[c];}
	RepeticionValor=i/MEDIDAS_POTENCIOMETRO;

	if(RepeticionValor>=RepeticionValorAnterior){i=RepeticionValor-RepeticionValorAnterior;}
	else{i=RepeticionValorAnterior-RepeticionValor;}
	
	if(i>7)
	{
		ValorADCConsigna=0;
		for(c=0;c<(47);c++)
		{
			if(RepeticionValor>=TramosSondaConsigna[c]){ValorADCConsigna=c;}
		}
                RepeticionValorAnterior=RepeticionValor;
	}
        if(ValorADCConsigna==0){i=20;}
	else{i=((ValorADCConsigna-1)*5)+50;}
	return i;
}

#else 
// SELECTOR DE TEMPERATURA NORMAL QUE VA DESDE 45° Angulares HASTA 270° Angulares --> 50°C a 250°C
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
		for(c=0;c<(45+2);c++)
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

#endif



