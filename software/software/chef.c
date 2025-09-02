#include "compiler.h"
#include "display.h"
#include "keyb.h"
#include "avisador.h"
//#include "conmutador.h"
#include "control.h"
#include "cocinado.h"
#include "beep.h"
#include "micro.h"
#include "mat.h"
#include "chef.h"
#include "io.h" 

#ifdef COMPILAR_CHEF

__tiny _Bool f_Puerta;
uint8_t ProgramaChef;
uint16_t PorcentajeTurn;
Chef_t EstadoChef;
uint8_t  IndiceChef;
uint16_t PesoChef;
uint16_t TemperaturaChef;
uint16_t TiempoChef;
extern _Bool f_PrimerCorte;
static uint8_t Cavidad;

const uint8_t PesoRoast[11] =
{
    150/5,
    175/5,
    200/5,
    225/5,
    250/5,
    275/5,
    300/5,
    325/5,
    350/5,
    375/5,
    400/5,
};
const TablaDatos_t H600_Roasts[11]=
{
    { .temperatura=140, .tiempo=  120},
    { .temperatura=140, .tiempo=  130},
    { .temperatura=140, .tiempo=  140},
    { .temperatura=140, .tiempo=  150},
    { .temperatura=155, .tiempo=  150},
    { .temperatura=155, .tiempo=  160},
    { .temperatura=155, .tiempo=  170},
    { .temperatura=155, .tiempo=  180},
    { .temperatura=155, .tiempo=  190},
    { .temperatura=155, .tiempo=  200},
    { .temperatura=155, .tiempo=  210}
};

const TablaDatos_t HK_Roasts[11]=
{
    { .temperatura=140, .tiempo=  110},
    { .temperatura=140, .tiempo=  120},
    { .temperatura=140, .tiempo=  130},
    { .temperatura=140, .tiempo=  140},
    { .temperatura=155, .tiempo=  145},
    { .temperatura=155, .tiempo=  150},
    { .temperatura=155, .tiempo=  155},
    { .temperatura=155, .tiempo=  160},
    { .temperatura=155, .tiempo=  165},
    { .temperatura=155, .tiempo=  170},
    { .temperatura=155, .tiempo=  180}
};
const uint8_t PesoSmallRoast[16] =
{
    50/5,
    60/5,
    70/5,
    80/5,
    90/5,
    100/5,
    110/5,
    120/5,
    130/5,
    140/5,
    150/5,
    160/5,
    170/5,
    180/5,
    190/5,
    200/5,
};
const TablaDatos_t H600_SmallRoasts[16]=
{
    { .temperatura=180, .tiempo=20},
    { .temperatura=180, .tiempo=25},
    { .temperatura=180, .tiempo=25},
    { .temperatura=180, .tiempo=30},
    { .temperatura=185, .tiempo=30},
    { .temperatura=190, .tiempo=40},
    { .temperatura=190, .tiempo=40},
    { .temperatura=190, .tiempo=40},
    { .temperatura=190, .tiempo=45},
    { .temperatura=190, .tiempo=45},
    { .temperatura=190, .tiempo=45},
    { .temperatura=195, .tiempo=50},
    { .temperatura=195, .tiempo=50},
    { .temperatura=195, .tiempo=50},
    { .temperatura=195, .tiempo=55},
    { .temperatura=195, .tiempo=55}
};
const TablaDatos_t HK_SmallRoasts[16]=
{
    { .temperatura=180, .tiempo=15},
    { .temperatura=180, .tiempo=20},
    { .temperatura=180, .tiempo=25},
    { .temperatura=180, .tiempo=25},
    { .temperatura=185, .tiempo=30},
    { .temperatura=190, .tiempo=35},
    { .temperatura=190, .tiempo=35},
    { .temperatura=190, .tiempo=35},
    { .temperatura=190, .tiempo=40},
    { .temperatura=190, .tiempo=40},
    { .temperatura=190, .tiempo=40},
    { .temperatura=195, .tiempo=45},
    { .temperatura=195, .tiempo=45},
    { .temperatura=195, .tiempo=45},
    { .temperatura=195, .tiempo=50},
    { .temperatura=195, .tiempo=50}
};

