#ifndef CHOPER_H
#define CHOPPER_H
#include "compiler.h"
#include "string.h"

// Especificación de la función Chopper:
// El modo Chopper es una nueva función que permite apagar y encender las cargas 
// según los tiempos seleccionados al iniciar la programaciónn del horno
//

typedef enum{
	CHOP_INI				  =0,
	CHOP_PeriodoCalentamiento =1,
	CHOP_PeriodoOFF			  =2,
	CHOP_PeriodoON			  =3,
}EstadoCHOPPER_t;

typedef struct{
	EstadoCHOPPER_t estado;
    uint16_t timerN; // tiempo de precalentamiento
    uint16_t timerX; // tiempo de encendido
    uint16_t timerY; // tiempo de apagado
	uint16_t timer;  // timer para medir el tiempo transcurrido
    
}CHOPPER_t;
extern CHOPPER_t CHOPPER;

extern __tiny _Bool f_Chopp_OFF;

void CHOPPERX();
void ResetCHOPPER(void);

#endif //CHOPER_H