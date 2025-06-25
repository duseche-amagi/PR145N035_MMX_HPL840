#include "chopper.h"

__tiny _Bool f_Chopp_OFF;
CHOPPER_t CHOPPER;

void ResetCHOPPER(void)
{
	memset(&CHOPPER,0,sizeof(CHOPPER));
    f_Chopp_OFF = 0;
}

void CHOPPERX()
{//Dice si hay que cortar el calentamiento, 0  en otro caso
    switch(CHOPPER.estado){
        default:
        case CHOP_INI:				//paso de cualquier función a CHOPPER
            ResetCHOPPER();
            CHOPPER.estado++;
        case CHOP_PeriodoCalentamiento:	//calentando hasta primer ciclo CHOPPER
            // Encendido durante un tiempo N
            f_Chopp_OFF = 0;
            if (CHOPPER.timer>=CHOPPER.timerN){
                CHOPPER.timer=0;
                CHOPPER.estado++;
            }
            break;
        case CHOP_PeriodoOFF:	//Apagado durante un tiempo Y
            if (++CHOPPER.timer<CHOPPER.timerY)
                f_Chopp_OFF = 1; // aca apagar el flag
            CHOPPER.timer=0;
            CHOPPER.estado = CHOP_PeriodoON;
            break;
        case CHOP_PeriodoON: 	//calentando hasta siguiente ciclo CHOPPER
            f_Chopp_OFF = 0;
            if (CHOPPER.timer>=CHOPPER.timerX){
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoOFF;
            }
            break;
    }
    CHOPPER.timer++;
}