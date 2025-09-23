#include "compiler.h"
#include "ad.h"
#include "filtro.h"
#include "potenciometro.h"
#include "touch.h"

#if 0//Con potenciómetro de 4K7 270º:
#define ADC_MIN	(  19+3)//medido expetimentalmente cuando el potenciómetro está a un lado
#define ADC_MAX	(1003-3)//medido expetimentalmente cuando el potenciómetro está a un lado
#define TEMPERATURA_MAXIMA	235
#define TEMPERATURA_MINIMA	15
#elif 1//Con potenciómetro de 10K 270º:
#define ADC_MIN	(  10+3)//medido expetimentalmente cuando el potenciómetro está a un lado
#define ADC_MAX	(1012-3)//medido expetimentalmente cuando el potenciómetro está a un lado
    #ifdef COMPILAR_T300
        #define TEMPERATURA_MAXIMA	300
        #define TEMPERATURA_MINIMA	15
    #else
        #define TEMPERATURA_MAXIMA	250
        #define TEMPERATURA_MINIMA	15
    #endif
#elif 0//Con potenciómetro de 10K 330º:
#define ADC_MIN	( 128+3)//medido expetimentalmente cuando el potenciómetro está a un lado 119
#define ADC_MAX	( 904-3)//medido expetimentalmente cuando el potenciómetro está a un lado 916
#define TEMPERATURA_MAXIMA	250
#define TEMPERATURA_MINIMA	10
#endif

#define POTENCIOMETRO_TIMEOUT	(200/BASE_TIEMPOS)	//Tiempo mínimo entre cambios de temperatura de consigna, para simular la lentitud de la medida del HPS original
#ifdef COMPILAR_T300
       uint16_t PotenciometroConsigna;
#else
__tiny uint8_t PotenciometroConsigna;
#endif
__tiny uint8_t PotenciometroTimeout;

#if 0
void PotenciometroX(void)
{
	static uint16_t adc_potenciometro;
	adc_potenciometro=LeeAD(ADC1_INDEX_POTENCIOMETRO);

	uint32_t i=0;
	if (adc_potenciometro>ADC_MIN)
		i=adc_potenciometro-ADC_MIN;
	i*=1024;
	i/=(ADC_MAX-ADC_MIN);
    i*=(TEMPERATURA_MAXIMA-TEMPERATURA_MINIMA);
	i/=1024;//adc de 10 bits --> 1024
	uint16_t t=i;
	t+=TEMPERATURA_MINIMA;
	if (t>TEMPERATURA_MAXIMA)t=TEMPERATURA_MAXIMA;
	PotenciometroConsigna=TEMPERATURA_MINIMA+i;
}
#else
Filtro_t FiltroPotenciometro={
	.medida				=0,
	.medida_filtrada	=0,
	.resto				=0,
	.k					=48,
};

void PotenciometroX(void)
{
//	uint32_t suma = 0;
//    for(uint8_t c = 0; c < MEDIDAS_POTENCIOMETRO; c++) {
//        suma += TemperaturaConsigna_ADC[c];
//    }
//    uint16_t promedio = suma / MEDIDAS_POTENCIOMETRO;
//    
//    FiltroPotenciometro.medida = promedio; 
    FiltroPotenciometro.medida = ValorInstantaneo[3];   
	uint16_t mf=FiltroPotenciometro.medida_filtrada;
	if (mf!=Filtro(&FiltroPotenciometro)){
		uint32_t i=0;
		if (FiltroPotenciometro.medida_filtrada>ADC_MIN)
			i=FiltroPotenciometro.medida_filtrada-ADC_MIN;
		i*=1024;
		i/=(ADC_MAX-ADC_MIN);
		i*=(TEMPERATURA_MAXIMA-TEMPERATURA_MINIMA);
		i/=1024;//adc de 10 bits --> 1024
		uint16_t t=i;
		t+=TEMPERATURA_MINIMA;
		if (t>TEMPERATURA_MAXIMA)t=TEMPERATURA_MAXIMA;
		if (PotenciometroTimeout==0){//Actualizar PotenciometroConsigna despacio para que se parezca al HPS anterior que medía bastante lento el potenciómetro
			PotenciometroTimeout=POTENCIOMETRO_TIMEOUT;
			PotenciometroConsigna=t;
		}
	}
	if (PotenciometroTimeout)PotenciometroTimeout--;
}
#endif