#ifndef CHOPER_H
#define CHOPPER_H
#include "compiler.h"
#include "string.h"

// Especificaci�n de la funci�n Chopper:
// El modo Chopper es una nueva funci�n que permite apagar y encender las cargas 
// seg�n los tiempos seleccionados al iniciar la programaci�nn del horno
//

#define EstadoReloj_CAMBIO_CHOPPER_N		50
#define EstadoReloj_CAMBIO_CHOPPER_X        51
#define EstadoReloj_CAMBIO_CHOPPER_Y        52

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
    uint8_t Chopp_OFF;
}CHOPPER_t;
extern CHOPPER_t CHOPPER;

#define  f_Chopp_OFF CHOPPER.Chopp_OFF
void CHOPPERInit(void);
void CHOPPERX();
void ResetCHOPPER(void);
void CHOPPERX_Init(uint16_t timerN, uint16_t timerX, uint16_t timerY);

#endif //CHOPER_H