const uint8_t PesoPoultry[13] =
{
    100/5,
    125/5,
    150/5,
    175/5,
    200/5,
    225/5,
    250/5,
    275/5,
    300/5,
    325/5,
    350/5,
    375/5,
    400/5
};

const TablaDatos_t H600_Poultry[13]=
{
    { .temperatura=185, .tiempo= 60},
    { .temperatura=185, .tiempo= 70},
    { .temperatura=185, .tiempo= 75},
    { .temperatura=185, .tiempo= 85},
    { .temperatura=185, .tiempo= 95},
    { .temperatura=185, .tiempo=110},
    { .temperatura=180, .tiempo=110},
    { .temperatura=180, .tiempo=120},
    { .temperatura=180, .tiempo=120},
    { .temperatura=180, .tiempo=130},
    { .temperatura=180, .tiempo=130},
    { .temperatura=180, .tiempo=140},
    { .temperatura=180, .tiempo=145}
};

const TablaDatos_t HK_Poultry[13]=
{
    { .temperatura=185, .tiempo=  50},
    { .temperatura=185, .tiempo=  60},
    { .temperatura=185, .tiempo=  65},
    { .temperatura=185, .tiempo=  75},
    { .temperatura=185, .tiempo=  85},
    { .temperatura=185, .tiempo= 100},
    { .temperatura=180, .tiempo= 105},
    { .temperatura=180, .tiempo= 110},
    { .temperatura=180, .tiempo= 115},
    { .temperatura=180, .tiempo= 120},
    { .temperatura=180, .tiempo= 125},
    { .temperatura=180, .tiempo= 135},
    { .temperatura=180, .tiempo= 140}
};

const uint8_t PesoLamb[9] =
{
    100/5,
    125/5,
    150/5,
    175/5,
    200/5,
    225/5,
    250/5,
    275/5,
    300/5
};

const TablaDatos_t H600_Lamb[9]=
{
    { .temperatura=185, .tiempo=  50},
    { .temperatura=185, .tiempo=  65},
    { .temperatura=180, .tiempo=  90},
    { .temperatura=180, .tiempo= 110},
    { .temperatura=180, .tiempo= 120},
    { .temperatura=180, .tiempo= 125},
    { .temperatura=170, .tiempo= 135},
    { .temperatura=170, .tiempo= 140},
    { .temperatura=170, .tiempo= 140}
};

const TablaDatos_t HK_Lamb[9]=
{
    { .temperatura=185, .tiempo=  45},
    { .temperatura=185, .tiempo=  60},
    { .temperatura=180, .tiempo=  80},
    { .temperatura=180, .tiempo= 100},
    { .temperatura=180, .tiempo= 110},
    { .temperatura=180, .tiempo= 115},
    { .temperatura=170, .tiempo= 125},
    { .temperatura=170, .tiempo= 130},
    { .temperatura=170, .tiempo= 135}
};

const uint8_t PesoFish[8] =
{
    25/5,
    50/5,
    75/5,
    100/5,
    125/5,
    150/5,
    175/5,
    200/5,
};
const TablaDatos_t H600_Fish[8]=
{
    { .temperatura=180, .tiempo= 15},
    { .temperatura=185, .tiempo= 20},
    { .temperatura=185, .tiempo= 25},
    { .temperatura=185, .tiempo= 30},
    { .temperatura=190, .tiempo= 30},
    { .temperatura=190, .tiempo= 35},
    { .temperatura=190, .tiempo= 40},
    { .temperatura=190, .tiempo= 45},
};

const TablaDatos_t HK_Fish[8]=
{
    { .temperatura=180, .tiempo= 15},
    { .temperatura=185, .tiempo= 20},
    { .temperatura=185, .tiempo= 25},
    { .temperatura=190, .tiempo= 25},
    { .temperatura=190, .tiempo= 30},
    { .temperatura=190, .tiempo= 35},
    { .temperatura=190, .tiempo= 40},
    { .temperatura=190, .tiempo= 45},
};

