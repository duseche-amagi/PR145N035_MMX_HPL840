#ifndef FILTRO_H
#define FILTRO_H
typedef struct{
	int16_t medida_filtrada;
	int16_t medida;
	uint8_t resto;//resto acumulado de las divisiones del filtro, para tener más precisión
	uint8_t k;
}Filtro_t;

extern int16_t Filtro_(int32_t new, int32_t old, uint8_t *resto, uint8_t k);
extern int16_t Filtro(Filtro_t* filtro);
#endif//FILTRO_H
