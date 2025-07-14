#include "chopper.h"
#include "control.h"

//_Bool f_Chopp_OFF;
CHOPPER_t CHOPPER;

void CHOPPERInit(void)
{
    memset(&CHOPPER,0,sizeof(CHOPPER));

    CHOPPER.timerY = 60; // Piden por defecto 60 en el correo
    CHOPPER.timerX = 40; // Piden por defecto 40 en el correo
}

void ResetCHOPPER(void)
{
    CHOPPER.estado=CHOP_INI;
	CHOPPER.timer = 0;
    f_Chopp_OFF = 0;

}

void CHOPPERX()
{//Dice si hay que cortar el calentamiento, 0  en otro caso
#ifdef COMPILAR_HPS
    if(ConmutadorEstado == HORNO_OFF_H600 || ConmutadorEstado ==HORNO_OFF_HK) return;
#endif
#ifdef COMPILAR_HS
if (f_ConmutadorON==0) return;
#endif
    if((NuevoEstadoEntradas==HORNO_OFF_H600) ||  (NuevoEstadoEntradas==HORNO_OFF_HK)) return;
    CHOPPER.timer++;
    switch(CHOPPER.estado){
        default:
        case CHOP_INI:				//paso de cualquier funci�n a CHOPPER
            ResetCHOPPER();
            CHOPPER.estado++;
        case CHOP_PeriodoCalentamiento:	//calentando hasta primer ciclo CHOPPER
            // Encendido durante un tiempo N en minutos
            f_Chopp_OFF = 0;
            if (CHOPPER.timer >= CHOPPER.timerN * 60){
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoOFF;
                f_Chopp_OFF = 1; // aca apagar el flag durante todo el periodo!
            }
            break;
        case CHOP_PeriodoOFF:	//Apagado durante un tiempo Y
            f_Chopp_OFF = 1; // aca apagar el flag durante todo el periodo!
            if (CHOPPER.timer >= CHOPPER.timerY){
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoON;
                f_Chopp_OFF = 0;
            }
            break;
        case CHOP_PeriodoON: 	//calentando hasta siguiente ciclo CHOPPER
            f_Chopp_OFF = 0;
            if (CHOPPER.timer >= CHOPPER.timerX){
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoOFF;
                f_Chopp_OFF = 1; // aca apagar el flag durante todo el periodo!
            }
            break;
    }
}

void CHOPPERX_Init(int16_t timerN, int16_t timerX, int16_t timerY)
{
    CHOPPER.timerN = timerN;
    CHOPPER.timerX = timerX;
    CHOPPER.timerY = timerY;
    CHOPPER.estado = CHOP_PeriodoCalentamiento; // Iniciar en el estado de calentamiento
}