const uint8_t PesoVegetables[11] =
{
    50/5,
    75/5,
    100/5,
    125/5,
    150/5,
    175/5,
    200/5,
    225/5,
    250/5,
    275/5,
    300/5
};
const TablaDatos_t H600_Vegetables[11]=
{
    { .temperatura=185, .tiempo= 20},
    { .temperatura=185, .tiempo= 25},
    { .temperatura=185, .tiempo= 25},
    { .temperatura=185, .tiempo= 30},
    { .temperatura=185, .tiempo= 35},
    { .temperatura=185, .tiempo= 35},
    { .temperatura=185, .tiempo= 40},
    { .temperatura=185, .tiempo= 45},
    { .temperatura=185, .tiempo= 45},
    { .temperatura=185, .tiempo= 50},
    { .temperatura=185, .tiempo= 55}
};

const TablaDatos_t HK_Vegetables[11]=
{
    { .temperatura=185, .tiempo= 15},
    { .temperatura=185, .tiempo= 20},
    { .temperatura=185, .tiempo= 25},
    { .temperatura=185, .tiempo= 30},
    { .temperatura=185, .tiempo= 33},
    { .temperatura=185, .tiempo= 35},
    { .temperatura=185, .tiempo= 35},
    { .temperatura=185, .tiempo= 40},
    { .temperatura=185, .tiempo= 40},
    { .temperatura=185, .tiempo= 50},
    { .temperatura=185, .tiempo= 50}
};

const uint8_t PesoLasagna[3] =
{
 50/5,
 75/5,
100/5
};
const TablaDatos_t H600_Lasagna[3]=
{
    { .temperatura=185, .tiempo= 40},
    { .temperatura=185, .tiempo= 50},
    { .temperatura=185, .tiempo= 55}
};
const TablaDatos_t HK_Lasagna[3]=
{
    { .temperatura=185, .tiempo= 35},
    { .temperatura=185, .tiempo= 45},
    { .temperatura=185, .tiempo= 50}
};
const TablaDatos_t H600_Pizza[1]=
{
    { .temperatura=200, .tiempo= 20}
};
#define HK_Pizza H600_Pizza

const uint8_t PesoPan[3] =
{
 50/5,
 75/5,
100/5,
};
const TablaDatos_t H600_Pan[3]=
{
    { .temperatura=190, .tiempo= 35},
    { .temperatura=190, .tiempo= 40},
    { .temperatura=190, .tiempo= 45}
};
#define HK_Pan H600_Pan

const TablaDatos_t H600_Cake[1]=
{
    { .temperatura=180, .tiempo= 45}
};
const TablaDatos_t HK_Cake[1]=
{
    { .temperatura=180, .tiempo= 45}
};

const TablaRecetas_t TablaRecetas[10] =
{
  [0]={ .Peso=PesoRoast     , .PresetIndex=2, .MaxIndex= 10, .TurnPercent= 0, .Preheat=0, .TablaH600=H600_Roasts     , .TablaHK=HK_Roasts      },
  [1]={ .Peso=PesoSmallRoast, .PresetIndex=3, .MaxIndex= 15, .TurnPercent= 0, .Preheat=1, .TablaH600=H600_SmallRoasts, .TablaHK=HK_SmallRoasts },
  [2]={ .Peso=PesoPoultry   , .PresetIndex=4, .MaxIndex= 12, .TurnPercent=55, .Preheat=1, .TablaH600=H600_Poultry    , .TablaHK=HK_Poultry     },
  [3]={ .Peso=PesoLamb      , .PresetIndex=2, .MaxIndex=  8, .TurnPercent=50, .Preheat=1, .TablaH600=H600_Lamb       , .TablaHK=HK_Lamb        },
  [4]={ .Peso=PesoFish      , .PresetIndex=1, .MaxIndex=  7, .TurnPercent= 0, .Preheat=1, .TablaH600=H600_Fish       , .TablaHK=HK_Fish        },
  [5]={ .Peso=PesoVegetables, .PresetIndex=2, .MaxIndex= 10, .TurnPercent= 0, .Preheat=0, .TablaH600=H600_Vegetables , .TablaHK=HK_Vegetables  },
  [6]={ .Peso=PesoLasagna   , .PresetIndex=1, .MaxIndex=  2, .TurnPercent= 0, .Preheat=0, .TablaH600=H600_Lasagna    , .TablaHK=HK_Lasagna     },
  [7]={ .Peso=NULL          , .PresetIndex=0, .MaxIndex=  0, .TurnPercent= 0, .Preheat=1, .TablaH600=H600_Pizza      , .TablaHK=HK_Pizza       },
  [8]={ .Peso=PesoPan       , .PresetIndex=1, .MaxIndex=  2, .TurnPercent= 0, .Preheat=1, .TablaH600=H600_Pan        , .TablaHK=HK_Pan         },
  [9]={ .Peso=NULL          , .PresetIndex=0, .MaxIndex=  0, .TurnPercent= 0, .Preheat=1, .TablaH600=H600_Cake       , .TablaHK=HK_Cake        }
};

