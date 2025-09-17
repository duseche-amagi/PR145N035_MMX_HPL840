#include "compiler.h"
#include "filtro.h"

int16_t Filtro_(int32_t new, int32_t old, uint8_t *resto, uint8_t k)
{//Calcula la media ponderada con k/256 la ponderación de la medida nueva y (256-k)/256 la anterior
    old <<= 8;
    old += *resto;
    old *= (256-k);
    new <<= 8;
    new *= k;
    new += old;
    *resto = (new >> 8) & 0xFF;
    return new >> 16;
}

int16_t Filtro(Filtro_t* filtro)
{//Calcula la media ponderada con k/256 la ponderación de la medida nueva y (256-k)/256 la anterior
	return filtro->medida_filtrada=Filtro_(filtro->medida,filtro->medida_filtrada,&filtro->resto,filtro->k);
}
