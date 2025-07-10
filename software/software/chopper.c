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
    if((EstadoEntradas==HORNO_OFF_H600) ||  (EstadoEntradas==HORNO_OFF_HK)) return;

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
            }
            break;
        case CHOP_PeriodoOFF:	//Apagado durante un tiempo Y
            f_Chopp_OFF = 1; // aca apagar el flag durante todo el periodo!
            if (CHOPPER.timer >= CHOPPER.timerY){
                
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoON;
            }
            break;
        case CHOP_PeriodoON: 	//calentando hasta siguiente ciclo CHOPPER
            f_Chopp_OFF = 0;
            if (CHOPPER.timer >= CHOPPER.timerX){
                CHOPPER.timer=0;
                CHOPPER.estado = CHOP_PeriodoOFF;
            }
            break;
    }
    CHOPPER.timer++;
}

void CHOPPERX_Init(uint16_t timerN, uint16_t timerX, uint16_t timerY)
{
    CHOPPER.timerN = timerN;
    CHOPPER.timerX = timerX;
    CHOPPER.timerY = timerY;
    CHOPPER.estado = CHOP_PeriodoCalentamiento; // Iniciar en el estado de calentamiento
}

//  Para la carga de datos en ControlX():
/*
#define EstadoReloj_CAMBIO_CHOPPER_N		50
#define EstadoReloj_CAMBIO_CHOPPER_X        51
#define EstadoReloj_CAMBIO_CHOPPER_Y        52

// Rutinas de configuracion de timers para la conmutación rápida
    case EstadoReloj_CAMBIO_CHOPPER_N:
        if (Teclado == TECLA_MAS)
        {
            if (CHOPPER.timerN < 99){
                CHOPPERX_Init(CHOPPER.timerN + 1, CHOPPER.timerX, CHOPPER.timerY);
            }
            else{
                CHOPPERX_Init(0, CHOPPER.timerX, CHOPPER.timerY);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (Teclado == TECLA_MENOS)
        {
            if (CHOPPER.timerN > 0){
                CHOPPERX_Init(CHOPPER.timerN - 1, CHOPPER.timerX, CHOPPER.timerY);
            }
            else{
                CHOPPERX_Init(99, CHOPPER.timerX, CHOPPER.timerY);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (f_TimerReloj)
        {
            NuevoEstadoReloj = EstadoReloj_CAMBIO_CHOPPER_X;
            TimerReloj = 0;
        }
        if(Teclado == TECLA_OK){
            NuevoEstadoReloj = EstadoReloj_CAMBIO_CHOPPER_X;
            TimerReloj=4000/BASE_TIEMPOS;
        }

        f_Punto=1;
        f_PuntoIntermitente=1;

        DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_P);
        DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
        int2BCD(CHOPPER.timerN);
        if(TimeoutIntermitencia==0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,CaracterIntermitente500ms(decenas));
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,CaracterIntermitente500ms(unidades));
        }
        else if(TimeoutIntermitencia>0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
        }
        
        if ((EstadoReloj!=NuevoEstadoReloj) && (NuevoEstadoReloj!=EstadoReloj_CAMBIO_HORA) && (NuevoEstadoReloj!=EstadoReloj_TEST_OCULTO)){
            IniBeepOK();
        }
        break;
    case EstadoReloj_CAMBIO_CHOPPER_X:
        if (Teclado == TECLA_MAS)
        {
            if (CHOPPER.timerX < 99){
                CHOPPERX_Init(CHOPPER.timerN, CHOPPER.timerX + 5, CHOPPER.timerY);
            }
            else{
                CHOPPERX_Init(CHOPPER.timerN, 0, CHOPPER.timerY);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (Teclado == TECLA_MENOS)
        {
            if (CHOPPER.timerX > 0){
                CHOPPERX_Init(CHOPPER.timerN, CHOPPER.timerX - 5, CHOPPER.timerY);
            }
            else{
                CHOPPERX_Init(CHOPPER.timerX, 95, CHOPPER.timerY);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (f_TimerReloj)
        {
            NuevoEstadoReloj = EstadoReloj_CAMBIO_CHOPPER_Y;
            TimerReloj = 0;
        }
        if(Teclado == TECLA_OK){
            NuevoEstadoReloj = EstadoReloj_CAMBIO_CHOPPER_Y;
            TimerReloj=4000/BASE_TIEMPOS;
        }

        f_Punto=1;
        f_PuntoIntermitente=1;

        DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_H);
        DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
        int2BCD(CHOPPER.timerX);
        if(TimeoutIntermitencia==0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,CaracterIntermitente500ms(decenas));
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,CaracterIntermitente500ms(unidades));
        }
        else if(TimeoutIntermitencia>0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
        }
        
        if ((EstadoReloj!=NuevoEstadoReloj) && (NuevoEstadoReloj!=EstadoReloj_CAMBIO_HORA) && (NuevoEstadoReloj!=EstadoReloj_TEST_OCULTO)){
            IniBeepOK();
        }
        break;
    case EstadoReloj_CAMBIO_CHOPPER_Y:
        if (Teclado == TECLA_MAS)
        {
            if (CHOPPER.timerY < 99){
                CHOPPERX_Init(CHOPPER.timerN, CHOPPER.timerX, CHOPPER.timerY + 5);
            }
            else{
                CHOPPERX_Init(CHOPPER.timerN, CHOPPER.timerX, 0);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (Teclado == TECLA_MENOS)
        {
            if (CHOPPER.timerY > 0){
                CHOPPERX_Init(CHOPPER.timerN, CHOPPER.timerX, CHOPPER.timerY  - 5);
            }
            else{
                CHOPPERX_Init(CHOPPER.timerX, CHOPPER.timerX, 95);
            }
            TimerReloj = 4000 / BASE_TIEMPOS;
            TimeoutIntermitencia = (500 / BASE_TIEMPOS);
        }
        else if (f_TimerReloj)
        {
            NuevoEstadoReloj = EstadoReloj_NORMAL;
            TimerReloj = 0;
        }
        if(Teclado == TECLA_OK){
            NuevoEstadoReloj = EstadoReloj_NORMAL;
            TimerReloj=4000/BASE_TIEMPOS;
        }

        f_Punto=1;
        f_PuntoIntermitente=1;

        DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_L);
        DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
        int2BCD(CHOPPER.timerY);
        if(TimeoutIntermitencia==0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,CaracterIntermitente500ms(decenas));
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,CaracterIntermitente500ms(unidades));
        }
        else if(TimeoutIntermitencia>0){
            DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
            DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
        }
        
        if ((EstadoReloj!=NuevoEstadoReloj) && (NuevoEstadoReloj!=EstadoReloj_CAMBIO_HORA) && (NuevoEstadoReloj!=EstadoReloj_TEST_OCULTO)){
            IniBeepOK();
        }
        break;
*/