void CalculaTiempoChef(void);

void DisplayTemperatura(void)
{
    char2BCD(TemperaturaChef);

    if (centenas != 0) {
        DisplayDigito7Segmentos(DISPLAY_MILES, centenas);
    } else {
        DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO); // Espacio en blanco si centenas es 0
    }
    DisplayDigito7Segmentos(DISPLAY_CENTENAS, decenas);
    DisplayDigito7Segmentos(DISPLAY_DECENAS, unidades);
    DisplayDigito7Segmentos(DISPLAY_UNIDADES, CARACTER_GRADO);
}

void DisplayPeso(void)
{
    int2BCD(PesoChef);
    SetLED(DISPLAY_HORAS_DP2);

    if (miles != 0)
    {
        DisplayDigito7Segmentos(DISPLAY_MILES, miles);
    }
    else
    {
        DisplayDigito7Segmentos(DISPLAY_MILES, CARACTER_ESPACIO);
    }
    DisplayDigito7Segmentos(DISPLAY_CENTENAS, centenas);
    DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
    DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
}

void DisplayChef()
{
    if(f_DisplayIntermitente500ms)
    {
        DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_C);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_H);
        DisplayDigito7Segmentos(DISPLAY_DECENAS	,CARACTER_E);
        DisplayDigito7Segmentos(DISPLAY_UNIDADES, CARACTER_F);
    }
}

void IniChef(uint8_t cavidad)
{
    EstadoChef = CHEF_INI;
    Cavidad = cavidad;
}

void ResetControlChef(void)
{
    ProgramaChef = 0;
    PesoChef=0;
    IndiceChef=0;
    TemperaturaChef=0;
    EstadoChef = CHEF_OFF;
    TiempoChef = 0;
#if defined(COMPILAR_TEST_COMPROBADOR)  //TODO: ¿Se debe hacer?
	//f_EncenderArcos = 0; //Comentado con propósito de compilación (se usa realmente?)
#endif
#ifdef COMPILAR_PIROLISIS    
    f_Puerta = f_PuertaCerrada;
#endif    
    FinBeepAviso();
}

void ValidacionesChef(uint8_t* teclado)
{
    if (((*teclado == TECLA_OK) || (*teclado != TECLA_LIBRE) && ((EstadoChef == CHEF_INI) || (EstadoChef == CHEF_FIN))) || (((EstadoChef == CHEF_PRECALENTANDO) || (EstadoChef == CHEF_VOLTEAR))  &&  f_TimerReloj))
    {
        *teclado = TECLA_LIBRE;
        switch (EstadoChef)
        {
            default: EstadoChef++;
                break;
            case CHEF_RECETA:
                IndiceChef=TablaRecetas[ProgramaChef].PresetIndex;
                // SOLO SELECCIONAR PESO SI LA RECETA TIENE PESO!
                if(TablaRecetas[ProgramaChef].Peso!=0){
                    PesoChef=TablaRecetas[ProgramaChef].Peso[IndiceChef]*5;
                    EstadoChef= CHEF_PESO;
                }
                else{
                    PesoChef=0;
                    EstadoChef= CHEF_TEMPERATURA;
                }
                // Temperatura por defecto aplica para todos
                if(Cavidad)
                    TemperaturaChef = TablaRecetas[ProgramaChef].TablaHK[IndiceChef].temperatura;
                else
                    TemperaturaChef = TablaRecetas[ProgramaChef].TablaH600[IndiceChef].temperatura;
                break;
            case CHEF_TEMPERATURA:
                // SOLO HACER PRECALENTAMIENTO SI LA RECETA TIENE PRECALENTAMIENTO!
                if(TablaRecetas[ProgramaChef].Preheat!=0){
                    f_PrimerCorte=0;
                    EstadoChef= CHEF_PRECALENTANDO;
                }
                else{
                    CalculaTiempoChef();
                    EstadoChef= CHEF_COCINANDO;
                }
                break;
            case CHEF_PRECALENTANDO:
                // Once the target temperature is reached the cooking time will start by pressing “OK” or after detecting the door opening/closing
                if(f_PrimerCorte)
                {
                    CalculaTiempoChef();
                    EstadoChef = CHEF_COCINANDO;
                    RepeticionesBeepPrecalentamiento=0;  //TODO DESCOMENTAR 
                }
                break;
            case CHEF_VOLTEAR:
                FinBeepAviso();
                EstadoChef = CHEF_COCINANDO;
                break;
            case CHEF_COCINANDO:
                break;
            case CHEF_FIN:
                EstadoChef = CHEF_STANDBY;
                break; 
            case CHEF_STANDBY:
                break;
        }
        IniBeepCorto();
    }

#ifdef COMPILAR_PIROLISIS
    if (f_PuertaCerrada && (!f_Puerta))
    {
        if (EstadoChef == CHEF_VOLTEAR){ 
            FinBeepAviso(); 
            EstadoChef = CHEF_COCINANDO;
        }
        if (f_PrimerCorte && (EstadoChef == CHEF_PRECALENTANDO)){
            CalculaTiempoChef();
            EstadoChef = CHEF_COCINANDO;
        }
    }
    f_Puerta = f_PuertaCerrada;
#else
    if((EstadoChef == CHEF_PRECALENTANDO) && !f_TermicoON && !f_PrimerCorte)
    {
        f_PrimerCorte=1;
        TimerReloj = (120000/BASE_TIEMPOS);  
        RepeticionesBeepPrecalentamiento=5; //TODO DESCOMENTAR        
    }
#endif

}

void SeleccionarProgramaChef(uint8_t tecla)
{
    // Cuando rX está parpadeando cuando le das + o - se ve raro que no puedas ver el valor
    // inmediatamente. He añadido este timer para que se vea por unos ms mientras estás pulsando teclas.
    static uint8_t TimerMantenerVisualizacion=500/20;
    if (TimerMantenerVisualizacion) TimerMantenerVisualizacion--;
    if (f_DisplayIntermitente1s || TimerMantenerVisualizacion)
    {
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_r);
        // CARACTER_0 == 0, ... CARACTER_9 == 9, así que se puede usar ProgramaChef directamente
        DisplayDigito7Segmentos(DISPLAY_DECENAS,ProgramaChef);
        if(Cavidad==0) SetLED(DISPLAY_HORAS_DP2); // Diferenciar visualmente entre H600 y HK
    }
    if ((tecla == TECLA_MAS))
    {
        if (ProgramaChef < 9) ProgramaChef++;
        else ProgramaChef = 0;
        IniBeepCorto();
        TimerMantenerVisualizacion=500/20;
    }
    if ((tecla== TECLA_MENOS))
    {
        if (ProgramaChef > 0) ProgramaChef--;
        else ProgramaChef = 9;
        IniBeepCorto();
        TimerMantenerVisualizacion=500/20;
    }
}

void SeleccionarPesoChef(uint8_t tecla)
{
    DisplayPeso();
    
    if (tecla == TECLA_MAS)
    {
        if (IndiceChef < TablaRecetas[ProgramaChef].MaxIndex){
            IndiceChef++;
        }
        IniBeepCorto();
    }
    
    if (tecla == TECLA_MENOS)
    {
        if (IndiceChef>0){
            IndiceChef--;
        }
        IniBeepCorto();
    }
    PesoChef = TablaRecetas[ProgramaChef].Peso[IndiceChef]*5;
    if(Cavidad)
        TemperaturaChef = TablaRecetas[ProgramaChef].TablaHK[IndiceChef].temperatura;
    else
        TemperaturaChef = TablaRecetas[ProgramaChef].TablaH600[IndiceChef].temperatura;
}

void SeleccionarTemperaturaChef(uint8_t tecla)
{
#ifdef COMPILAR_HS
    if (f_DisplayIntermitente1s) {
        DisplayDigito7Segmentos(DISPLAY_MILES, CARACTER_S);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS, CARACTER_E);
        DisplayDigito7Segmentos(DISPLAY_DECENAS, CARACTER_t);
    }
    else
    {
        DisplayTemperatura();
    }
#else  
    if (f_DisplayIntermitente500ms) {
        DisplayTemperatura();
    }
#endif
    uint8_t min;
    uint8_t max;
    if (Cavidad)
    {
        min= TablaRecetas[ProgramaChef].TablaHK[0].temperatura;
        max= TablaRecetas[ProgramaChef].TablaHK[TablaRecetas[ProgramaChef].MaxIndex].temperatura;
    }
    else
    {
        min= TablaRecetas[ProgramaChef].TablaH600[0].temperatura;
        max= TablaRecetas[ProgramaChef].TablaH600[TablaRecetas[ProgramaChef].MaxIndex].temperatura;
    }

    if(min>max)
    {
        uint8_t t = max;
        max = min;
        min = t;
    }

    if (tecla == TECLA_MAS) {
        if ((TemperaturaChef+5) <= max) {
            TemperaturaChef += 5;
        }
        IniBeepCorto();
    }
    
    if (tecla == TECLA_MENOS) {
        if ((TemperaturaChef-5) >= min) {
            TemperaturaChef -= 5;
        }
        IniBeepCorto();
    }
}

extern void ResetProgramacionX();
extern void CalculaDuracionCocinado();

void CalculaTiempoChef(void)
{
    if(Cavidad)
        TiempoChef = TablaRecetas[ProgramaChef].TablaHK[IndiceChef].tiempo;
    else
        TiempoChef = TablaRecetas[ProgramaChef].TablaH600[IndiceChef].tiempo;

    ResetProgramacionX();
    MinutosTotalCocinado = (uint16_t)TiempoChef;
    f_ProgramacionDuracion = 1;
    CalculaDuracionCocinado();
    if (TablaRecetas[ProgramaChef].TurnPercent)
    {
        PorcentajeTurn = (uint16_t)(MinutosTotalCocinado * 6 *(100- TablaRecetas[ProgramaChef].TurnPercent) /10);
    }
    else PorcentajeTurn = 0;
}


void PrecalentamientoChef(void)
{  
    DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_P);
    DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_r);
    DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_E);
    
    if (f_PrimerCorte)
    {
        if (TimerReloj % (30000/BASE_TIEMPOS) == 0){ //VR
            RepeticionesBeepPrecalentamiento=5; //TODO DESCOMENTAR 
        }
    }
}

void FinCocinadoChef(void)
{
    if (f_DisplayIntermitente500ms)
    {
        SetLED(LED_DURACION);
    }
    DisplayH_MM(MinutosTotalCocinado,SegundosTotalCocinado);
}

void StandbyChef(void)
{
    //ClrLED(LED_DURACION);
    if (f_DisplayIntermitente1s) {
      DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_C);
      DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_H);
      DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_E);
      DisplayDigito7Segmentos(DISPLAY_UNIDADES, CARACTER_F);
    } else {
      DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_E);
      DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_n);
      DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_d);
    }
}

void NotificacionVolteo(void)
{
    DisplayDigito7Segmentos(DISPLAY_MILES,   CARACTER_t);
    DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_u);
    DisplayDigito7Segmentos(DISPLAY_DECENAS, CARACTER_r);
    DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_n);
#ifdef COMPILAR_OLD_CHEF
    SetLED(LED_CALENTAMIENTO);
#else
    SetLED(LED_CHEF);
#endif    
    ClrLED(DISPLAY_HORAS_DP1);
    ClrLED(DISPLAY_HORAS_DP2);
}


#endif