///////////////////////control.c////////////////////////////
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "mat.h"
#include "display.h"
#include "control.h"
#include "keyb.h"
#include "avisador.h"
#include "cocinado.h"
#include "hora.h"
#include "beep.h"
#include "SCI.h"
#include "touch.h"
#include "test.h"
#ifdef COMPILAR_PIROLISIS
	#include "temperat.h"
    #include "BloqueoPuerta.h"
#else
  #include "io.h"
#endif
#ifdef COMPILAR_OLD_CHEF
#include "micro.h"
#endif
#ifdef COMPILAR_CHEF
#include "chef.h"
#endif

#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
    #include "conmutador.h"
#endif

#define EstadoReloj_RESET					0
#define EstadoReloj_CAMBIO_HORA				1
#define EstadoReloj_CAMBIO_MINUTOS			2
#define EstadoReloj_AVISADOR				3
#define EstadoReloj_PROGRAMACION_DURACION	4
#define EstadoReloj_PROGRAMACION_FIN		5
#define	EstadoReloj_NORMAL					6
#define	EstadoReloj_PIROLISIS				7
#define	EstadoReloj_HYDROCLEAN				8
#define EstadoReloj_SELECCION_FUNCION		9
#define EstadoReloj_TEST_OCULTO				10
#define EstadoReloj_ESPERA_DESBLOQUEO		11
#define EstadoReloj_DESBLOQUEAR_PUERTA      15
#define EstadoReloj_FALLO                   16

#ifdef COMPILAR_SABBAT
    #define	EstadoReloj_SABBAT              12
#endif

#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
    #define     EstadoReloj_CHEF            13
#endif

#ifdef COMPILAR_PIZZAMASTER
    #define     EstadoReloj_PIZZAMASTER     14
#endif

/*
#ifdef COMPILAR_GAS_ETRON
#define EstadoReloj_PRE_GAS                     17
#define EstadoReloj_ON_GAS                      18
#endif
*/

#define EstadoPirolisis_ESPERA_PROGRAMA		0
#define EstadoPirolisis_PIROLISIS_ON		1
#define EstadoPirolisis_ESPERA_DESBLOQUEO	2
#define EstadoPirolisis_ESPERA_RESET_PIRO	3

#define EstadoTestOculto_TECLADO 				0
#define EstadoTestOculto_ACTIVACION 			1 //numero de horas con señal en J9
#define EstadoTestOculto_CALOR					2 //numero de horas que el horno ha estado dando calor
#define EstadoTestOculto_PIROLISIS				3 //numero de pirólisis completas realizadas
#define	EstadoTestOculto_HYDROCLEAN				4 //numero de hydroclean completas realizadas
#define EstadoTestOculto_ON						5 //horas conectado a la red eléctrica
#define EstadoTestOculto_RED					6 //frecuencia de red leida
#define EstadoTestOculto_REFRIG					7 //horas que el rele de refrigeracion ha estado conectado
#define EstadoTestOculto_RESET					8 //resetear los valores anteriones

#define FUNCION_AVISADOR		0
#define FUNCION_DURACION		1
#define FUNCION_HORA_FIN		2
#define FUNCION_CAMBIO_HORA		3
#define FUNCION_BLOQUEO			4

#define TIMEOUT_INTERMITENCIA				(500/BASE_TIEMPOS)
#define TIMEOUT_FUNCION						(5000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_SHO 			(2000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_DEMO 			(2000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_VERSION 		(1000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_RETARDO		(2000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_TEMPERATURA 	(3000/BASE_TIEMPOS)
#define TIMEOUT_VISUALIZACION_ECO		 	(2000/BASE_TIEMPOS)

#define RETARDO_DESCONEXION_CALENTAMIENTO   (20000/BASE_TIEMPOS)

#define TIEMPO_RETARDO_REFRIGERACION	(5*60) //5min * 60s
#define TIEMPO_MINIMO_HORNO_OFF			3600//1hora = 3600s
#define TIEMPO_DESBLOQUEAR_PUERTA		3600//1hora = 3600s

#define CURVA_TEMPERATURA_ESTATICO_H600 0
#define CURVA_TEMPERATURA_ESTATICO_HK	1
#define CURVA_TEMPERATURA_TURBO_H600 	2
#define CURVA_TEMPERATURA_TURBO_HK		3

//En este horno de momento solo se va a usar el ECO1, en las dos cavidades.// FALSO EL NIVEL DEPENDE DE LA CAVIDAD
// SOLO HAY 2 NIVELES DE ECO, 1 o 2.
//EN HK=ECO2=ECO'  H600=ECO1=ECO,
#define NIVEL_ECO1 	0 //H600 ECO,
#define NIVEL_ECO2  1 //HK   ECO'

#define TIEMPO_EXTRA_CALENTAMIENTO_TURBO (120000/BASE_TIEMPOS)

#define SCREEN_TIMEUOT (2000/BASE_TIEMPOS)
uint16_t TimerEsperaPantalla = SCREEN_TIMEUOT;

byte8bits f_Visualizaciones;
#ifdef COMPILAR_PIROLISIS
byte8bits ControlCalentamiento;
#endif
byte8bits ControlPausaTouch;
uint8_t EstadoReloj;
uint8_t NuevoEstadoReloj;
uint8_t TimeoutIntermitencia;
uint8_t TimerVisualizacion; //Timer para la visualización de "Sho" al seleccionar el modo demo.
uint8_t TimerMuestraDemo;
uint16_t TimerFunciones;
uint16_t TimerReloj;
uint16_t TimerContadorTiempoON;
uint16_t TimerRetardoRefrigeracion;//cuenta en segundos
uint16_t TimerRefrigeracion;
uint16_t TimerTestRefrigeracion;
uint16_t TimerHornoOFF;
uint8_t FuncionReloj;
uint8_t EstadoEntradas;
#ifdef COMPILAR_PIROLISIS
    uint16_t TimerForzarDesbloqueoPuerta;
	uint16_t TemperaturaConsignaHorno;
	uint16_t TemperaturaConsignaHornoAnterior;
uint8_t SupresionPicoInicial;
#endif

uint8_t TimerEncendidoLedCalentamiento;
#ifdef COMPILAR_PIROLISIS
	uint16_t TimerEsperaLecturaTemperatura;
#else
	uint8_t TimerEsperaLecturaTemperatura;
#endif
////////////TEST OCULTO//////////////
uint8_t EstadoTestOculto;
uint8_t TeclaActual;
uint16_t TimerHorasCalor;
uint16_t TimerConexionRed;
uint16_t TimerTestOcultoRefrigeracion;
uint16_t TimerHorasActivacion;
uint8_t TimeResetMem;
////////////TEST COMPROBADOR//////////////
uint8_t TimerEntradaModoTest;
uint8_t TimerPuertaCerradaReset;
////////////DATOS EEPROM PARA TEST OCULTO//////////////
#define HORAS_ACTIVACION 				0x4000
#define HORAS_CALOR		 				0x4002
#define CICLOS_PIROLISIS 				0x4004
#define CICLOS_HYDROCLEAN 				0x4006
#define TIEMPO_CONEXION_RED				0x4008
#define DESBORDAMIENTO_CONEXION_RED 	0x400A
#define TIEMPO_REFRIGERACION		 	0x400C

#ifdef COMPILAR_PIROLISIS
	//PIROLISIS
	uint8_t EstadoPirolisis;
	uint16_t TimerPirolisis;
	uint8_t ProgramaPiro;
	uint16_t TimerVisualizacionPirolisis;
	_Bool f_PirolisisON;
	_Bool f_FinPirolisis;
//	uint16_t RetardoDesconexionCalentamiento;
//#ifdef COMPILAR_HLB820 
#if (defined(COMPILAR_HLB820) || defined(COMPILAR_SINTURBO))
	uint16_t TemperaturaPromedioHorno=0;
#endif
	uint8_t NumeroSumasTemperatura=0;
	_Bool f_RefrigeracionPiroON;
//_Bool f_NuevaTemperaturaSuperior;
//_Bool f_NuevaTemperaturaInferior;
//_Bool f_CambioFuncion;
	_Bool f_PirolisisCancelada;
	_Bool f_PrimerCicloECOTerminado;
	_Bool f_EsperaPasoPorOFF;
#endif
//HYDROCLEAN
uint16_t TimerONHydroclean;//cuenta en segundos
uint16_t TimerOFFHydroclean;//cuenta en segundos
uint8_t TimerHydrocleanEstadoOFF;
_Bool f_HydrocleanON;
_Bool f_FinHydroClean;
_Bool f_Hydro_OFF;
_Bool f_PrimerBeep;
uint8_t TimerSeguridadNinos;
//ECO
uint16_t TimerModoEco;
#ifndef COMPILAR_PIZZAMASTER
uint16_t TiempoECO_ON;
uint16_t TiempoECO_OFF;
#endif
uint8_t NivelECO;
uint8_t TimerTermicoOFF;
uint8_t TimerConmutadorOFF;
_Bool f_ModoECO_ON;
_Bool f_ECO_OFF;

uint8_t NuevoEstadoEntradas;
_Bool f_Punto;
_Bool f_PuntoIntermitente;
_Bool f_TimerReloj;
_Bool f_ShowRoom;
_Bool f_RetardoRefrigeracion;
_Bool f_BloqueoTeclado;
_Bool f_EventoApagarHorno;
_Bool f_AbrirReleBloqueoTeclado;
_Bool f_Calentando;
_Bool f_PrimerCorte;
_Bool f_VisualizacionTiempoON;

uint8_t TimerSeleccionFuncion;
#ifdef COMPILAR_PIROLISIS
uint16_t TiempoCalentado=60;
uint16_t TiempoEsperaCalentando=5;
_Bool 	 f_SeleccionON=0;
uint8_t TiempoConmutacion;
#endif

#ifdef COMPILAR_OLD_CHEF
uint8_t TimerDisplayChef;
_Bool f_Recetas;
_Bool f_VisualizacionChef;
_Bool f_key;
_Bool f_oldstate;
_Bool f_Puerta;
_Bool f_chef;
_Bool f_CocinadoChef;
uint8_t PasosChef;
uint8_t ProgramaChef;
uint8_t ProgramaPeso;
uint8_t ValoresPeso[10];
float TiempoCocinado;
float PuntoTemperaturaChef;
uint16_t TimerIntermitenciaChef;
uint16_t PorcentajeTurn;


typedef struct
{
    uint8_t id;
    uint8_t PresetDisplay;
    uint8_t MinDisplay;
    uint8_t MaxDisplay;
    uint8_t StepDisplay;
    uint8_t PresetTemperatura;
    uint8_t MinTemperatura;
    uint8_t MaxTemperatura;
    uint8_t PresetTiempo;
    uint8_t MinTiempo;
    uint16_t MaxTiempo;
    _Bool Preheat;
    _Bool Turn;
    uint8_t TurnPercent;
}Tabla_t;
const Tabla_t TablaRecetas[10] =
{
  { 0, 20, 10, 100, 1, 170, 162, 171, 120,  90, 280, 0, 0,  0},
  { 1, 20, 10,  50, 1, 170, 160, 170, 120,  70, 210, 0, 0,  0},
  { 2, 15, 10,  25, 1,  90,  80,  90,  35,  25,  55, 1, 0,  0},
  { 3, 10,  5,  20, 1, 180, 160, 180,  60,  40,  87, 0, 1, 70},
  { 4, 50, 40, 100, 1, 150, 150, 160, 178, 148, 280, 0, 1, 70},
  { 5,  8,  5,  20, 1, 120, 108, 120,  15,  12,  27, 1, 0,  0},
  { 6,  8,  5,  15, 1, 180, 180, 180,   5,   5,  12, 1, 0,  0},
  { 7,  0,  0,   0, 0, 170, 170, 170,  70,  70,  70, 0, 0,  0},
  { 8,  0,  0,   0, 0, 170, 170, 170,  70,  70,  70, 0, 0,  0},
  { 9,  0,  0,   0, 0, 180, 180, 180,  20,  20,  20, 1, 0,  0}
};
#endif


#if (defined(COMPILAR_GAS)/*||defined(COMPILAR_PIZZAMASTER)*/)
#define CONMUTADOR_FUNCIONES (PUERTO_D & B01101100)
uint8_t EstadoConmutadorAnterior;

typedef enum
{
  EstadoFiltro_Inicio,
  EstadoFiltro_Operacion
}EstadoFiltro_t;

uint8_t ConmutadorFuncionesFiltrado()
{
    uint8_t valor;
    static uint8_t estable= 0;
    static uint8_t fluctuante= 0;
    static EstadoFiltro_t estado = EstadoFiltro_Inicio;
    static uint8_t contador = 0;

    switch(estado)
    {
        case EstadoFiltro_Inicio:
            estable=fluctuante=CONMUTADOR_FUNCIONES;
            estado = EstadoFiltro_Operacion;
        break;

        case EstadoFiltro_Operacion:

            valor=CONMUTADOR_FUNCIONES;
            if(fluctuante!=valor)
            {
                fluctuante = valor;
                contador = 0;
            }
            else
            if(fluctuante==valor)
            {
                contador++;
            }
            if(contador>13)
            {
                contador = 0;
                estable = fluctuante;
            }
        break;
    }
    return estable;
}
#endif

#ifdef COMPILAR_PIZZAMASTER
uint32_t TimerContadorECO=0;
#define HORNO_H600  0
#define HORNO_HK    1
#define PREHEAT_TIME_PM_H600    (35*60)         //35 min
#define PREHEAT_TIME_PM_HK      (28*60)         //30 min
#define ALARM_TIME_PM       90              //90 s
#define COOK_TIME_PM_H600        (1*60*60+25*60) //1:25 horas
#define COOK_TIME_PM_HK       (1*60*60+30*60)   //1:30 horas
//#define ATENUAR_PICO_TIME   300             //5 min
uint8_t ModeloHorno;
uint8_t f_PizzamasterPreInicio;
uint8_t f_PizzamasterON;
uint8_t f_PizzaMasterCooldownON;
uint8_t PasosPizzamaster;
uint16_t TimerPizzamaster;
uint16_t TimerAlarmPizzamaster;
//uint16_t TimerAtenuarPrimerPico;
uint8_t TimerCalentamientoPizzamasterON;
uint8_t TimerCalentamientoPizzamasterOFF;
//uint16_t TimerEstabilizacionPizzamaster;
uint16_t DisplayContadorPizzamaster;
uint8_t TimerRetardoLamp;
uint32_t TimerLampara;
uint32_t TimerMaxTemp;
uint8_t f_LamparaCocinado;
//uint8_t f_LamparaCocinado_inicial;
uint8_t f_LamparaPuerta;
uint8_t f_LamparaPermanente;

uint8_t f_PuertaCerradaPrev;
uint8_t f_CierrePuertePizzamaster;

uint8_t f_PauseBloqueoPuerta;
uint8_t f_PauseBloqueoPuertaPrev;

const int8_t Atenuacion1erPico[] = {20, 10, 5, 0};
uint8_t LvlAtenuacion1erPico = 0;

int16_t TemperaturaHornoInerciaPM;
int16_t InerciaCalentamientoPM;
uint8_t TimerInerciaPM;

#define LVL_ATENUACION          3
#define TIMEOUT_LUZ_COCINADO    60
#define TIMEOUT_LUZ_COC_PM      45//Cambio de 30 a 45 en V 10 
#define TIMEOUT_LUZ_PUERTA      15
#define RETARDO_LUZ_COCINADO    2

#endif  

#ifdef COMPILAR_GAS_ETRON
#define E01_TIMEUOT (3000/BASE_TIEMPOS)
uint16_t TimerSignal_P4= E01_TIMEUOT;  //Tiempo de deteccion de senal
_Bool f_PREGAS;
_Bool f_E01_GAS;
_Bool f_E01_GAS_Blink;
#endif 


_Bool f_TiempoEspera;

//ECO
void ResetFuncionECO(void)
{
    f_VisualizacionECO=0;
	TimerModoEco=0;
#ifdef COMPILAR_PIZZAMASTER
    TimerContadorECO=0;
#else
	TiempoECO_ON=0;
	TiempoECO_OFF=0;
#endif
	f_ModoECO_ON=0;
	TimerTermicoOFF=0;
	TimerConmutadorOFF=0;
	NivelECO=0;
}
void IniEco(uint8_t modoeco)
{
    CambioFuncion();
	f_ModoECO_ON=1;
	NivelECO=modoeco;
	TimerVisualizacion=TIMEOUT_VISUALIZACION_ECO;
	f_VisualizacionECO=1;
    f_VisualizacionTemperatura=0;
	TimerModoEco=0;
	NuevoEstadoReloj=EstadoReloj=EstadoReloj_NORMAL;
	if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
	else f_EditandoAviso=0;
#ifdef COMPILAR_PIROLISIS
	f_CambioFuncion=1;
	f_PrimerCicloECOTerminado=0;

    #ifndef COMPILAR_PIZZAMASTER
    #if (defined(COMPILAR_HLB820) || defined(COMPILAR_SINTURBO))
		if		(TemperaturaConsignaHorno<150)									{TiempoECO_ON=35*60;TiempoECO_OFF=6*60;}
		else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){TiempoECO_ON=40*60;TiempoECO_OFF=19*60;}
		else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){TiempoECO_ON=35*60;TiempoECO_OFF=19*60;}
		else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){TiempoECO_ON=35*60;TiempoECO_OFF=15*60;}
		else if (TemperaturaConsignaHorno>=210)									{TiempoECO_ON=35*60;TiempoECO_OFF=10*60;}
	#else
		if		(TemperaturaConsignaHorno<150)									{TiempoECO_ON=35*60;TiempoECO_OFF=6*60;}
		else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){TiempoECO_ON=40*60;TiempoECO_OFF=25*60;}
		else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){TiempoECO_ON=35*60;TiempoECO_OFF=25*60;}
		else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){TiempoECO_ON=30*60;TiempoECO_OFF=25*60;}
		else if (TemperaturaConsignaHorno>=210)									{TiempoECO_ON=35*60;TiempoECO_OFF=10*60;}
	#endif
    #endif
#endif

	ResetHydroclean();
	ResetBeepX();
}


//PIRO
#ifdef COMPILAR_PIROLISIS
	void ResetPiro(void)
	{
		f_PirolisisON=0;
		f_FinPirolisis=0;
		f_PirolisisCancelada=0;
		EstadoPirolisis=EstadoPirolisis_ESPERA_PROGRAMA;
		TimerPirolisis=0;
		ProgramaPiro=2;
		TimerPirolisis=0;
		EstadoReloj=EstadoReloj_NORMAL;
	}
#endif
void CambioFuncion(void)
{   
//#ifdef COMPILAR_PIROLISIS
//  if((f_PirolisisON) && (EstadoPirolisis==EstadoPirolisis_PIROLISIS_ON))
//	{
//		EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
//	    TimerPirolisis=0;
//		f_FinPirolisis=1;
//		f_PirolisisON=0;
//		f_PirolisisCancelada=1;
//	}
//	else
//	{
//#endif
       
		f_PrimerCorte=0;
#ifdef COMPILAR_PIROLISIS
		f_PirolisisON=0;
		f_RefrigeracionPiroON=0;
#endif
		//f_NuevaTemperaturaConsigna=1;
		ResetHydroclean();
#ifdef COMPILAR_PIROLISIS
		ResetPiro();
		TemperaturaConsignaHornoAnterior=TemperaturaConsignaHorno=LeeTemperaturaConsigna();
#endif

#ifdef COMPILAR_CHEF
        if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
        ResetControlChef();
#endif

#ifdef COMPILAR_T300  
        TemperaturaConsignaHorno=LeeTemperaturaConsigna();     
        if((NuevoEstadoEntradas!=ESTATICO_H600)&&(NuevoEstadoEntradas!=ESTATICO_HK)&&
           (NuevoEstadoEntradas!=HORNO_OFF_H600)&&(NuevoEstadoEntradas!=HORNO_OFF_HK)) // Invierto la condición para que ECO trabaje a 275
            if(TemperaturaConsignaHorno>275) TemperaturaConsignaHorno=275;
#endif
            
		EstadoReloj=NuevoEstadoReloj=EstadoReloj_NORMAL;
		f_VisualizacionTiempoON=1;

#ifdef COMPILAR_SABBAT
        ResetFuncionECO();
        ResetControlTemperaturaSabbat();

        if(NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_H600 ||  NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_HK)
        {
            ResetProgramacionX();
            EstadoEntradas=NuevoEstadoEntradas;
            NuevoEstadoReloj=EstadoReloj_SABBAT;
        }
#endif

#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
        ResetFuncionECO();
#ifdef COMPILAR_OLD_CHEF
        if(NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_H600 ||  NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_HK)
#endif          
#ifdef COMPILAR_CHEF
        if(NuevoEstadoEntradas==CHEF_H600 ||  NuevoEstadoEntradas==CHEF_HK)          
#endif          
        {
            ResetProgramacionX();
            EstadoEntradas=NuevoEstadoEntradas;
            NuevoEstadoReloj=EstadoReloj_CHEF;
        }
#endif
        
#ifdef COMPILAR_PIZZAMASTER
        ResetFuncionECO();       
       
        //if ((f_LamparaPuerta || f_LamparaCocinado || f_LamparaPermanente) && !BloqueoPuerta)    //Forzar apagar lampar, si se encuentra en proceso de bloqueo de puerta no modificar estado del RELE4
        //    ResetLampX();
        
        if((NuevoEstadoEntradas==PIZZAMASTER_H600) || (NuevoEstadoEntradas==PIZZAMASTER_HK))
        {            
            ResetProgramacionX();
            ResetControlPizzamasterX();
            EstadoEntradas=NuevoEstadoEntradas;
            NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;  
        }
#endif
 


#ifdef COMPILAR_PIROLISIS      
		f_CambioFuncion=1;
#endif
//	}
//#endif
}
void ResetHydroclean(void)
{
	TimerONHydroclean=0;
	TimerOFFHydroclean=0;
	f_HydrocleanON=0;
	f_FinHydroClean=0;
	f_Hydro_OFF=0;
	FinBeepAviso();
}

void ResetControlX(void)
{
#ifdef COMPILAR_PIROLISIS    
    NuevoEstadoReloj=EstadoReloj=EstadoReloj_DESBLOQUEAR_PUERTA;
#endif
    
	f_HoraNoValida=1;
	f_TimerReloj=0;
	f_Punto=0;
	f_PuntoIntermitente=0;
	f_ShowRoom=0;
	f_RetardoRefrigeracion=0;

	f_BloqueoTeclado=0;
        f_TiempoEspera = 0;

	//HYDROCLEAN
	f_HydrocleanON=0;
	f_FinHydroClean=0;
	f_PrimerBeep=0;

	TimeoutIntermitencia=0;
	TimerFunciones=0;
	TimerVisualizacion=0;
	TimerContadorTiempoON=0;
	TimerMuestraDemo=0;
	TimerTestRefrigeracion=0;
	TimerHornoOFF=4000;//por poner cualquier valor mayor de una hora (3600s)
	TimerEncendidoLedCalentamiento=0;
	TimerSeleccionFuncion=0;
	FuncionReloj=FUNCION_AVISADOR;
	EstadoTestOculto=EstadoTestOculto_TECLADO;
	f_VisualizacionTiempoON=1;
	//ECO
	ResetFuncionECO();
#ifdef COMPILAR_PIROLISIS
	//PIRO
	ResetPiro();
	TimerEsperaLecturaTemperatura=(7000/BASE_TIEMPOS);
	//f_NuevaTemperaturaConsigna=1;
	f_RefrigeracionPiroON=0;
	f_CambioFuncion=1;
	f_IncrementoTemperaturaCO2=0;
    TiempoConmutacion=0;
    
    TimerForzarDesbloqueoPuerta = TIEMPO_DESBLOQUEAR_PUERTA;
    f_EsperaPasoPorOFF=1;
    
#endif
#ifndef COMPILAR_PIROLISIS
    NuevoEstadoReloj=EstadoReloj=EstadoReloj_RESET;
#endif
    TimerEntradaModoTest=(2000/BASE_TIEMPOS);
#ifdef COMPILAR_PIZZAMASTER
    f_LamparaCocinado = 0;
    //f_LamparaCocinado_inicial = 0;
    f_LamparaPuerta = 0;
    f_LamparaPermanente = 0;
    TimerLampara = 0;
    TimerMaxTemp = 60000/BASE_TIEMPOS;
#endif
#ifdef COMPILAR_SABBAT
    ResetControlTemperaturaSabbat();
#endif
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
        ResetControlChef();
#endif
}

#ifdef COMPILAR_CHEF
void GoToChef()
{
    NuevoEstadoReloj = EstadoReloj_CHEF;
}
#endif


void GrabarDatoEEPROM(uint32_t direccion,word2bytes dato)
{
	FLASH_Unlock(FLASH_MEMTYPE_DATA);
	FLASH_ProgramByte(direccion,dato.UINT8.L);
	FLASH_ProgramByte(direccion+1,dato.UINT8.H);
	FLASH_Lock(FLASH_MEMTYPE_DATA);
}
void IncrementoDatoEEPROM(uint32_t direccion)
{
	word2bytes c;
	c.UINT8.L=FLASH_ReadByte(direccion);
	c.UINT8.H=FLASH_ReadByte(direccion+1);
	c.UINT16+=1;
	GrabarDatoEEPROM(direccion,c);
}
uint16_t LeerDatoEEPROM(uint32_t direccion)
{
	word2bytes c;
	c.UINT8.L=FLASH_ReadByte(direccion);
	c.UINT8.H=FLASH_ReadByte(direccion+1);
	return c.UINT16;
}

void ResetPinesUART(void)
{
    UART2_DeInit();
#if defined(COMPILAR_TEST_COMPROBADOR)
	f_EnComprobador=0;
#endif
	GPIO_Init(GPIOD,GPIO_PIN_5,GPIO_MODE_IN_PU_NO_IT);
}

#ifdef COMPILAR_PIROLISIS
extern uint16_t DelayConmutador;
#endif

void ControlX(void)
{
	uint8_t Teclado;
	uint8_t c;
	word2bytes w;
    
#ifdef COMPILAR_PIZZAMASTER
    if (SEL3 == 0)
      ModeloHorno = HORNO_HK;
    else
      ModeloHorno = HORNO_H600;
#endif    

#ifdef COMPILAR_DEPURAR
	//	if(EstadoTouch & 0x01)SetLED(LED_DURACION);
	//	if(EstadoTouch & 0x02)SetLED(LED_CALENTAMIENTO);
	//	if(EstadoTouch & 0x04)SetLED(LED_BLOQUEO);
	//	if(EstadoTouch & 0x08)SetLED(LED_AVISADOR);
	//	if(EstadoTouch & 0x10)SetLED(LED_HORA_FIN);
	//#ifdef COMPILAR_5_TECLAS
	//	if(Depurar==0)SetLED(LED_DURACION);
	//	if(Depurar==1)SetLED(LED_CALENTAMIENTO);
	//	if(Depurar==2)SetLED(LED_BLOQUEO);
	//	if(Depurar==3)SetLED(LED_AVISADOR);
	//	if(Depurar==4)SetLED(LED_HORA_FIN);
	//
	//	int2BCD(ValorInstantaneo[Depurar]);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,miles);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,centenas);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
	//#endif
	//#ifdef COMPILAR_3_TECLAS
	//	if(Depurar==0)SetLED(LED_CALENTAMIENTO);
	//	if(Depurar==1)SetLED(LED_BLOQUEO);
	//	if(Depurar==2)SetLED(LED_AVISADOR);
        //
	//	int2BCD(ValorInstantaneo[Depurar]);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,miles);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,centenas);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,decenas);
	//	DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,unidades);
	//#endif
#else

	w.UINT16=0;
#ifdef COMPILAR_PIROLISIS
	TemperaturaConsignaHorno=LeeTemperaturaConsigna();
	if(f_PuertaCerrada){ResetPinesUART();}
    
////////////// BLOQUEO DE LA PUERTA ////////////////
	BloqueoPuertaX();
#endif
	Teclado=LeeTeclado();
	if(TimerEntradaModoTest)
	{
      TimerEntradaModoTest--;
      if(TimerEntradaModoTest==0){ResetPinesUART();}
    }
#ifdef COMPILAR_PIZZAMASTER
    LampX(Teclado);
#endif
   
    
#ifdef COMPILAR_PIROLISIS     

#ifdef COMPILAR_PIZZAMASTER

    if(FuncionCocinado == PIZZAMASTER_H600)
        TemperaturaConsignaHorno = TEMPERATURA_CONSIGNA_PIZZAMASTER_H600;
    else if (FuncionCocinado == PIZZAMASTER_HK)
        TemperaturaConsignaHorno = TEMPERATURA_CONSIGNA_PIZZAMASTER_HK;
    else             
#endif

#ifdef  COMPILAR_SABBAT
    if(FuncionCocinado== SABBAT_DEFROST_O_CHEF_H600 || FuncionCocinado==SABBAT_DEFROST_O_CHEF_HK)
        TemperaturaConsignaHorno= TEMPERATURA_CONSIGNA_SABBAT;
    else
#endif
	if(f_PirolisisON)		{TemperaturaConsignaHorno=485-50;					}
	else if(f_HydrocleanON)	{TemperaturaConsignaHorno=250;						}
#ifdef COMPILAR_OLD_CHEF
    else if(f_chef) {TemperaturaConsignaHorno = (uint16_t)(PuntoTemperaturaChef);}
#endif      
#ifdef COMPILAR_CHEF
    else if(f_chef) {TemperaturaConsignaHorno = (uint16_t)(TemperaturaChef);}
#endif
#ifdef COMPILAR_TEMP_275
    else {
        uint16_t lecturaTemp = LeeTemperaturaConsigna(); // Tiene que ser 16 bit porque pasa de 255!!!

        if ((lecturaTemp > 250) && ((FuncionCocinado != ESTATICO_HK) && (FuncionCocinado != ESTATICO_H600) && (FuncionCocinado !=HORNO_OFF_HK) && (FuncionCocinado !=HORNO_OFF_H600)))
        {
            if(TemperaturaConsignaHorno>250) TemperaturaConsignaHornoAnterior= 250;// evitar que se active la visualización de temperatura cuando estas cambiando de función
            TemperaturaConsignaHorno = 250;
        }
        else
            TemperaturaConsignaHorno = lecturaTemp;
    }
#elif defined(COMPILAR_T300)
    else    
    {
        TemperaturaConsignaHorno=LeeTemperaturaConsigna();    
        if((NuevoEstadoEntradas!=ESTATICO_H600)&&(NuevoEstadoEntradas!=ESTATICO_HK)&&
           (NuevoEstadoEntradas!=HORNO_OFF_H600)&&(NuevoEstadoEntradas!=HORNO_OFF_HK)) // Invierto la condición para que ECO trabaje a 275
            if(TemperaturaConsignaHorno>275) TemperaturaConsignaHorno=275;
    }
#else
	else
        {
          uint8_t lecturaTemp = LeeTemperaturaConsigna();
        
          if ((FuncionCocinado != ESTATICO_HK) && (lecturaTemp > 250))
            TemperaturaConsignaHorno = 250;
          else
            TemperaturaConsignaHorno = lecturaTemp;
        }
#endif


	if((TemperaturaConsignaHorno!=TemperaturaConsignaHornoAnterior) && !f_HoraNoValida)
	{
		if(TemperaturaConsignaHorno>TemperaturaConsignaHornoAnterior){c=TemperaturaConsignaHorno-TemperaturaConsignaHornoAnterior;}
		else if(TemperaturaConsignaHornoAnterior>TemperaturaConsignaHorno){c=TemperaturaConsignaHornoAnterior-TemperaturaConsignaHorno;}
		if(c>=5)
		{
			f_NuevaTemperaturaSuperior=1;
			f_NuevaTemperaturaInferior=1;
//			if(((FuncionCocinado==TURBO_H600)||(FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO1_H600))
//			&&(TimerContadorTiempoON<(17*60))&&(TemperaturaConsignaHorno>130))
//				RetardoDesconexionCalentamiento=170*(1000/BASE_TIEMPOS);
//			else
//				RetardoDesconexionCalentamiento=0;
				
			if(!f_PirolisisON && !f_FinPirolisis && !f_HydrocleanON &&(TemperaturaConsignaHorno>=50)&&
                (FuncionCocinado!=SABBAT_DEFROST_O_CHEF_H600)&&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_HK) SOLO_MPZZ(&& (FuncionCocinado!=PIZZAMASTER_H600) && (FuncionCocinado!=PIZZAMASTER_HK)))
			{

				f_VisualizacionTemperatura=1;TimerVisualizacion=TIMEOUT_VISUALIZACION_TEMPERATURA;
			}
			else{f_VisualizacionTemperatura=0;TimerVisualizacion=0;}
			//if((TemperaturaConsignaHorno>=50)&&(FuncionCocinado!=DEFROST_H600)&&(FuncionCocinado!=DEFROST_HK)){f_NuevaTemperaturaConsigna=1;}
			TemperaturaConsignaHornoAnterior=TemperaturaConsignaHorno;
			if(f_ModoECO_ON)
			{
#ifndef COMPILAR_PIZZAMASTER
#if (defined(COMPILAR_HLB820) || defined(COMPILAR_SINTURBO))
			  	if		(TemperaturaConsignaHorno<150)									{if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=6*60;}
				else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=40*60;}TiempoECO_OFF=19*60;}
				else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=19*60;}
				else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=15*60;}
				else if (TemperaturaConsignaHorno>=210)									{if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=10*60;}
#else
			  	if		(TemperaturaConsignaHorno<150)									{if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=6*60;}
				else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=40*60;}TiempoECO_OFF=25*60;}
				else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=25*60;}
				else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){if(!f_PrimerCicloECOTerminado){TiempoECO_ON=30*60;}TiempoECO_OFF=25*60;}
				else if (TemperaturaConsignaHorno>=210)									{if(!f_PrimerCicloECOTerminado){TiempoECO_ON=35*60;}TiempoECO_OFF=10*60;}
#endif
#endif
			}
		}
	}
	else if(f_HoraNoValida){TemperaturaConsignaHornoAnterior=TemperaturaConsignaHorno;}

	if(f_CambioFuncion)
	{
		f_CambioFuncion=0;
		f_NuevaTemperaturaSuperior=1;
		f_NuevaTemperaturaInferior=1;
//		if(((FuncionCocinado==TURBO_H600)||(FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO1_H600))
//		&&(TimerContadorTiempoON<(17*60))&&(TemperaturaConsignaHorno>130))
//			RetardoDesconexionCalentamiento=170*(1000/BASE_TIEMPOS);
//		else
//			RetardoDesconexionCalentamiento=0;
		//if(TemperaturaConsignaHorno>TemperaturaHorno)//U224
		//	f_AumentarRetardoDesconexion=1;			   //U224

		//if(TemperaturaConsignaHorno>=50)f_NuevaTemperaturaConsigna=1;
		////////////////////QUITAMOS ESTO EN VERSION P005/////////////////////////
		//if(TemperaturaConsignaHorno>TemperaturaHorno)
		//{
		//	if((FuncionCocinado!=ESTATICO_HK)&&(FuncionCocinado!=HYDROCLEAN_HK)&&(FuncionCocinado!=PIRO_HK)&&(FuncionCocinado!=PIRO_H600)){RetardoDesconexionCalentamiento=RETARDO_DESCONEXION_CALENTAMIENTO;}
		//	else																														  {RetardoDesconexionCalentamiento=0;}
		//	//f_NuevaTemperaturaSuperior=1;
		//	//f_NuevaTemperaturaInferior=0;
		//}
		//else
		//{
		//	RetardoDesconexionCalentamiento=0;
		//	//f_NuevaTemperaturaInferior=1;
		//	//f_NuevaTemperaturaSuperior=0;
		//}
	}

#ifndef COMPILAR_TEMP_275 // En los MPZZ que pueden subir hasta 275 esto ya no tiene sentido y se elimina por solicitud de Teka:
	//En las funciones estáticas, para pasar la prueba de CO2, nos piden que cuando el horno lleve dos horas cocinando a 250ºC suba la temperatura a 280ºC.
	//Así, sin más.
	if((TemperaturaConsignaHorno==250)&&(TimerContadorTiempoON>=(60*60))&&((FuncionCocinado==ESTATICO_H600) || (FuncionCocinado==ESTATICO_HK)))
	{
		if(!f_IncrementoTemperaturaCO2)
		{
			f_IncrementoTemperaturaCO2=1;
			f_NuevaTemperaturaSuperior=1;
			f_NuevaTemperaturaInferior=1;
		}
		TemperaturaConsignaHorno=280;
	}
#endif

#endif

	f_TimerReloj=0;

#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
    NuevoEstadoEntradas=ConmutadorX();
    if(f_HoraNoValida)
    {
        NuevoEstadoEntradas=HORNO_OFF;
    }
#else

    #if (defined(COMPILAR_GAS)/*||defined(COMPILAR_PIZZAMASTER)*/)    
            NuevoEstadoEntradas=ConmutadorFuncionesFiltrado();
    #else
    #ifdef COMPILAR_PIROLISIS        
        static uint8_t EstadoEntradasAnterior=0;
    #endif    
        //EstadoReloj=NuevoEstadoReloj;
        NuevoEstadoEntradas=(PUERTO_D & B01101100);
        
    #endif

    #ifndef COMPILAR_PIROLISIS
        #if (!defined(COMPILAR_GAS) && !defined(COMPILAR_GAS_ETRON))
            if(ENTRADA_SELECCION_CAVIDAD)
            {
                NuevoEstadoEntradas+=B10000000;

            }	//si está CON puente la entrada es cero y la cavidad es HK.
                                                                            //si esta SIN puente la entrada es uno y la cavidad es H600.
            //Cuando está seleccionada alguna función de cocinado, excepto Hydroclean, la señal PIN2-SEL3-PD6 se pone a cero. Si está en función hydroclean o apagado
            //se pone a uno. Lo que hacemos aqui es ver si el horno está apagado y se cambia el estado de las entradas para indicar al resto de las funciones que el
            //horno está apagado
            if((SEL3==1)&&(NuevoEstadoEntradas!=HYDROCLEAN_H600)&&(NuevoEstadoEntradas!=HYDROCLEAN_HK))
            {
                if(ENTRADA_SELECCION_CAVIDAD)NuevoEstadoEntradas=HORNO_OFF_H600;
                else						 NuevoEstadoEntradas=HORNO_OFF_HK;
            }
        #endif

        if(f_HoraNoValida)
        {
            if(ENTRADA_SELECCION_CAVIDAD)EstadoEntradas=NuevoEstadoEntradas=HORNO_OFF_H600;
            else						 EstadoEntradas=NuevoEstadoEntradas=HORNO_OFF_HK;

        }
    #endif

#endif

#ifdef COMPILAR_SABBAT
    if( (EstadoEntradas==SABBAT_DEFROST_O_CHEF_HK || EstadoEntradas== SABBAT_DEFROST_O_CHEF_H600) &&  EstadoEntradas!= NuevoEstadoEntradas)
        TemperaturaConsignaHornoAnterior=TemperaturaConsignaHorno=LeeTemperaturaConsigna();
#endif
	c=(HoraActual/60);
	if(c<6)f_BajarLuminosidad=1;
	else f_BajarLuminosidad=0;

	if(TimeoutIntermitencia)
		TimeoutIntermitencia--;
	if(TimerReloj)
	{
		TimerReloj--;
		if(TimerReloj==0)
			f_TimerReloj=1;
	}

	if(TimerFunciones)TimerFunciones--;
	if(TimerTestRefrigeracion)TimerTestRefrigeracion--;
	if(TimerVisualizacion)TimerVisualizacion--;
    
#ifndef COMPILAR_PIROLISIS
	if(EstadoReloj!=NuevoEstadoReloj)
		EstadoReloj=NuevoEstadoReloj;
#endif
	if(Teclado==TECLA_SEGURIDAD)
	{
		f_BloqueoTeclado=!f_BloqueoTeclado;
		IniBeepBloqueo();
		if(f_BloqueoTeclado)
		{
			//si cuando se bloquea el teclado no hay ninguna función seleccionada se abre el rele de calentamiento hasta que se desbloquea el teclado
			if((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)
#ifdef COMPILAR_GAS
                           ||(FuncionCocinado==HORNO_OFF_GAS)||(FuncionCocinado!=ESTATICO_H600)
#endif
//#ifdef COMPILAR_GAS_ETRON
//                           ||(FuncionCocinado==HORNO_OFF_GAS) /*||(FuncionCocinado!=ESTATICO_H600)||(FuncionCocinado!=PRE_GAS)||(FuncionCocinado!=HORNO_ON_GAS)*/
//#endif
                             )	{f_AbrirReleBloqueoTeclado=1;}
			else							{TimerSeguridadNinos=(2000/BASE_TIEMPOS);}
		}
		else
		{
			f_AbrirReleBloqueoTeclado=0;
			TimerSeguridadNinos=0;
		}
	}
	if(f_BloqueoTeclado)
		SetLED(LED_SEGURIDAD);
	//HYDROCLEAN
#ifdef COMPILAR_PIROLISIS
	if(f_BloqueoTeclado && !f_AbrirReleBloqueoTeclado && !f_HydrocleanON && !f_PirolisisON)
#else
	if(f_BloqueoTeclado && !f_AbrirReleBloqueoTeclado && !f_HydrocleanON)
#endif
	{
		if((TimerSeguridadNinos>0)&&((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)
#ifdef COMPILAR_GAS
                           ||(FuncionCocinado==HORNO_OFF_GAS)||(FuncionCocinado!=ESTATICO_H600)
#endif
//#ifdef COMPILAR_GAS_ETRON
//                           || (FuncionCocinado==HORNO_OFF_GAS) /*|| (FuncionCocinado!=ESTATICO_H600)||(FuncionCocinado!=PRE_GAS)||(FuncionCocinado!=HORNO_ON_GAS)*/
//#endif
                                               ))
		{
			TimerSeguridadNinos--;
			if(TimerSeguridadNinos==0)
				f_AbrirReleBloqueoTeclado=1;
		}
		else if((FuncionCocinado!=HORNO_OFF_H600)||(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
                        ||(FuncionCocinado!=HORNO_OFF_GAS)||(FuncionCocinado==ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS_ETRON
                        ||(FuncionCocinado!=HORNO_OFF_GAS)||(FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==PRE_GAS)||(FuncionCocinado==HORNO_ON_GAS)
#endif

                          )
			TimerSeguridadNinos=(2000/BASE_TIEMPOS);
	}

	if(Teclado!=TECLA_LIBRE)
	{
		if(f_BloqueoTeclado){Teclado=TECLA_LIBRE;}
		if(f_Avisando)
		{
			FinBeepAviso();
			ResetAvisadorX();
#ifdef COMPILAR_PIROLISIS
			if(f_PirolisisON)EstadoReloj=EstadoReloj_PIROLISIS;
#endif
			if(f_HydrocleanON)EstadoReloj=EstadoReloj_HYDROCLEAN;
			Teclado=TECLA_LIBRE;
		}
		if(f_FinProgramacionDuracion || f_FinProgramacionFin)
		{
			FinBeepAviso();
			ResetProgramacionX();
			//ResetFuncionECO(); // Si se hace esto y se mantiene el encoder en ECO, la función ECO deja de hacer cortes.
            SOLO_MPZZ(TimerContadorECO=f_PrimerCicloECOTerminado=0;) // Esto hace que arranque por el primer ciclo de nuevo
#ifdef COMPILAR_CHEF
            if(EstadoChef==CHEF_FIN) EstadoChef=CHEF_STANDBY;
#endif
			Teclado=TECLA_LIBRE;
		}
#ifdef COMPILAR_PIROLISIS
		if(f_FinPirolisis && f_PirolisisON)
		{
			//EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
			f_PirolisisON=0;
			FinBeepAviso();
			Teclado=TECLA_LIBRE;
		}
#endif
		if(f_FinHydroClean)
		{
			//TimerONHydroclean=TimerOFFHydroclean=0;
			//NuevoEstadoReloj=EstadoReloj=EstadoReloj_NORMAL;
			//f_FinHydroClean=0;
			//f_HydrocleanON=0;
			FinBeepAviso();
			Teclado=TECLA_LIBRE;
		}
		if(f_ShowRoom)
			TimerMuestraDemo=60;

#ifdef COMPILAR_PIROLISIS             
		if(BloqueoPuerta.Error)
		{
			BloqueoPuerta.Error=0;
			FinBeepAviso();
		}
        if(BloqueoPuerta.Fallo && (EstadoReloj==EstadoReloj_FALLO))
		{
			FinBeepAviso();
		}       
#endif                  
	}
        
        if(!f_TiempoEspera){       
          TimerEsperaPantalla--;
          if(TimerEsperaPantalla==0){                      
            f_TiempoEspera = 1; 
            TimerEsperaPantalla = SCREEN_TIMEUOT;
          }
        }     
#ifdef COMPILAR_CHEF
    if(f_ReleOFFChef)
        f_ReleON=0;
#endif            
#ifdef COMPILAR_PIROLISIS
    if((EstadoEntradas!=NuevoEstadoEntradas) && (!f_HoraNoValida) && !f_AbrirReleBloqueoTeclado && (EstadoPirolisis!=EstadoPirolisis_ESPERA_DESBLOQUEO) && (EstadoReloj!=EstadoReloj_FALLO) SOLO_MPZZ(&& !f_PizzaMasterCooldownON))
#else
//#ifdef COMPILAR_GAS_ETRON
//	if((EstadoEntradas!=NuevoEstadoEntradas) && (!f_HoraNoValida) && !f_AbrirReleBloqueoTeclado /*&& (!(EstadoEntradas == HORNO_ON_GAS && NuevoEstadoEntradas==PRE_GAS && !f_E01_GAS)) && (!(NuevoEstadoEntradas==HORNO_ON_GAS && EstadoEntradas == PRE_GAS && f_E01_GAS))*/)
//#else
        if((EstadoEntradas!=NuevoEstadoEntradas) && (!f_HoraNoValida) && !f_AbrirReleBloqueoTeclado /*&& f_TiempoEspera*/)
//#endif
#endif
        
	{
		////////////////////////////////
		//0000 -- NC
		//0001 -- LIBRE         -->SABBAT
		//0010 -- ESTATICO H600
		//0011 -- TURBO H600
		//0100 -- HYDROCLEAN H600
		//0101 -- ECO1 H600
		//0110 -- ECO2 H600
		//0111 -- PIRO H600
		//1000 -- LIBRE
		//1001 -- LIBRE         -->SABBAT
		//1010 -- ESTATICO HK
		//1011 -- TURBO HK
		//1100 -- HYDROCLEAN HK
		//1101 -- ECO1 HK
		//1110 -- ECO2 HK
		//1111 -- PIRO HK
		 if(++TimerSeleccionFuncion>(200/BASE_TIEMPOS))
		 {     
#ifdef COMPILAR_PIZZAMASTER            
            if ((EstadoEntradas != NuevoEstadoEntradas) && ((EstadoEntradas == PIZZAMASTER_H600) || (EstadoEntradas == PIZZAMASTER_HK))&& /*(TemperaturaHorno < 90)&&*/(PasosPizzamaster!=4))
            {
                ResetControlPizzamasterX();
            }
            else
                if ((EstadoEntradas != NuevoEstadoEntradas) && ((EstadoEntradas == PIZZAMASTER_H600) || (EstadoEntradas == PIZZAMASTER_HK)))
                    f_PizzamasterPreInicio = 0;
#endif             
			//hay que apagar el pitido para que el mando haga caso
			if(!f_FinProgramacionDuracion && !f_FinProgramacionFin)
			{
#ifdef COMPILAR_PIROLISIS
            if ( ((EstadoEntradas==PIRO_HK)||(EstadoEntradas==PIRO_H600)) && ((f_PirolisisON) && (EstadoPirolisis==EstadoPirolisis_PIROLISIS_ON)) )
            {//Cuando el conmutador sale de pirolisis hay que cancelar la pirolisis y no iniciar ninguna otra función
                EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
                TimerPirolisis=0;
                f_FinPirolisis=1;
                f_PirolisisON=0;
                f_PirolisisCancelada=1;
            }
            else                 
#endif
                
#if (!defined(COMPILAR_GAS) && !defined(COMPILAR_GAS_ETRON))
				if(NuevoEstadoEntradas==HYDROCLEAN_HK)//HYDROCLEAN HK
				{
                  
#ifdef COMPILAR_CHEF
                if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                ResetControlChef();
#endif
                
#ifdef COMPILAR_PIZZAMASTER
    ResetLampX();
#endif
//#ifdef COMPILAR_PIROLISIS
//					if((f_PirolisisON) && (EstadoPirolisis==EstadoPirolisis_PIROLISIS_ON))
//					{
//						EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
//					    TimerPirolisis=0;
//						f_FinPirolisis=1;
//						f_PirolisisON=0;
//						f_PirolisisCancelada=1;
//					}
//					else
//#endif
					{
						f_PrimerCorte=0;
#ifndef COMPILAR_PIROLISIS
						EstadoEntradas=NuevoEstadoEntradas;
						TimerSeleccionFuncion=0;
#endif
						EstadoReloj=NuevoEstadoReloj=EstadoReloj_NORMAL;
						f_VisualizacionTiempoON=1;
						///////////////////////////////////////////
						TimerONHydroclean=(3*60)+30;
						TimerOFFHydroclean=(20*60);
						NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
						f_HydrocleanON=1;
#ifdef COMPILAR_PIROLISIS
						ResetPiro();
#endif
						IniBeepHydro();
						ResetFuncionECO();
					}
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
				}
				else if(NuevoEstadoEntradas==HYDROCLEAN_H600)//HYDROCLEAN H600
				{
                  
#ifdef COMPILAR_CHEF
                if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                ResetControlChef();
#endif
                
#ifdef COMPILAR_PIZZAMASTER
                    ResetLampX();
#endif
//#ifdef COMPILAR_PIROLISIS
//					if((f_PirolisisON) && (EstadoPirolisis==EstadoPirolisis_PIROLISIS_ON))
//					{
//						EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
//					    TimerPirolisis=0;
//						f_FinPirolisis=1;
//						f_PirolisisON=0;
//						f_PirolisisCancelada=1;
//					}
//					else
//#endif
					{
#ifndef COMPILAR_PIROLISIS
						EstadoEntradas=NuevoEstadoEntradas;
						TimerSeleccionFuncion=0;
#endif
						f_PrimerCorte=0;
						EstadoReloj=NuevoEstadoReloj=EstadoReloj_NORMAL;
						f_VisualizacionTiempoON=1;
						///////////////////////////////////////////
						TimerONHydroclean=(4*60);
						TimerOFFHydroclean=(20*60);
						NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
						f_HydrocleanON=1;
#ifdef COMPILAR_PIROLISIS
						ResetPiro();
#endif
						IniBeepHydro();
						ResetFuncionECO();
					}
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
				}
#endif
	//			else if(NuevoEstadoEntradas==HYDROCLEAN_H900)//HYDROCLEAN H900
	//			{
	//				TimerONHydroclean=(4*60);
	//				TimerOFFHydroclean=(20*60);
	//				NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
	//				f_HydrocleanON=1;
	//				IniBeepHydro();
	//			}
            
#ifdef COMPILAR_CHEF            
                else if ((NuevoEstadoEntradas==CHEF_H600 || NuevoEstadoEntradas==CHEF_HK ))
                {
                    ResetFuncionECO();
                    CambioFuncion();
                    EstadoEntradas = NuevoEstadoEntradas;
                    IniChef((EstadoEntradas==CHEF_HK));
                    NuevoEstadoReloj = EstadoReloj_CHEF;
                }
#endif       
            
#ifdef COMPILAR_PIROLISIS
				else if(NuevoEstadoEntradas==ESTATICO_HK)//ESTATICO HK
				{
					ResetFuncionECO();
					CambioFuncion();
				}
				else if(NuevoEstadoEntradas==ESTATICO_H600)//ESTATICO H600
				{
					ResetFuncionECO();
					CambioFuncion();
				}
#ifdef COMPILAR_CHEF            
                else if ((NuevoEstadoEntradas==CHEF_H600 || NuevoEstadoEntradas==CHEF_HK ))
                {
                    ResetFuncionECO();
                    CambioFuncion();
                    EstadoEntradas = NuevoEstadoEntradas;
                    IniChef((EstadoEntradas==CHEF_HK));
                    NuevoEstadoReloj = EstadoReloj_CHEF;
                }
#endif            
				else if((NuevoEstadoEntradas==TURBO_HK)||
                 (NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_HK))//TURBO HK
				{

                    #ifdef  COMPILAR_SABBAT

                    if (NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_HK)
                    {
                        CambioFuncion();
                    }
                    else
                    {
                        ResetFuncionECO();
                        CambioFuncion();
                        if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
                        else f_EditandoAviso=0;
                    }
                    #else
                        ResetFuncionECO();
                        CambioFuncion();
                        if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
                        else f_EditandoAviso=0;
                    #endif
				}
				else if((NuevoEstadoEntradas==TURBO_H600)||
                 (NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_H600))//TURBO H600
				{
                     #ifdef  COMPILAR_SABBAT
                     if (NuevoEstadoEntradas==SABBAT_DEFROST_O_CHEF_H600)
                     {
                        CambioFuncion();
                     }
                     else
                     {
                        ResetFuncionECO();
                        CambioFuncion();
                        if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
                        else f_EditandoAviso=0;
                     }

                    #else
					ResetFuncionECO();
					CambioFuncion();
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
                    #endif

				}
#endif
#if (!defined(COMPILAR_GAS) && !defined(COMPILAR_GAS_ETRON))
				else if(NuevoEstadoEntradas==ECO1_HK)//ECO1 HK
				{
#ifndef COMPILAR_PIROLISIS
					if(f_TermicoON)
					{
#endif
                      
#ifdef COMPILAR_CHEF
                    if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                    ResetControlChef();
#endif
                      
#if defined(COMPILAR_PIZZAMASTER)||defined(COMPILAR_HL)
					IniEco(NIVEL_ECO2);
#else
					IniEco(NIVEL_ECO1);
#endif
#ifndef COMPILAR_PIROLISIS
					EstadoEntradas=NuevoEstadoEntradas;
					TimerSeleccionFuncion=0;
					}
#endif
				}
#ifdef ECO2_HK
				else if(NuevoEstadoEntradas==ECO2_HK)//ECO2 HK
				{
#ifndef COMPILAR_PIROLISIS
					if(f_TermicoON)
					{
#endif
                      
#ifdef COMPILAR_CHEF
                    if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                    ResetControlChef();
#endif                     
					IniEco(NIVEL_ECO2);
#ifndef COMPILAR_PIROLISIS
					EstadoEntradas=NuevoEstadoEntradas;
					TimerSeleccionFuncion=0;
					}
#endif
				}
#endif
				else if(NuevoEstadoEntradas==ECO1_H600)//ECO1 H600 HS
				{
#ifndef COMPILAR_PIROLISIS
					if(f_TermicoON)
					{
#ifdef COMPILAR_CHEF
                    if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                    ResetControlChef();
#endif                      
#endif
					IniEco(NIVEL_ECO1);
#ifndef COMPILAR_PIROLISIS
					EstadoEntradas=NuevoEstadoEntradas;
					TimerSeleccionFuncion=0;
					}
#endif
				}
#ifdef ECO2_H600
				else if(NuevoEstadoEntradas==ECO2_H600)//ECO2 H600 HS
				{
#ifndef COMPILAR_PIROLISIS
					if(f_TermicoON)
					{
#ifdef COMPILAR_CHEF
                    if((EstadoChef == CHEF_COCINANDO)||(EstadoChef == CHEF_VOLTEAR)) ResetProgramacionX();
                    ResetControlChef();
#endif                      
#endif
					IniEco(NIVEL_ECO2);
#ifndef COMPILAR_PIROLISIS
					EstadoEntradas=NuevoEstadoEntradas;
					TimerSeleccionFuncion=0;
					}
#endif
				}
#endif
            
            
#ifdef COMPILAR_PIROLISIS
				else if(NuevoEstadoEntradas==PIRO_HK)//PIRO HK
				{
					NuevoEstadoReloj=EstadoReloj_PIROLISIS;
					f_PirolisisON=1;
                    f_CambioFuncion = 1;
					IniBeepPiro();
					ResetProgramacionX();
					ResetFuncionECO();
					ResetHydroclean();
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
				}
				else if(NuevoEstadoEntradas==PIRO_H600)//PIRO H600
				{
#ifdef COMPILAR_PIZZAMASTER
                    ResetLampX();
#endif                    
					NuevoEstadoReloj=EstadoReloj_PIROLISIS;
					f_PirolisisON=1;
                    f_CambioFuncion = 1;
					FuncionCocinado=FUNCION_PIRO_H600;
					IniBeepPiro();
					ResetProgramacionX();
					ResetFuncionECO();
					ResetHydroclean();
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
				}
#endif
				else
#endif
				{
/*#ifdef COMPILAR_GAS_ETRON                                  
                                  if ((NuevoEstadoEntradas!=PRE_GAS) && (NuevoEstadoEntradas!=HORNO_ON_GAS))
#endif  */                                  
					CambioFuncion();
					if(!f_Aviso && !f_Avisando)CancelarEdicionAvisador();
					else f_EditandoAviso=0;
#ifndef COMPILAR_PIROLISIS
					ResetFuncionECO();
                    EstadoEntradas=NuevoEstadoEntradas;
					TimerSeleccionFuncion=0;
#endif
				}
#ifdef COMPILAR_PIROLISIS
				EstadoEntradas=NuevoEstadoEntradas;
				TimerSeleccionFuncion=0;
#endif
			}
                                    
/*#ifdef COMPILAR_GAS_ETRON
            else if ((NuevoEstadoEntradas==PRE_GAS)||(NuevoEstadoEntradas==HORNO_ON_GAS)){
                if ((NuevoEstadoEntradas==PRE_GAS) && ((FuncionCocinado!=HORNO_ON_GAS) || (FuncionCocinado==HORNO_ON_GAS)&& f_E01_GAS))
                    CambioFuncion();

                if ((NuevoEstadoEntradas==HORNO_ON_GAS) && (FuncionCocinado==PRE_GAS) && !f_E01_GAS)
                    CambioFuncion();
            }
#endif*/      
			else if((NuevoEstadoEntradas==HORNO_OFF_H600)||(NuevoEstadoEntradas==HORNO_OFF_HK)
#ifdef COMPILAR_GAS
                           ||(NuevoEstadoEntradas==HORNO_OFF_GAS)||(NuevoEstadoEntradas!=ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS_ETRON
                           ||(NuevoEstadoEntradas==HORNO_OFF_GAS)||(NuevoEstadoEntradas!=ESTATICO_H600)||(NuevoEstadoEntradas!=PRE_GAS)||(NuevoEstadoEntradas!=HORNO_ON_GAS)
#endif
                                  )
			{
#ifdef COMPILAR_PIZZAMASTER
                ResetLampX();
#endif     
			}
		}
	}
#ifdef COMPILAR_ETNA
		if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)&&(!f_ProgramacionDuracion || !f_ProgramacionFin))
		{SetLED(ARO_DRCH_1);SetLED(ARO_DRCH_2);SetLED(ARO_IZD_1);SetLED(ARO_IZD_2);SetLED(LED_ETNA);}
#endif

#ifdef COMPILAR_SABBAT
    if((TimerDisplaySabbat>0 && (FuncionCocinado == SABBAT_DEFROST_O_CHEF_H600 || FuncionCocinado == SABBAT_DEFROST_O_CHEF_HK)) || (FuncionCocinado != SABBAT_DEFROST_O_CHEF_H600 &&  FuncionCocinado != SABBAT_DEFROST_O_CHEF_HK))
#endif

    if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
       &&(FuncionCocinado!=HORNO_OFF_GAS)&&(FuncionCocinado==ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS_ETRON
       &&(FuncionCocinado!=HORNO_OFF_GAS) /*&& (FuncionCocinado!=PRE_GAS)*/ && ((FuncionCocinado==ESTATICO_H600) || (FuncionCocinado==HORNO_ON_GAS && !f_E01_GAS) || (FuncionCocinado==PRE_GAS && !f_E01_GAS))
#endif
           
#ifdef COMPILAR_PIZZAMASTER
       &&!f_PizzaMasterCooldownON
#endif           
         &&(!f_ProgramacionDuracion || !f_ProgramacionFin)){SetLED(ARO_DRCH_1);SetLED(ARO_DRCH_2);SetLED(ARO_IZD_1);SetLED(ARO_IZD_2);}
    
	if(((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)
#if (defined(COMPILAR_GAS) || defined(COMPILAR_GAS_ETRON))
            ||(FuncionCocinado==HORNO_OFF_GAS))
#else
          ) && (f_ModoECO_ON)
#endif
             )

	{
		if(++TimerConmutadorOFF>(2000/BASE_TIEMPOS))
			ResetFuncionECO();
	}
	else
		TimerConmutadorOFF=0;

#ifdef COMPILAR_PIROLISIS
if((EstadoReloj!=EstadoReloj_FALLO) && BloqueoPuerta.Fallo) { 
        //GuardarFallo();
        ResetPiro();
        ResetProgramacionX();
        ResetFuncionECO();
        ResetHydroclean();
        NuevoEstadoReloj=EstadoReloj_FALLO;
        IniBeepAviso();
    }
    
if(EstadoReloj!=NuevoEstadoReloj)

    EstadoReloj=NuevoEstadoReloj;

#endif
#ifndef COMPILAR_PIROLISIS
		//MODO_ECO
	if(!f_TermicoON)//ha habido un corte de temperatura
	{
		if(f_ModoECO_ON)
		{
			if(TimerModoEco<(5*60))
			{
				if(++TimerTermicoOFF>(5000/BASE_TIEMPOS))
				ResetFuncionECO();
			}
			else if((TiempoECO_ON==0) && (TiempoECO_OFF==0))//se produce el primer corte del térmico de la funcion Eco.
			{
//			   if(NivelECO==0)
//			   {
//					if(TimerModoEco<(14*60))				{TiempoECO_ON=(26*60);TiempoECO_OFF=(20*60);}
//					else if((TimerModoEco>=(14*60))&&(TimerModoEco<(18*60))){TiempoECO_ON=(16*60);TiempoECO_OFF=(18*60);}
//					else if((TimerModoEco>=(18*60))&&(TimerModoEco<(25*60))){TiempoECO_ON=(10*60);TiempoECO_OFF=(16*60);}
//					else if(TimerModoEco>=(25*60))				{TiempoECO_ON=(16*60);TiempoECO_OFF=(10*60);}
//			   }
//			   else if(NivelECO==1)
//			   {
//					if(TimerModoEco<(13*60))				{TiempoECO_ON=(22*60);TiempoECO_OFF=(20*60);}
//					else if((TimerModoEco>=(13*60))&&(TimerModoEco<(15*60))){TiempoECO_ON=(20*60);TiempoECO_OFF=(20*60);}
//					else if((TimerModoEco>=(15*60))&&(TimerModoEco<(17*60))){TiempoECO_ON=(14*60);TiempoECO_OFF=(20*60);}
//					else if((TimerModoEco>=(17*60))&&(TimerModoEco<(19*60))){TiempoECO_ON=(11*60);TiempoECO_OFF=(20*60);}
//					else if((TimerModoEco>=(19*60))&&(TimerModoEco<(21*60))){TiempoECO_ON=(9*60) ;TiempoECO_OFF=(18*60);}
//					else if((TimerModoEco>=(21*60))&&(TimerModoEco<(25*60))){TiempoECO_ON=(8*60) ;TiempoECO_OFF=(18*60);}
//					else if(TimerModoEco>=(25*60))				{TiempoECO_ON=(18*60);TiempoECO_OFF=(10*60);}
//			   }
//ESTO NO SE USA EN MPZZ ESTO ES DE LOS NO PIRO
				if(NivelECO==NIVEL_ECO1)
				{
					if(TimerModoEco<(35*60)){TiempoECO_ON=(35*60)-TimerModoEco;}
					else					{TiempoECO_ON=0;		 			  }
					if(TimerModoEco<(9*60))								{TiempoECO_OFF=(10*60);}
					else if((TimerModoEco>=(9*60))&&(TimerModoEco<(12*60))){TiempoECO_OFF=(20*60);}
					else if((TimerModoEco>=(12*60))&&(TimerModoEco<(15*60))){TiempoECO_OFF=(16*60);}
					else if((TimerModoEco>=(15*60))&&(TimerModoEco<(21*60))){TiempoECO_OFF=(12*60);}
					else if(TimerModoEco>=(21*60))							{TiempoECO_OFF=(8*60);}

				}
				else
				{
					if(TimerModoEco<(35*60)){TiempoECO_ON=(35*60)-TimerModoEco;	}
					else					{TiempoECO_ON=0;						}
					if(TimerModoEco<(6*60))									{TiempoECO_OFF=(10*60);}
					else if((TimerModoEco>=( 6*60))&&(TimerModoEco<( 9*60))){TiempoECO_OFF=(20*60);}
					else if((TimerModoEco>=( 9*60))&&(TimerModoEco<(12*60))){TiempoECO_OFF=(15*60);}
					else if((TimerModoEco>=(12*60))&&(TimerModoEco<(15*60))){TiempoECO_OFF=(10*60);}
					else if(TimerModoEco>=(15*60))							{TiempoECO_OFF=(8*60);}
				}
			}
		}
	}
	else
		TimerTermicoOFF=0;
#endif
    
    
    static uint16_t PausaControl=2000/BASE_TIEMPOS;	
    if (PausaControl)
      PausaControl--;
    else
      switch(EstadoReloj)
	{
//////////////////////////////////////////////////////////////////////////////////////////////////////
		//RESET:En este estado con el reloj se pueden hacer 4 cosas
		//	-Poner en hora el reloj (pulsaciones tecla MAS o MENOS)
		//	-Activar la funcion demo (pulsacion simultánea durante mas de 1s de la TECLA_DEMO)
		//	-Activar la funcion de retardo de calentamiento (pulsación durante más de TECLA_RETARDO_REFRIGERACION)
		//	-Ver la versión de software (pulsacion simultánea durante 3s de la TECLA_VERSION).
#ifdef COMPILAR_PIROLISIS        
		case EstadoReloj_DESBLOQUEAR_PUERTA:
			if (EstadoDesbloqueoInicial())
				NuevoEstadoReloj=EstadoReloj_RESET;        
#endif
		case EstadoReloj_RESET:
#ifdef COMPILAR_PIROLISIS
			if (f_EsperaPasoPorOFF || BloqueoPuerta.Cerrado)
            {
				if((NuevoEstadoEntradas==HORNO_OFF_HK)||(NuevoEstadoEntradas==HORNO_OFF_H600)&&!DelayConmutador)//estamos en modo OFF o modo Piro y la puerta está desbloqueada
					f_EsperaPasoPorOFF=0;
                  Display_Espera();
                break;            
			}else{
#endif            
			if(Teclado==(TECLA_DEMO+TECLA_LARGA))//se activa/desactiva la funcion demo.
			{
				TimerVisualizacion=TIMEOUT_VISUALIZACION_SHO;
				f_VisualizacionDemo=1;
				f_ShowRoom=!f_ShowRoom;
			}
			//if(Teclado==(TECLA_RETARDO_REFRIGERACION+TECLA_LARGA))//activamos desactivamos la funcion de retardo
			//{													//de la refrigeracion. Se muestra rON/rOFF
			//	f_RetardoRefrigeracion=!f_RetardoRefrigeracion;
			//	TimerVisualizacion=TIMEOUT_VISUALIZACION_RETARDO;
			//	f_VisualizacionRefrigeracion=1;
			//	IniBeepOK();
			//}
			if(Teclado==TECLA_VERSION)//se muestra la versión de software
			{
				TimerVisualizacion=TIMEOUT_VISUALIZACION_VERSION;
				f_VisualizacionVersion=1;
			}
			if(Teclado==TECLA_TEST_OCULTO+TECLA_LARGA){NuevoEstadoReloj=EstadoReloj_TEST_OCULTO;TimerReloj=(10000/BASE_TIEMPOS);TimeResetMem=0;IniBeepTestOculto();}
#ifdef COMPILAR_PIROLISIS
			
//			else
//            {
//                SetLED(DISPLAY_MILES_G);
//                SetLED(DISPLAY_CENTENAS_G);
//                SetLED(DISPLAY_DECENAS_G);
//                SetLED(DISPLAY_UNIDADES_G);
//                SetLED(LED_dp1);
//                SetLED(LED_dp2);
//            }
			if((Teclado==TECLA_OK) && f_HoraNoValida){TimerTestRefrigeracion=(5000/BASE_TIEMPOS);}
        }
#endif
//			if(TimerEntradaModoTest)
//			{
//				TimerEntradaModoTest--;
//				if(TimerEntradaModoTest==0)
//				{
//				  UART2_DeInit();
//				  f_EnComprobador=0;
//				  GPIO_Init(GPIOD,GPIO_PIN_5,GPIO_MODE_IN_PU_NO_IT);
//				}
//			}
			//no falta break
//////////////////////////////////////////////////////////////////////////////////////////////////////
		case EstadoReloj_CAMBIO_HORA:
#ifdef COMPILAR_PIROLISIS
		 if(!f_EsperaPasoPorOFF)
         {
#endif
			if (Teclado==TECLA_MAS)
			{
				IncTiempoReloj(1);
				NuevoEstadoReloj=EstadoReloj_CAMBIO_HORA;
				TimerReloj=2000/BASE_TIEMPOS;
				TimeoutIntermitencia=(500/BASE_TIEMPOS);
				ResetPinesUART();
			}
			else if (Teclado==TECLA_MENOS)
			{
				DecTiempoReloj(1);
				NuevoEstadoReloj=EstadoReloj_CAMBIO_HORA;
				TimerReloj=2000/BASE_TIEMPOS;
				TimeoutIntermitencia=(500/BASE_TIEMPOS);
				ResetPinesUART();
			}
			else if (f_TimerReloj)
			{
				NuevoEstadoReloj=EstadoReloj_CAMBIO_MINUTOS;
				TimerReloj=0;
			}
			f_Punto=1;
			f_PuntoIntermitente=1;
			//if(f_DisplayIntermitente500ms && (TimeoutIntermitencia==0))
			if(TimeoutIntermitencia==0)
				DisplayHHMM(HoraActual,HORAS_INTERMITENTES);
			else if(TimeoutIntermitencia>0)
				DisplayHHMM(HoraActual,HORA_FIJA);

			//if((Teclado==TECLA_OK) && !f_HoraNoValida)
#ifdef COMPILAR_PIROLISIS
			if((Teclado==TECLA_OK)&&(EstadoReloj==EstadoReloj_CAMBIO_HORA))
#else
			if(Teclado==TECLA_OK)
#endif
			{
				NuevoEstadoReloj=EstadoReloj_CAMBIO_MINUTOS;
				TimerReloj=4000/BASE_TIEMPOS;
			}

			if ((EstadoReloj!=NuevoEstadoReloj)&&(NuevoEstadoReloj!=EstadoReloj_CAMBIO_HORA)&&(NuevoEstadoReloj!=EstadoReloj_TEST_OCULTO))
			{
				//f_HoraNoValida=0;
				IniBeepOK();
			}
#ifdef COMPILAR_PIROLISIS
			}
#endif
			break;
//////////////////////////////////////////////////////////////////////////////////////////////////////
	case EstadoReloj_CAMBIO_MINUTOS:
			if (Teclado==TECLA_MAS)
			{
				IncTiempoReloj(0);
				//NuevoEstadoReloj=EstadoReloj_CAMBIO_HORA;
				TimerReloj=2000/BASE_TIEMPOS;
				TimeoutIntermitencia=(500/BASE_TIEMPOS);
			}
			else if (Teclado==TECLA_MENOS)
			{
				DecTiempoReloj(0);
				//NuevoEstadoReloj=EstadoReloj_CAMBIO_HORA;
				TimerReloj=2000/BASE_TIEMPOS;
				TimeoutIntermitencia=(500/BASE_TIEMPOS);
			}
			else if (f_TimerReloj)
			{
				NuevoEstadoReloj=EstadoReloj_NORMAL;
				TimerReloj=0;
			}
			f_Punto=1;
			f_PuntoIntermitente=1;
			//if(f_DisplayIntermitente500ms && (TimeoutIntermitencia==0))
			if(TimeoutIntermitencia==0)
				DisplayHHMM(HoraActual,MINUTOS_INTERMITENTES);
			else if(TimeoutIntermitencia>0)
				DisplayHHMM(HoraActual,HORA_FIJA);

			//if((Teclado==TECLA_OK) && !f_HoraNoValida)
			if(Teclado==TECLA_OK)
				NuevoEstadoReloj=EstadoReloj_NORMAL;


			if ((EstadoReloj!=NuevoEstadoReloj)&&(NuevoEstadoReloj!=EstadoReloj_CAMBIO_HORA)&&(NuevoEstadoReloj!=EstadoReloj_TEST_OCULTO))
			{
				//RELE_PRINCIPAL_ON;
				f_HoraNoValida=0;
				IniBeepOK();
			}
			break;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
		case EstadoReloj_NORMAL://Horno en reposo mostrando la hora
                  
#ifdef COMPILAR_GAS_ETRON
                if((FuncionCocinado==PRE_GAS && f_E01_GAS) || ((NuevoEstadoEntradas==HORNO_ON_GAS) && (f_E01_GAS)) ){
                                     
                    if (f_E01_GAS && !f_E01_GAS_Blink){   //Display con mensaje fijo
                      DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_E);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,CARACTER_0);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,CARACTER_1);
                    } else if ((f_E01_GAS_Blink) && (f_DisplayIntermitente1s)){   //Display con Parpadeo 
                      DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_E);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS,CARACTER_GUION_BAJO);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,CARACTER_0);
                      DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES,CARACTER_1);
                    }

                    if((Teclado==TECLA_OK) && (f_E01_GAS_Blink)){
                      f_E01_GAS = 0;
                      f_E01_GAS_Blink = 0;
                      TimerSignal_P4 = E01_TIMEUOT;
                      IniBeepCorto();
                    }

                    break;
               
                } else  
           #endif                            
                { 
          
                if(f_Aviso)//si hay tiempo de aviso se muestra siempre el aviso	restante
                {

				if(TiempoAviso<10)
				{
					char2BCD(SegundosAviso);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
					char2BCD(TiempoAviso);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_GUION_BAJO);
					DisplayDigito7Segmentos(DISPLAY_MILES,unidades);
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                        if((TiempoAviso>0)&&(SegundosAviso>0)) f_Punto=0;
                                        else {f_Punto=1;f_PuntoIntermitente=1;}
#else
                                        f_Punto=0;
#endif
				}
				else
				{
					f_PuntoIntermitente=1;
					DisplayHHMM(TiempoAviso,HORA_FIJA);
					f_PuntoIntermitente=0;
				}


				if(f_DisplayIntermitente1s)
					SetLED(LED_AVISADOR);
				if(
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                   (!f_chef)&&
#endif
                                   f_ProgramacionDuracion)
					SetLED(LED_DURACION);
				if(f_ProgramacionFin)
					SetLED(LED_HORA_FIN);
			}
			else if((f_ProgramacionDuracion || f_ProgramacionFin) /*&& (FuncionCocinado==HORNO_ON_GAS || FuncionCocinado==ESTATICO_H600)*/)//si no hay aviso y hay duracion se muestra la duracion restante
			{
				if(f_ProgramacionFin && f_ProgramacionDuracion && ((MinutosRetardoCocinado>0) || (SegundosRetardoCocinado>0)))//si hay hora fin seleccionada se muestra la hora hasta que empiece el cocinado
				{					 																						//una vez empezado el cocinado se muestra la duracion restante
					 DisplayHHMM(HoraActual,HORA_FIJA);
#ifdef COMPILAR_CHEF
                    if(!f_chef)
#endif                     
					 SetLED(LED_DURACION);
					 SetLED(LED_HORA_FIN);
				}
				else if(f_ProgramacionDuracion)
				{
					if (MinutosTotalCocinado<10)
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                        {
#endif
						DisplayH_MM(MinutosTotalCocinado,SegundosTotalCocinado);
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                                if ((MinutosTotalCocinado == 0) && (SegundosTotalCocinado == 0))
                                                {
#ifdef COMPILAR_OLD_CHEF                                                  
                                                    f_BeepAviso = 1;
                                                    f_Recetas = 1;
                                                    PasosChef = 5;
                                                    f_CocinadoChef = 0;
                                                    if (FuncionCocinado==TURBO_H600) NuevoEstadoEntradas=SABBAT_DEFROST_O_CHEF_H600;
                                                    else if (FuncionCocinado==TURBO_HK) NuevoEstadoEntradas=SABBAT_DEFROST_O_CHEF_HK;
                                                    CambioFuncion();
#endif                                              
                                                    
                                                }
                                        }
#endif
					else
						DisplayHHMM(MinutosTotalCocinado,HORA_FIJA);
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                        if (!f_chef)
                                        {
#endif
					if(f_DisplayIntermitente1s)
						SetLED(LED_DURACION);
#if defined(COMPILAR_OLD_CHEF) || defined(COMPILAR_CHEF)
                                        }
#endif
#ifdef COMPILAR_OLD_CHEF
                                        else
                                        {
                                            if (TablaRecetas[ProgramaPeso].Turn)
                                            {
                                                if (MinutosTotalCocinado == PorcentajeTurn)
                                                {
                                                    NotificacionVolteo();
                                                    f_BeepAviso = 1;
                                                    if (Teclado == TECLA_OK)
                                                    {
                                                        FinBeepAviso();
                                                        PorcentajeTurn = 1000;
                                                    }
                                                }
                                            }
                                        }
#endif
				}
				else if(f_ProgramacionFin)
				{
					f_Punto=1;
					f_PuntoIntermitente=1;
					DisplayHHMM(HoraActual,HORA_FIJA);
					if(f_DisplayIntermitente1s)
						SetLED(LED_HORA_FIN);
				}
			}
			else
			{
				f_Punto=1;
				f_PuntoIntermitente=1;
#ifdef COMPILAR_PIROLISIS
				if(((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==TURBO_HK)||
                (FuncionCocinado==SABBAT_DEFROST_O_CHEF_HK)||(FuncionCocinado==TURBO_H600)||(FuncionCocinado==SABBAT_DEFROST_O_CHEF_H600)||
				(FuncionCocinado==ECO1_H600)||(FuncionCocinado==ECO1_HK)NO_MPZZ(||(FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO2_HK))) && f_VisualizacionTiempoON)

#else
                if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS_ETRON
                   &&(FuncionCocinado!=HORNO_OFF_GAS)&&((FuncionCocinado==ESTATICO_H600) || (FuncionCocinado==HORNO_ON_GAS)) || (FuncionCocinado==PRE_GAS)
#else
                   
    #ifdef COMPILAR_GAS
                   &&(FuncionCocinado!=HORNO_OFF_GAS)&&(FuncionCocinado==ESTATICO_H600)
    #else
                       &&(FuncionCocinado!=HYDROCLEAN_H600)&&(FuncionCocinado!=HYDROCLEAN_HK)
    #endif
#endif                           
                         && f_VisualizacionTiempoON && !f_FinProgramacionDuracion && !f_FinProgramacionFin)
#endif
				{
					if((TimerContadorTiempoON/60)<10)
                    {
                        DisplayH_MM(TimerContadorTiempoON/60,TimerContadorTiempoON%60);
                    }
					else{DisplayHHMM(TimerContadorTiempoON/60,HORA_FIJA);}
				}
				else
#ifdef COMPILAR_OLD_CHEF
                {
#endif
					DisplayHHMM(HoraActual,HORA_FIJA);
#ifdef COMPILAR_OLD_CHEF

                    ClrLED(LED_CHEF);
                }
#endif

#ifndef COMPILAR_PIROLISIS
				if(Teclado==TECLA_OK)
					TimerTestRefrigeracion=(5000/BASE_TIEMPOS);
#endif
			}

			if(f_FinProgramacionDuracion)
			{
				if(f_DisplayIntermitente500ms)
					SetLED(LED_DURACION);
			}
			if(f_FinProgramacionFin)
			{
				if(f_DisplayIntermitente500ms)
					SetLED(LED_HORA_FIN);
			}
			if(f_Avisando)
			{
				if(f_DisplayIntermitente500ms)
					SetLED(LED_AVISADOR);
			}

			if((Teclado==TECLA_MAS) || (Teclado==TECLA_MENOS))
			{
				NuevoEstadoReloj=EstadoReloj_SELECCION_FUNCION;
				TimerReloj=(4000/BASE_TIEMPOS);
				IniBeepCorto();
			}


#ifdef COMPILAR_PIROLISIS
#ifndef COMPILAR_OLD_CHEF
			if((Teclado==TECLA_OK)&&(TemperaturaConsignaHorno>=50)&&(FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)&&
            (FuncionCocinado!=SABBAT_DEFROST_O_CHEF_H600)&&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_HK) SOLO_MPZZ(&& (FuncionCocinado!=PIZZAMASTER_H600) && (FuncionCocinado!=PIZZAMASTER_HK)))
			{
				f_VisualizacionTemperatura=1;TimerVisualizacion=TIMEOUT_VISUALIZACION_TEMPERATURA;
				IniBeepCorto();
			}
#endif
#endif

#ifndef COMPILAR_PIROLISIS
#ifndef COMPILAR_GAS_ETRON ///agregado
       
			if(Teclado==TECLA_OK)
			{
				f_VisualizacionTiempoON=!f_VisualizacionTiempoON;
				IniBeepCorto();
			}
#endif //agregado                
#endif
#ifdef COMPILAR_OLD_CHEF
                if (f_VisualizacionChef)
                {
                    f_VisualizacionChef = 0;
                    PasosChef = 1;
                    TimerIntermitenciaChef = 0;
                }
                if (f_chef) {SetLED(LED_CHEF); f_CocinadoChef = 1;}
#endif
#ifdef COMPILAR_CHEF                
                if (f_chef) {SetLED(LED_CHEF);}
#endif                
                }             
	break;
 
                

           
///////////////////////////////////////////////////////////////////////////////////////////////////////////
	case EstadoReloj_SELECCION_FUNCION:
#ifdef COMPILAR_PIROLISIS
		//Esto se pone porque la función 4 del reloj, que es la de bloqueo de puerta manual solo debe estar activa cuando el mando de funciones
			//esta en la posición de off. De esta manera si se deja seleccionada la función 4 del reloj y el mando de cocinados está en otra función
			//se pasa a la función 0 para evitar que el bloqueo de puerta esté activo en funciones de cocinado.
			if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)&&(FuncionReloj==4)){FuncionReloj=0;}
#endif
			if(Teclado==TECLA_MAS)
			{	
#ifdef COMPILAR_PIROLISIS				
				if(f_HydrocleanON || f_FinHydroClean || f_PirolisisON || f_FinPirolisis SOLO_MPZZ(|| f_PizzamasterON)){FuncionReloj=FUNCION_AVISADOR;}
#else
				if(f_HydrocleanON || f_FinHydroClean){FuncionReloj=FUNCION_AVISADOR;}
#endif
				else
#ifdef COMPILAR_CHEF
                    if ((FuncionCocinado == CHEF_H600) || (FuncionCocinado == CHEF_HK))
                    {
                        FuncionReloj = FUNCION_AVISADOR;
                    }
                    else
#endif
				{
#ifdef COMPILAR_PIROLISIS
					if((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK))
					{
						if(FuncionReloj<4)FuncionReloj++;
						else			  FuncionReloj=0;
					}
					else
					{
#ifdef COMPILAR_OLD_CHEF
                                                if(f_chef)
                                                {
                                                    if(FuncionReloj<3)FuncionReloj+=3;
                                                    else		  FuncionReloj=0;
                                                }
                                                else
                                                {
                                                    if(FuncionReloj<3)FuncionReloj++;
                                                    else		  FuncionReloj=0;
                                                }
#else
						if(FuncionReloj<3)FuncionReloj++;
						else			  FuncionReloj=0;
#endif
					}
#else
#ifdef COMPILAR_GAS
                                        if(FuncionReloj<3)
						FuncionReloj+=3;
					else
						FuncionReloj=0;
#else
					if(FuncionReloj<3)
						FuncionReloj++;
					else
						FuncionReloj=0;
#endif
#endif
				}
				TimerReloj=(4000/BASE_TIEMPOS);
				IniBeepCorto();
			}
			if(Teclado==TECLA_MENOS)
			{
#ifdef COMPILAR_PIROLISIS				
				if(f_HydrocleanON || f_FinHydroClean || f_PirolisisON || f_FinPirolisis SOLO_MPZZ(|| f_PizzamasterON)){FuncionReloj=FUNCION_AVISADOR;}
#else
				if(f_HydrocleanON || f_FinHydroClean){FuncionReloj=FUNCION_AVISADOR;}
#endif
				else
#ifdef COMPILAR_CHEF
                if ((FuncionCocinado == CHEF_H600) || (FuncionCocinado == CHEF_HK))
                {
                    FuncionReloj = FUNCION_AVISADOR;
                }
                else
#endif                  
				{
#ifdef COMPILAR_PIROLISIS
					if((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK))
					{
						if(FuncionReloj>0)FuncionReloj--;
						else			  FuncionReloj=4;
					}
					else
					{
#ifdef COMPILAR_OLD_CHEF
                                                if(f_chef)
                                                {
                                                    if(FuncionReloj>0)FuncionReloj-=3;
                                                    else		  FuncionReloj=3;
                                                }
                                                else
                                                {
                                                    if(FuncionReloj>0)FuncionReloj--;
                                                    else		  FuncionReloj=3;
                                                }
#else
						if(FuncionReloj>0)FuncionReloj--;
						else			  FuncionReloj=3;
#endif
					}
#else
#ifdef COMPILAR_GAS
                                        if(FuncionReloj>0)
						FuncionReloj-=3;
					else
						FuncionReloj=3;
#else
					if(FuncionReloj>0)
						FuncionReloj--;
					else
						FuncionReloj=3;
#endif
#endif
				}
				TimerReloj=(4000/BASE_TIEMPOS);
				IniBeepCorto();
			}
#ifdef COMPILAR_PIROLISIS
			//PIROLISIS
			if(f_PirolisisON)//cuando esta seleccionada la pirolisis solo se puede elegir la funcion avisador
			{
				FuncionReloj=0;
				SetLED(LED_PIROLISIS);
			}
#endif
			if(Teclado==TECLA_OK)
			{
				TimerReloj=(4000/BASE_TIEMPOS);
				if (FuncionReloj==FUNCION_AVISADOR)		NuevoEstadoReloj=EstadoReloj_AVISADOR;
				if (FuncionReloj==FUNCION_DURACION)		NuevoEstadoReloj=EstadoReloj_PROGRAMACION_DURACION;
				if (FuncionReloj==FUNCION_HORA_FIN)		NuevoEstadoReloj=EstadoReloj_PROGRAMACION_FIN;
				if (FuncionReloj==FUNCION_CAMBIO_HORA)	NuevoEstadoReloj=EstadoReloj_CAMBIO_HORA;

#ifdef COMPILAR_PIROLISIS                
                if (FuncionReloj==FUNCION_BLOQUEO)
                {
                    if(BloqueoPuerta.Cerrado){DesbloquearPuerta();}
                    else				 	 {BloquearPuerta();}
                }
#endif                
				IniBeepCorto();
			}
			if(f_DisplayIntermitente500ms)
			{
				if (FuncionReloj==FUNCION_AVISADOR)	SetLED(LED_AVISADOR);
				if (FuncionReloj==FUNCION_DURACION)	SetLED(LED_DURACION);
				if (FuncionReloj==FUNCION_HORA_FIN)	SetLED(LED_HORA_FIN);
			}
#ifdef COMPILAR_PIROLISIS
			if(FuncionReloj==FUNCION_BLOQUEO)
			{
				DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
				DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_o);
				if(!BloqueoPuerta.Cerrado)
				{
					if(f_DisplayIntermitente500ms){SetLED(LED_BLOQUEO);}
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_F);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_F);
				}
				else
				{
					SetLED(LED_BLOQUEO);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_n);
				}
			}            
            else
#endif
			if (FuncionReloj==FUNCION_CAMBIO_HORA)


			{
				if(f_DisplayIntermitente500ms)
				//if(FuncionCocinado==HORNO_OFF)
					DisplayHHMM(HoraActual,HORA_FIJA);
				//else
				//	DisplayHHMM(TimerContadorTiempoON/60,HORA_FIJA);
			}
			else
			{
				f_Punto=1;
#ifdef COMPILAR_PIROLISIS
				if(f_PirolisisON==1)
					DisplayHHMM(TimerPirolisis/60,HORA_FIJA);
				else
#endif
					DisplayHHMM(HoraActual,HORA_FIJA);
			}

			if(f_TimerReloj)
			{
				if(f_HydrocleanON || f_FinHydroClean)
					NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
#ifdef COMPILAR_PIROLISIS
				else if(f_PirolisisON || f_FinPirolisis)
					NuevoEstadoReloj=EstadoReloj_PIROLISIS;
#endif
#ifdef COMPILAR_PIZZAMASTER
				else if(f_PizzamasterON)
					NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;
#endif                
				else
	  				NuevoEstadoReloj=EstadoReloj_NORMAL;
			}
#if (defined (COMPILAR_OLD_CHEF) || defined (COMPILAR_CHEF))
                        if(f_chef)
                        {
                            SetLED(LED_CHEF);
                        }
#endif

#ifdef COMPILAR_PIZZAMASTER
    if (f_PizzamasterON && !TimerPizzamaster)
    {
        NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;
        StopPizzamasterCocinado();
    }            
#endif
	break;	
///////////////////////////////////////////////////////////////////////////////////////////////////////////
		case EstadoReloj_PROGRAMACION_DURACION:
               //   if((FuncionCocinado==ESTATICO_H600)|| (FuncionCocinado==HORNO_ON_GAS)){
			DisplayDuracion();
			if(f_DisplayIntermitente500ms)
				SetLED(LED_DURACION);
			if (TimerReloj>0)
			{
				if (Teclado==TECLA_MAS)
				{
					IncProgramacionDuracion();
					TimerReloj=2000/BASE_TIEMPOS;
				}
				else if (Teclado==TECLA_MENOS)
				{
					DecProgramacionDuracion();
					TimerReloj=2000/BASE_TIEMPOS;
		        }
				else if(Teclado==TECLA_OK)
				{
					NuevoEstadoReloj=EstadoReloj_NORMAL;
					TimerReloj=0;
				}
			}
			else
					NuevoEstadoReloj=EstadoReloj_NORMAL;

			if(f_Aviso)
				SetLED(LED_AVISADOR);
			if(f_ProgramacionFin)
				SetLED(LED_HORA_FIN);

			if ((f_TimerReloj)||(EstadoReloj!=NuevoEstadoReloj))
			{
				if (f_EditandoProgramacion)
				{
					FinEdicionProgramacionDuracion();
					IniBeepOK();
				}
				if(f_TimerReloj)
					EstadoReloj=EstadoReloj_NORMAL;
			}
       // }
			break;
        
///////////////////////////////////////////////////////////////////////////////////////////////////////////
		case EstadoReloj_PROGRAMACION_FIN:

			f_PuntoIntermitente=0;
			if (TimerReloj>0)
			{
				if (Teclado==TECLA_MAS)
				{
					IncProgramacionFin();
					TimerReloj=2000/BASE_TIEMPOS;
				}
				else if (Teclado==TECLA_MENOS)
				{
					DecProgramacionFin();
					TimerReloj=2000/BASE_TIEMPOS;
		        }
				else if (Teclado==TECLA_OK)
				{
					NuevoEstadoReloj=EstadoReloj_NORMAL;
					TimerReloj=0;
				}

			}
			else
				NuevoEstadoReloj=EstadoReloj_NORMAL;

			DisplayProgramacionFin();
			if(f_DisplayIntermitente500ms)
				SetLED(LED_HORA_FIN);
			if(f_Aviso)
				SetLED(LED_AVISADOR);

			if ((f_TimerReloj) || (EstadoReloj!=NuevoEstadoReloj))
			{
			    if (f_EditandoProgramacion)
					FinEdicionProgramacionFin();
				if(f_TimerReloj)
					EstadoReloj=EstadoReloj_NORMAL;
			}
	  	break;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
		case EstadoReloj_AVISADOR:
			f_PuntoIntermitente=0;
			f_Punto=1;
			DisplayAviso(TiempoAviso);

			if (TimerReloj>0)
			{
				if (Teclado==TECLA_MAS)
				{
					IncTiempoAviso();
					TimerReloj=2000/BASE_TIEMPOS;
				}
				else if (Teclado==TECLA_MENOS)
				{
					DecTiempoAviso();
					TimerReloj=2000/BASE_TIEMPOS;
                                }
				else if (Teclado==TECLA_OK)
				{
#ifdef COMPILAR_PIROLISIS
					//PIROLISIS
					if(f_PirolisisON || f_FinPirolisis)
						NuevoEstadoReloj=EstadoReloj_PIROLISIS;
#endif                       
					//HYDROCLEAN
					if(f_HydrocleanON || f_FinHydroClean)
						NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;               
#ifdef COMPILAR_PIZZAMASTER
                    else if(f_PizzamasterON)
						NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;
#endif                      
					else
						NuevoEstadoReloj=EstadoReloj_NORMAL;
					TimerReloj=0;
					IniBeepCorto();
				}
			}
			else
			{
#ifdef COMPILAR_PIROLISIS
				//PIROLISIS
			    if(f_PirolisisON || f_FinPirolisis)
#endif
				//HYDROCLEAN
			   	if(f_HydrocleanON || f_FinHydroClean)
			   		NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
				else

						NuevoEstadoReloj=EstadoReloj_NORMAL;
			}

			if(f_DisplayIntermitente500ms)
				SetLED(LED_AVISADOR);
#ifdef COMPILAR_PIROLISIS
			//PIROLISIS
			if(f_PirolisisON)
				SetLED(LED_PIROLISIS);
#endif
                        if(
#ifdef COMPILAR_OLD_CHEF
                           (!f_chef) &&
#endif
                           f_ProgramacionDuracion)
				SetLED(LED_DURACION);
			if(f_ProgramacionFin)
				SetLED(LED_HORA_FIN);

			if ((f_TimerReloj)||(EstadoReloj!=NuevoEstadoReloj))
			{
				if (f_EditandoAviso)
				{
					f_EditandoAviso=0;
					if (TiempoAviso>0)
					{
						f_Aviso=1;
						IniBeepOK();
					}
					else
					{
						ResetAvisadorX();
					}
				}
				//if(f_TimerReloj)
				{
#ifdef COMPILAR_PIROLISIS
					//PIROLISIS
					if(f_PirolisisON)
						NuevoEstadoReloj=EstadoReloj_PIROLISIS;
#ifdef COMPILAR_PIZZAMASTER
                    else if(f_PizzamasterON)
						NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;
#endif                    
 					else if(f_HydrocleanON || f_FinHydroClean)
                        NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;
					else
						NuevoEstadoReloj=EstadoReloj_NORMAL;
#else
					if(f_HydrocleanON || f_FinHydroClean)
                        NuevoEstadoReloj=EstadoReloj_HYDROCLEAN;                     
					else
					  	NuevoEstadoReloj=EstadoReloj_NORMAL;
#endif

				}
			}
#if (defined (COMPILAR_OLD_CHEF) || defined (COMPILAR_CHEF))
                        if(f_chef)
                        {
                            SetLED(LED_CHEF);
                        }
#endif
            
#ifdef COMPILAR_PIZZAMASTER
    if (f_PizzamasterON && !TimerPizzamaster)
    {
        NuevoEstadoReloj=EstadoReloj_PIZZAMASTER;
        StopPizzamasterCocinado();
    }            
#endif            
		break;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef COMPILAR_PIROLISIS
		//PIROLISIS
		case EstadoReloj_PIROLISIS:
			switch(EstadoPirolisis)
			{
				//se muestra la duración del programa P2 y están intermitentes los leds de piro y P2
				case EstadoPirolisis_ESPERA_PROGRAMA:
					if(f_DisplayIntermitente500ms || f_Aviso || f_Avisando){SetLED(LED_PIROLISIS);}
					if(++TimerVisualizacionPirolisis>(6000/BASE_TIEMPOS))TimerVisualizacionPirolisis=0;
					if(TimerVisualizacionPirolisis<(3000/BASE_TIEMPOS))
					{
						if(f_DisplayIntermitente500ms)
						{
							DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
							DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_P);
							if(ProgramaPiro==1){DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_1);}
							if(ProgramaPiro==2){DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_2);}
							if(ProgramaPiro==3){DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_3);}
							DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_ESPACIO);
						}
					}
					else
					{
						f_Punto=1;
						f_PuntoIntermitente=0;
						if(f_DisplayIntermitente500ms)
						{
							if(ProgramaPiro==1)DisplayHHMM(60,HORA_FIJA);
							if(ProgramaPiro==2)DisplayHHMM(90,HORA_FIJA);
							if(ProgramaPiro==3)DisplayHHMM(120,HORA_FIJA);
						}
					}
					if(Teclado==TECLA_MAS)
					{
						TimerVisualizacionPirolisis=0;
						if(ProgramaPiro<3)ProgramaPiro++;
						else ProgramaPiro=1;
					}
					if(Teclado==TECLA_MENOS)
					{
						TimerVisualizacionPirolisis=0;
						if(ProgramaPiro>1)ProgramaPiro--;
						else ProgramaPiro=3;
					}
					if(Teclado==TECLA_OK)
					{
						IniBeepOK();
						if(ProgramaPiro==1)TimerPirolisis=60*60;
						if(ProgramaPiro==2)TimerPirolisis=90*60;
						if(ProgramaPiro==3)TimerPirolisis=120*60;
						//f_ProgramacionDuracion=1;
						EstadoPirolisis=EstadoPirolisis_PIROLISIS_ON;
                        BloquearPuerta();                        
					}
				if(f_Aviso)
					SetLED(LED_AVISADOR);
				if(f_Avisando)
				{
					if(f_DisplayIntermitente500ms)
						SetLED(LED_AVISADOR);
				}
				break;
				case EstadoPirolisis_PIROLISIS_ON:
					SetLED(LED_PIROLISIS);

					if((Teclado==TECLA_MAS)||(Teclado==TECLA_MENOS)){IniBeepCorto();TimerReloj=4000/BASE_TIEMPOS;NuevoEstadoReloj=EstadoReloj_SELECCION_FUNCION;}
					if(f_Aviso)
					{
						if (TiempoAviso<10)
						{
							char2BCD(SegundosAviso);
							DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
							DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
							char2BCD(TiempoAviso);
							DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_GUION_BAJO);
							DisplayDigito7Segmentos(DISPLAY_MILES,unidades);
							f_Punto=0;
						}
						else
						{
							f_PuntoIntermitente=1;
							DisplayHHMM(TiempoAviso,HORA_FIJA);
							f_PuntoIntermitente=0;
						}
						if(f_DisplayIntermitente1s)
							SetLED(LED_AVISADOR);
					}
					else{Display_HMM_Piro(TimerPirolisis);}

					if(f_Avisando)
					{
						if(f_DisplayIntermitente500ms)
							SetLED(LED_AVISADOR);
					}
                    
                    TimerForzarDesbloqueoPuerta = TIEMPO_DESBLOQUEAR_PUERTA;
				break;
				case EstadoPirolisis_ESPERA_DESBLOQUEO:
					//se muestra la hora cuando ha terminado una pirólisis por tiempo, ha sonado el pitido de fin y el usuario a pulsado alguna tecla.
				  	f_Punto=1;
					if(!f_PirolisisON && !f_PirolisisCancelada)DisplayHHMM(HoraActual,HORA_FIJA);
					else 			  						   Display_HMM_Piro(0);
					SetLED(LED_PIROLISIS);
					if(((TemperaturaHorno<250)||!TimerForzarDesbloqueoPuerta)&&((((NuevoEstadoEntradas==HORNO_OFF_H600)||(NuevoEstadoEntradas==HORNO_OFF_HK)||(NuevoEstadoEntradas==PIRO_H600)||(NuevoEstadoEntradas==PIRO_HK))&&!f_PirolisisCancelada)||
					(((NuevoEstadoEntradas==HORNO_OFF_H600)||(NuevoEstadoEntradas==HORNO_OFF_HK))&&f_PirolisisCancelada)))
					{
						if(!BloqueoPuerta.Cerrado)
						{
							EstadoPirolisis=EstadoPirolisis_ESPERA_RESET_PIRO;
							//ResetPiro();
							//EstadoReloj=NuevoEstadoReloj=EstadoReloj_NORMAL;
							//TemperaturaConsignaHornoAnterior=TemperaturaConsignaHorno=LeeTemperaturaConsigna();
						}else
							DesbloquearPuerta();                        
					}
					if((f_Aviso && f_DisplayIntermitente1s) || (f_Avisando && f_DisplayIntermitente500ms))SetLED(LED_AVISADOR);
				break;
				case EstadoPirolisis_ESPERA_RESET_PIRO:
					if(!f_PirolisisCancelada)
					{
						DisplayHHMM(HoraActual,HORA_FIJA);
						SetLED(LED_PIROLISIS);
						if(f_Aviso || (f_Avisando && f_DisplayIntermitente500ms))SetLED(LED_AVISADOR);
					}
					else					 {ResetPiro();NuevoEstadoReloj=EstadoReloj_NORMAL;}
				break;
			}
		break;
#endif
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//HYDROCLEAN
		case EstadoReloj_HYDROCLEAN:
			f_Punto=1;
		  	//cuando ha terminado el beep del hydroclean y hay un aviso puesto se pasa a mostrar el tiempo restante de aviso
		  	if(!f_BeepHydro && f_Aviso)
			{
			  if (TiempoAviso<10)
				{
					char2BCD(SegundosAviso);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
					char2BCD(TiempoAviso);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_GUION_BAJO);
					DisplayDigito7Segmentos(DISPLAY_MILES,unidades);
					f_Punto=0;
				}
				else
				{
					f_PuntoIntermitente=1;
					DisplayHHMM(TiempoAviso,HORA_FIJA);
					f_PuntoIntermitente=0;
				}

			}
		  	else if((TimerONHydroclean+TimerOFFHydroclean)>9)
				DisplayHHMM(TimerONHydroclean+TimerOFFHydroclean,HORA_FIJA);
			else if((TimerONHydroclean+TimerOFFHydroclean)>0)
				DisplayH_MM(((TimerONHydroclean+TimerOFFHydroclean)/60),((TimerONHydroclean+TimerOFFHydroclean)%60));

			if((TimerONHydroclean==0)&&(TimerOFFHydroclean>0))f_Hydro_OFF=1;

			if((TimerOFFHydroclean==0) && (!f_FinHydroClean))
			{
				f_Hydro_OFF=0;
				f_FinHydroClean=1;
				IniBeepAviso();
				if(LeerDatoEEPROM(CICLOS_HYDROCLEAN)<999)IncrementoDatoEEPROM(CICLOS_HYDROCLEAN);
			}

			if((f_Aviso && f_BeepHydro)||(f_Aviso && f_DisplayIntermitente1s))
				SetLED(LED_AVISADOR);
			if(f_Avisando)
			{
				if(f_DisplayIntermitente500ms)
					SetLED(LED_AVISADOR);
			}

			if((Teclado==TECLA_MAS)||(Teclado==TECLA_MENOS))
			{
				NuevoEstadoReloj=EstadoReloj_AVISADOR;
				TimerReloj=(4000/BASE_TIEMPOS);
				IniBeepCorto();
			}
			if(!f_FinHydroClean)
			{
				if(f_Aviso)
				{
				  if(!f_BeepHydro)			 {SetLED(LED_HYDROCLEAN);}
				  else if(f_DisplayIntermitente1s){SetLED(LED_HYDROCLEAN);}
				}
				else
				{
			  		if(f_DisplayIntermitente1s)
						SetLED(LED_HYDROCLEAN);
				}

			}
			else
			{
				if(f_DisplayIntermitente500ms)
				{
					SetLED(LED_HYDROCLEAN);
					if(!f_Aviso)
						DisplayHHMM(TimerONHydroclean+TimerOFFHydroclean,HORA_FIJA);
				}
			}
		break;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
////NEW CHEF////
#ifdef COMPILAR_CHEF
    case EstadoReloj_CHEF:
        FuncionReloj = 0;
        switch (EstadoChef)
        {
        case CHEF_INI:
            SetLED(LED_CHEF);
            DisplayChef();
            break;
        case CHEF_RECETA:
            SetLED(LED_CHEF);
            SeleccionarProgramaChef(Teclado);
            break;
        case CHEF_PESO:
            SetLED(LED_CHEF);
            SetLED(LED_PESO);
            SeleccionarPesoChef(Teclado);
            break;
        case CHEF_TEMPERATURA:
            SetLED(LED_CHEF);
            SetLED(LED_TEMP_CHEF);
            SeleccionarTemperaturaChef(Teclado);
            break;
        case CHEF_PRECALENTANDO:
            SetLED(LED_CHEF);
            SetLED(LED_CALENTAMIENTO);
            PrecalentamientoChef();
            break;
        case CHEF_COCINANDO:
            EstadoReloj=NuevoEstadoReloj=EstadoReloj_NORMAL;
            break;
        case CHEF_VOLTEAR:
//            if(f_DisplayIntermitente1s)
//                SetLED(LED_DURACION);
            NotificacionVolteo();
            break;
        case CHEF_FIN:
            SetLED(LED_CHEF);
            FinCocinadoChef();
            break;
        case CHEF_STANDBY:
            StandbyChef();
            break;
        case CHEF_OFF:
            break;
        default:
            IniChef((EstadoEntradas==CHEF_HK));
            break;
        }
        ValidacionesChef(&Teclado);
        break;
#endif        
//////////////////////////////////////////////////////////////////////////////////////////////////////////////        
////TEST OCULTO/////
		case EstadoReloj_TEST_OCULTO:
			switch(EstadoTestOculto)
			{
				case EstadoTestOculto_TECLADO:
					if(Teclado==TECLA_OK+TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_RED;
					if(Teclado==TECLA_OK+TECLA_MAS)EstadoTestOculto=EstadoTestOculto_REFRIG;
					if(Teclado==TECLA_MENOS+TECLA_MAS)
					{
						if(++TeclaActual>2)TeclaActual=0;
					}
					if(f_DisplayIntermitente500ms)DisplayDigito7Segmentos(DISPLAY_MILES,TeclaActual);
					int2BCD(VariacionTouch[TeclaActual]);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
					DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);

				break;
				case EstadoTestOculto_ACTIVACION:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_REFRIG;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_CALOR;
					DisplayNumeroHEX(LeerDatoEEPROM(HORAS_ACTIVACION));
					if(f_DisplayIntermitente500ms)DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_A);
					else DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);


				break;
				case EstadoTestOculto_CALOR:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_ACTIVACION;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_PIROLISIS;
					DisplayNumeroHEX(LeerDatoEEPROM(HORAS_CALOR));
					if(f_DisplayIntermitente500ms){DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_C);}
					else{DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);}
				break;
				case EstadoTestOculto_PIROLISIS:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_CALOR;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_HYDROCLEAN;
					if(f_DisplayIntermitente500ms)DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_P);
					int2BCD(LeerDatoEEPROM(CICLOS_PIROLISIS));
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
					DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
				break;
				case EstadoTestOculto_HYDROCLEAN:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_PIROLISIS;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_ON;
					if(f_DisplayIntermitente500ms)DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_H);
					int2BCD(LeerDatoEEPROM(CICLOS_HYDROCLEAN));
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
					DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
				break;
				case EstadoTestOculto_ON:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_HYDROCLEAN;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_RED;
					DisplayNumeroHEX(LeerDatoEEPROM(TIEMPO_CONEXION_RED));
					if(LeerDatoEEPROM(DESBORDAMIENTO_CONEXION_RED)>0)SetLED(DISPLAY_HORAS_DP1);
					if(LeerDatoEEPROM(DESBORDAMIENTO_CONEXION_RED)>1)SetLED(DISPLAY_HORAS_DP2);
				break;
				case EstadoTestOculto_RED:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_ON;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_TECLADO;
					if(f_DisplayIntermitente500ms)DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_F);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_GUION_BAJO);
					if(f_60Hz){DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_6);}
					else	  {DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_5);}
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,0);

				break;
				case EstadoTestOculto_REFRIG:
					if(Teclado==TECLA_MAS)	EstadoTestOculto=EstadoTestOculto_TECLADO;
					if(Teclado==TECLA_MENOS)EstadoTestOculto=EstadoTestOculto_ACTIVACION;
					DisplayNumeroHEX(LeerDatoEEPROM(TIEMPO_REFRIGERACION));
					if(f_DisplayIntermitente500ms){DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_r);}
					else{DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);}
				break;
				case EstadoTestOculto_RESET:
				break;
			}
			if(Teclado!=TECLA_LIBRE){TimerReloj=(10000/BASE_TIEMPOS);}
			if((Teclado==TECLA_TEST_OCULTO+TECLA_LARGA)||f_TimerReloj){EstadoTestOculto=EstadoTestOculto_TECLADO;NuevoEstadoReloj=EstadoReloj_RESET;}
			if(Teclado==TECLA_MAS)
			{
				if(++TimeResetMem>10)
				{
					TimeResetMem=0;
					IniBeepTestOculto();
					GrabarDatoEEPROM(HORAS_ACTIVACION,w);
					GrabarDatoEEPROM(HORAS_CALOR,w);
					GrabarDatoEEPROM(CICLOS_PIROLISIS,w);
					GrabarDatoEEPROM(CICLOS_HYDROCLEAN,w);
					GrabarDatoEEPROM(TIEMPO_CONEXION_RED,w);
					GrabarDatoEEPROM(DESBORDAMIENTO_CONEXION_RED,w);
					GrabarDatoEEPROM(TIEMPO_REFRIGERACION,w);
				}
			}
		break;
#ifdef COMPILAR_PIROLISIS
        #ifdef COMPILAR_SABBAT
        case EstadoReloj_SABBAT :

            SetLED(LED_SABBAT);
            if(TimerDisplaySabbat)
            {
                DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_S);
                DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_b);
                DisplayDigito7Segmentos(DISPLAY_DECENAS	,CARACTER_t);
            }
            else
            {
                DisplayHHMM(HoraActual,HORA_FIJA);
            }

        break;
        #endif
        #ifdef COMPILAR_OLD_CHEF
        case EstadoReloj_CHEF :

            f_VisualizacionChef = 1;
            FuncionReloj = 0;
            if(f_Recetas)
            {
                switch (PasosChef)
                {
                    case 1:
                      SetLED(LED_CHEF);
                      SeleccionarProgramaChef(Teclado);
                    break;
                    case 2:
                      SetLED(LED_CHEF);
                      SeleccionarPesoChef(Teclado);
                    break;
                    case 3:
                      SetLED(LED_CHEF);
                      PrecalentamientoChef();
                    break;
                    case 4:
                      f_ReleON = 1;
                      if (FuncionCocinado==SABBAT_DEFROST_O_CHEF_H600) { NuevoEstadoEntradas=TURBO_H600; }
                      else if (FuncionCocinado==SABBAT_DEFROST_O_CHEF_HK) { NuevoEstadoEntradas=TURBO_HK; }
                      CambioFuncion();
                    break;
                    case 5:
                      FinCocinadoChef(Teclado);
                    break;
                    case 6:
                      StandbyChef();
                    break;
                }
                ValidacionesChef(Teclado);
            }
            else
            {
                SetLED(LED_CHEF);
                DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_C);
                DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_H);
                DisplayDigito7Segmentos(DISPLAY_DECENAS	,CARACTER_E);
                DisplayDigito7Segmentos(DISPLAY_UNIDADES, CARACTER_F);
            }

        break;
        #endif
        
#ifdef COMPILAR_PIZZAMASTER
    case EstadoReloj_PIZZAMASTER:
        switch (PasosPizzamaster)
        {
        case 0://340°C Blinks
            //SetLed(LED_PIROLISIS);
            f_PizzamasterPreInicio = 1;
            DisplayPizzamasterTemp(2);
            if (Teclado == TECLA_OK)
            {
                //SetLed(LED_HYDROCLEAN);
                IniBeepCorto();
                PasosPizzamaster++;
                if(FuncionCocinado == PIZZAMASTER_H600)
                { 
                  TemperaturaConsignaHorno = TEMPERATURA_CONSIGNA_PIZZAMASTER_H600;
                }
                else if (FuncionCocinado == PIZZAMASTER_HK)
                { 
                  TemperaturaConsignaHorno = TEMPERATURA_CONSIGNA_PIZZAMASTER_HK;
                }
                //TimerAtenuarPrimerPico = ATENUAR_PICO_TIME;
                LvlAtenuacion1erPico = 0;
                f_PizzamasterON = 1;
                f_PizzamasterPreInicio = 0;
            }
            break;
            
        case 1://35:00 Countdown               //G+S   //Pic Heat
            if(f_DisplayIntermitente1s)
                SetLED(LED_CALENTAMIENTO);
#ifdef COMPILAR_PZZMTEST
            DisplayTempHyPT1000();
#else            
            DisplayPizzamasterCountdown();
#endif
            
            if (!TimerPizzamaster)
            {
                PasosPizzamaster++;
                if (ModeloHorno == HORNO_H600)
                {
                  TimerPizzamaster = COOK_TIME_PM_H600;
                }
                else
                {
                  TimerPizzamaster = COOK_TIME_PM_HK;
                }
                TimerAlarmPizzamaster = ALARM_TIME_PM;
                IniBeepAviso(); //Emitir alarma 1:30 min
            }
            
            break;
            
        case 2://340°C Blinks + 1:30 alarm     //G+S   //Pic Heat            
            DisplayPizzamasterTemp(1);
            
            if(!TimerAlarmPizzamaster || (Teclado == TECLA_OK) || f_CierrePuertePizzamaster)
            {             
                if (f_CierrePuertePizzamaster)
                    f_CierrePuertePizzamaster = 0;
                PasosPizzamaster++;
                TimerAlarmPizzamaster = 0;
                FinBeepAviso();
            }
            break; 
            
        case 3://340°C Fixed (2h limit)        //G+S   //Pic Heat            
#ifdef COMPILAR_PZZMTEST
            DisplayTempHyPT1000();
#else
            if (f_Aviso)
                DisplayAvisador();
            else
            {
                //DisplayPizzamasterTemp(0);
                if((DisplayContadorPizzamaster/60)<10)
                    DisplayH_MM(DisplayContadorPizzamaster/60,DisplayContadorPizzamaster%60);
                else
                    DisplayHHMM(DisplayContadorPizzamaster/60,HORA_FIJA);
            }

            if(f_Avisando)
            {
                if(f_DisplayIntermitente500ms)
                    SetLED(LED_AVISADOR);
            }
#endif            

            
            if (!TimerPizzamaster)
            {
                StopPizzamasterCocinado();     
            }
            
            if (f_CierrePuertePizzamaster)
                    f_CierrePuertePizzamaster = 0;
            
            if ((Teclado==TECLA_MAS) || (Teclado==TECLA_MENOS))
			{
				NuevoEstadoReloj=EstadoReloj_SELECCION_FUNCION;
				TimerReloj=(4000/BASE_TIEMPOS);
				IniBeepCorto();
			}
            
            
            
            break;   
            
        case 4://Stop
            DisplayPizzamasterStop();
            
            if ((NuevoEstadoEntradas != HORNO_OFF_H600)  &&  (NuevoEstadoEntradas != HORNO_OFF_HK))          
                {SetLED(ARO_DRCH_1);SetLED(ARO_DRCH_2);SetLED(ARO_IZD_1);SetLED(ARO_IZD_2);}            
            
            if(!TimerAlarmPizzamaster || (Teclado == TECLA_OK))
            {
                TimerAlarmPizzamaster = 0;
                FinBeepAviso();
            }
            
            if (TemperaturaHorno<90)
            {
                ResetControlPizzamasterX();
            }
            
            break;          
        }
        
        break;
#endif  //pizzamaster
#endif  //pirolisis 
 

	}//final 

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef COMPILAR_PIROLISIS
    if (EstadoEntradasAnterior!= NuevoEstadoEntradas) {
        EstadoEntradasAnterior=NuevoEstadoEntradas;
        //Cancelar retardo si desde el inicio ya el conmutador se encuentra en OFF
        if (((NuevoEstadoEntradas==HORNO_OFF_H600)  ||
             (NuevoEstadoEntradas==HORNO_OFF_HK)    ||
             (NuevoEstadoEntradas==PIRO_H600)       ||
             (NuevoEstadoEntradas==PIRO_HK))        &&f_EsperaPasoPorOFF&&(DelayConmutador>499))
            DelayConmutador = 0; 
    }

 	if(((BloqueoPuerta.Error || BloqueoPuerta.Fallo) && f_DisplayIntermitente500ms)||(BloqueoPuerta.Cerrado && !BloqueoPuerta.Fallo))
		SetLED(LED_BLOQUEO);    

	if(f_VisualizacionTemperatura)
	{
#ifdef COMPILAR_TEMP_275
		if(TemperaturaConsignaHorno>275){int2BCD(275);						}
#elif defined(COMPILAR_T300)
		if(TemperaturaConsignaHorno>300){int2BCD(300);						}
		else							{int2BCD(TemperaturaConsignaHorno);	}
#else
		if(TemperaturaConsignaHorno>250){int2BCD(250);						}        
		else							{int2BCD(TemperaturaConsignaHorno);	}
#endif       
		if(centenas==0){miles=CARACTER_ESPACIO;}
		else{miles=centenas;}
		centenas=decenas;
		decenas=unidades;
		unidades=CARACTER_GRADO;
	}
	else
#endif
	if(f_VisualizacionDemo)

	{
		miles=CARACTER_S;
		centenas=CARACTER_h;
		decenas=CARACTER_o;
		unidades=CARACTER_ESPACIO;
	}
	else if(f_VisualizacionRefrigeracion)
	{
		miles=CARACTER_r;
		centenas=CARACTER_o;
		if(f_RetardoRefrigeracion)
		{
			decenas=CARACTER_n;
			unidades=CARACTER_ESPACIO;
		}
		else
		{
			decenas=CARACTER_F;
			unidades=CARACTER_F;
		}

	}
	else if(f_VisualizacionVersion)
	{
		miles=VERSION_SOFTWARE_MILES;
		centenas=VERSION_SOFTWARE_CENTENAS;
		decenas=VERSION_SOFTWARE_DECENAS;
		unidades=VERSION_SOFTWARE_UNIDADES;
	} 
//#ifndef COMPILAR_T300    
    else if(f_VisualizacionECO) 
	{
		miles=CARACTER_E;
		centenas=CARACTER_C;
		decenas=CARACTER_0;
		if   (NivelECO==NIVEL_ECO1)	{unidades=GUION_ECO1;}
		else {unidades=GUION_ECO2;}
	}
//#endif    
	if(TimerVisualizacion)
	{
		ClrLED(DISPLAY_HORAS_DP1);
		ClrLED(DISPLAY_HORAS_DP2);
		DisplayDigito7Segmentos(DISPLAY_MILES,miles);
		DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
		DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
		DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
	}
	else{f_Visualizaciones.UINT8=0;}
#ifndef COMPILAR_PIROLISIS
    if(!f_HydrocleanON && f_TermicoON && !f_HoraNoValida && !f_ShowRoom &&(!f_ProgramacionDuracion||!f_ProgramacionFin)&&(FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
       &&(FuncionCocinado!=HORNO_OFF_GAS)
#endif
#ifdef COMPILAR_GAS_ETRON
       &&(FuncionCocinado!=HORNO_OFF_GAS) && (FuncionCocinado!=PRE_GAS)
#endif
#ifdef COMPILAR_OLD_CHEF
       &&(!f_VisualizacionChef)
#endif
       && !f_FinProgramacionDuracion && !f_FinProgramacionFin){SetLED(LED_CALENTAMIENTO);}
    
       if(((f_ReleRefrigeracionON || (TimerTestRefrigeracion>0))
            && !f_ShowRoom && !f_AbrirReleBloqueoTeclado)||(TimerRefrigeracion>0))
       {RELE_VENTILADOR_ON; f_PausaTouchRefrigeracion=1;}
       else {RELE_VENTILADOR_OFF;f_PausaTouchRefrigeracion=0;}
    
#ifdef COMPILAR_GAS_ETRON
        if(f_ReleON && !f_ShowRoom && !f_ECO_OFF && !f_E01_GAS){RELE_PRINCIPAL_ON; f_PausaTouchPrincipal=1;}
#else
        if(f_ReleON && !f_ShowRoom && !f_ECO_OFF){RELE_PRINCIPAL_ON; f_PausaTouchPrincipal=1;}
#endif        
	else {RELE_PRINCIPAL_OFF; f_PausaTouchPrincipal=0;}
#endif // del #ifndef COMPILAR_PIROLISIS


#ifdef COMPILAR_PIROLISIS
	if((f_PausaTouchPrincipal!=f_PausaTouchPrincipalAnterior)||
       (f_PausaTouchCalor!=f_PausaTouchCalorAnterior)||
       (f_PausaTouchBloqueo!=f_PausaTouchBloqueoAnterior)||
       (f_PausaTouchRefrigeracion!=f_PausaTouchRefrigeracionAnterior))
	   {
			PausaTouch=(500/BASE_TIEMPOS);
			f_PausaTouchPrincipalAnterior=f_PausaTouchPrincipal;
			f_PausaTouchCalorAnterior=f_PausaTouchCalor;
			f_PausaTouchBloqueoAnterior=f_PausaTouchBloqueo;
			f_PausaTouchRefrigeracionAnterior=f_PausaTouchRefrigeracion;
		}

#else
	if((f_PausaTouchPrincipal!=f_PausaTouchPrincipalAnterior)||
       (f_PausaTouchRefrigeracion!=f_PausaTouchRefrigeracionAnterior))
	   {
			PausaTouch=(500/BASE_TIEMPOS);
			f_PausaTouchPrincipalAnterior=f_PausaTouchPrincipal;
			f_PausaTouchRefrigeracionAnterior=f_PausaTouchRefrigeracion;
		}
#endif
#endif
    
}//final controlx

//#endif
#ifdef COMPILAR_PIROLISIS
	// Hace el control de la temperatura y la histeresis
	#define HISTERESIS	(3*8)
	static uint8_t Histeresis;//histéreis del control de temperatura en grados*8, se reduce 1ºC cada 8 segundos
	static uint16_t TimerInercia;//Para tener en cuenta lo que van a calentar las resistencias después de ser apagadas
	static uint16_t TimerVariacionTemperatura;

#if (defined(COMPILAR_HLB820)|| defined(COMPILAR_SINTURBO))
	static uint16_t TemperaturaHornoAnterior[2];
#endif
	static uint16_t TemperaturaHornoInercia;
	static int16_t InerciaCalentamiento;
//	static int16_t VariacionTemperatura;
	static uint16_t TimerSupresionPicoInicial;//U221-U222-U223-U224
	const uint16_t TiempoCompensacionPicoInicial[]={477,500,523,546,569,592,615,638,661,684,707,730,753,776,799,822};//U223-U224
	//const uint16_t CompensacionMaximaPicoInicial[]={0  ,1  ,2  ,3  ,4  ,5  ,6  ,7  ,8  ,9  ,10 ,11 ,12 ,13 ,14 ,15	};
#endif

#ifdef COMPILAR_PIZZAMASTER
uint16_t TiempoECO_OFF(void)
{	//Los tiempos de ECO OFF dependen de la temperatura de consigna, si la consigna cambia se debe actualizar
    if(NivelECO==NIVEL_ECO1)
    {
        if		(TemperaturaConsignaHorno<150)									{return 6*60;}
        else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){return 25*60;}
        else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){return 20*60;}
        else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){return 15*60;}
        else if (TemperaturaConsignaHorno>=210)									{return 7*60;}
    }
    else
    {
        if		(TemperaturaConsignaHorno<150)									{return 6*60;}
        else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){return 20*60;}
        else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){return 15*60;}
        else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){return 15*60;}
        else if (TemperaturaConsignaHorno>=210)									{return 7*60;}
    }
    return 0;
}

uint16_t TiempoECO_ON(void)
{	//El tiempo de ECO ON es siempre 60 minutos excepto el primer ciclo que depende de la consigna
    if(f_PrimerCicloECOTerminado) return 60*60;
    if(NivelECO==NIVEL_ECO1)
    {
        if		(TemperaturaConsignaHorno<150)									{ return 35*60;}
        else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){ return 40*60;}
        else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){ return 35*60;}
        else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){ return 35*60;}
        else if (TemperaturaConsignaHorno>=210)									{ return 35*60;}
    }
    else
    {
        if		(TemperaturaConsignaHorno<150)									{return 35*60;}
        else if((TemperaturaConsignaHorno>=150)&&(TemperaturaConsignaHorno<165)){return 35*60;}
        else if((TemperaturaConsignaHorno>=165)&&(TemperaturaConsignaHorno<185)){return 35*60;}
        else if((TemperaturaConsignaHorno>=185)&&(TemperaturaConsignaHorno<210)){return 35*60;}
        else if (TemperaturaConsignaHorno>=210)									{return 35*60;}
    }
    return 0;
}
#endif

void ECOX(void)//ejecutar cada 1s
{
	if(f_ModoECO_ON)
	{
#ifdef COMPILAR_PIZZAMASTER
        uint32_t t=++TimerContadorECO;
        uint16_t off=TiempoECO_OFF();
        uint16_t on =TiempoECO_ON();
		if(t<(on)){f_ECO_OFF=0;}//periodo de calentamiento
		else if(t<(on+off)){f_ECO_OFF=1;}//periodo de OFF
		else//se ha terminado el ciclo de ECO y comienza otro
		{
            TimerContadorECO=0;
			f_PrimerCicloECOTerminado=1;
			f_ECO_OFF=0;f_CambioFuncion=1;
		}
#elif defined(COMPILAR_PIROLISIS)
		if(TimerContadorTiempoON<(TiempoECO_ON)){f_ECO_OFF=0;}//periodo de calentamiento
		else if(TimerContadorTiempoON<(TiempoECO_ON+TiempoECO_OFF)){f_ECO_OFF=1;}//periodo de OFF
		else//se ha terminado el ciclo de ECO y comienza otro
		{
			f_PrimerCicloECOTerminado=1;
			TiempoECO_ON=TimerContadorTiempoON+(60*60);
			f_ECO_OFF=0;f_CambioFuncion=1;
		}
#else
		if(TiempoECO_ON)		TiempoECO_ON--;
		else if(TiempoECO_OFF)
		{
			TiempoECO_OFF--;f_ECO_OFF=1;
			if(TiempoECO_OFF==0){ResetFuncionECO();}
		}
		else {f_ECO_OFF=0;}
#endif
	}
	else
#ifdef COMPILAR_PIZZAMASTER
        TimerContadorECO=f_ECO_OFF=f_PrimerCicloECOTerminado=0;
#else
#ifdef COMPILAR_PIROLISIS
		TiempoECO_ON=TiempoECO_OFF=f_ECO_OFF=f_PrimerCicloECOTerminado=0;
#else
		TiempoECO_ON=TiempoECO_OFF=f_ECO_OFF=0;
#endif
#endif
}

#ifdef COMPILAR_PIROLISIS
	void ResetControlTemperaturaX(void)
	{
		Histeresis=0;
		TimerInercia=0;
		TimerVariacionTemperatura=0;
		TimerSupresionPicoInicial=0;////U221-U222-U223-U224

#if (defined(COMPILAR_HLB820)||defined(COMPILAR_SINTURBO))
		TemperaturaHornoAnterior[0]=TemperaturaHorno;
		TemperaturaHornoAnterior[1]=TemperaturaHorno;
#endif
		InerciaCalentamiento=0;
		VariacionTemperatura=0;
	}


#if (defined(COMPILAR_HLB820) || defined(COMPILAR_SINTURBO))
    #define TIEMPO_INCREMENTO_ESTATICO_HK	(4000/BASE_TIEMPOS)//B007
	#define MAXIMA_SUPRESION_ESTATICO_HK	35				   //B007

	#define MAXIMA_SUPRESION_CO2_HK	25

	#define MAXIMA_SUPRESION_ECO_HK 15

	#define TIEMPO_INCREMENTO_TURBO_HK	(16000/BASE_TIEMPOS)//B004
	#define MAXIMA_SUPRESION_TURBO_HK	13				   //B004

	#define TIEMPO_INCREMENTO_ESTATICO_H600	(13000/BASE_TIEMPOS)//U224
	#define MAXIMA_SUPRESION_ESTATICO_H600	35 //U224

	#define TIEMPO_INCREMENTO_ECO_H600	(42000/BASE_TIEMPOS)
	#define MAXIMA_SUPRESION_ECO_H600	14
#else
	#define TIEMPO_INCREMENTO_ESTATICO_HK	(6000/BASE_TIEMPOS)
	#define MAXIMA_SUPRESION_ESTATICO_HK	42

	#define TIEMPO_INCREMENTO_ESTATICO_H600	(13000/BASE_TIEMPOS)//U224
	#define MAXIMA_SUPRESION_ESTATICO_H600	35 //U224

	#define TIEMPO_INCREMENTO_ECO_H600		(10000/BASE_TIEMPOS)
	#define MAXIMA_SUPRESION_ECO_H600		33
#endif

	#define TIEMPO_CALENTANDO				(60000/BASE_TIEMPOS)
	#define TIEMPO_ESPERA_CALENTANDO 		(20000/BASE_TIEMPOS)

	uint16_t TimerRetardoCalentamiento;

#ifdef COMPILAR_SABBAT
_Bool f_EventoRefrigeracionSabbat;
_Bool f_SabbatCalentando;               // Maneja la histéresis del Sabbat
_Bool f_AlcanzadaTemperaturaConsigna;

uint8_t TimerCalentamientoSabbatON =0;
uint8_t TimerCalentamientoSabbatOFF =0;
uint8_t TimerDisplaySabbat =0;
uint16_t TimerOperacionSabbat =0;

void ResetControlTemperaturaSabbat(void)
{
    f_EventoRefrigeracionSabbat=0;
    TimerOperacionSabbat = 0;
    TimerCalentamientoSabbatON =0;
    TimerCalentamientoSabbatOFF =0;
    TimerDisplaySabbat = 3;
    f_AlcanzadaTemperaturaConsigna=0;
    f_Calentando=0;
    f_SabbatCalentando=1;
}

void StopCalentamientoSabbat(void)
{
	f_Calentando=0;   // Activa el periodo de OFF en la histeresis
    TimerCalentamientoSabbatOFF=(30);
}

void IniCalentamientoSabbat(void)
{
    int8_t decremento =0;
    f_Calentando=1;   // Activa el periodo de ON en la histeresis
    //Amagi/imarquez: Ajustes en tiempo de encendido de la resistencia para lograr curva suave

    if      (100*TemperaturaHorno< TEMPERATURA_CONSIGNA_SABBAT*51 ) decremento = -2;
    else if (100*TemperaturaHorno< TEMPERATURA_CONSIGNA_SABBAT*67 ) decremento = -1;
    else if (100*TemperaturaHorno< TEMPERATURA_CONSIGNA_SABBAT*75 ) decremento = 1;
    else decremento =2;
    TimerCalentamientoSabbatON=(TIEMPO_CALENTAMIENTO_SABBAT_MAX-decremento);
}


void Control1sSabbatX(void)
{
        if(TimerOperacionSabbat<3600)
            TimerOperacionSabbat++;
        else f_EventoRefrigeracionSabbat=1;

        if(TimerDisplaySabbat>0)
            TimerDisplaySabbat--;

        if(TimerCalentamientoSabbatON) TimerCalentamientoSabbatON--;
        if(TimerCalentamientoSabbatOFF) TimerCalentamientoSabbatOFF--;
}

void ControlTemperaturaSabbatX(void)
{


    if (f_Calentando==0)
    {
        if(TimerCalentamientoSabbatOFF==0)
        {
            if (TemperaturaHorno<TEMPERATURA_CONSIGNA_SABBAT || !f_AlcanzadaTemperaturaConsigna)
                f_SabbatCalentando=1;

            if(f_SabbatCalentando)
                IniCalentamientoSabbat();
        }
    }
    else
    {
        if (    (!f_AlcanzadaTemperaturaConsigna && TemperaturaHorno>=TEMPERATURA_CONSIGNA_SABBAT) ||
        (TemperaturaHorno>=TEMPERATURA_TOPE_SABBAT)||
        (TemperaturaHorno>TEMPERATURA_CONSIGNA_SABBAT) )
        f_SabbatCalentando=0;

        if ( !f_SabbatCalentando || (TimerCalentamientoSabbatON==0) )
        {
            if(!f_AlcanzadaTemperaturaConsigna && (TemperaturaHorno>=TemperaturaConsignaHorno) )
            {
                f_AlcanzadaTemperaturaConsigna=1;
                //IniBeepPrecalentamiento(); // Omitir Beep (no está en la especificación)
            }
            StopCalentamientoSabbat();
        }
    }
}
#endif

#ifdef COMPILAR_OLD_CHEF
void Control1sChefX(void)
{
    if (f_VisualizacionChef)
    {
        if (((++TimerDisplayChef) > 3) && (PasosChef != 4))
        {
            f_Recetas = 1;
            TimerDisplayChef = 3;
        }

    }
    else
    {
        f_Recetas = 0;
        TimerDisplayChef = 0;
    }
}

void ResetControlChef(void)
{
    TimerDisplayChef = 0;
    f_Recetas = 0;
    f_VisualizacionChef = 0;
    ProgramaChef = 0;
    TimerIntermitenciaChef = 0;
    PasosChef = 1;
    TiempoCocinado = 0;
    PuntoTemperaturaChef = 0;
#if defined(COMPILAR_TEST_COMPROBADOR)
	f_EncenderArcos = 0;
#endif
    f_CocinadoChef = 0;

    for (int i = 0; i < 10; i++)
    {
        ValoresPeso[i] = TablaRecetas[i].PresetDisplay;
    }
}

void ValidacionesChef(uint8_t tecla)
{
    if (tecla == TECLA_OK) f_key = 1;
    else f_key = 0;

    if ((f_key) && (!f_oldstate))
    {
        if (PasosChef < 5) PasosChef++;
        if (PasosChef == 4)
        {
            PasosChef = 4;
            f_ReleON = 1;
        }
        if (PasosChef == 5) { PasosChef = 6; FinBeepAviso();}
        IniBeepCorto();
    }

    f_oldstate = f_key;
#ifdef COMPILAR_PIROLISIS
    if ((DOOR) && (!f_Puerta))
    {
        if (PasosChef == 3) PasosChef = 4;
    }
    f_Puerta = DOOR;
#endif
}

void SeleccionarProgramaChef(uint8_t tecla)
{
    f_chef = 1;
    if (((++TimerIntermitenciaChef) > (2000/BASE_TIEMPOS))) TimerIntermitenciaChef = 0;
    if ((TimerIntermitenciaChef < (1000/BASE_TIEMPOS)))
    {
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_r);
        switch (ProgramaChef)
        {
            case 0: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_0); ProgramaPeso = TablaRecetas[0].id; break;
            case 1: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_1); ProgramaPeso = TablaRecetas[1].id; break;
            case 2: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_2); ProgramaPeso = TablaRecetas[2].id; break;
            case 3: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_3); ProgramaPeso = TablaRecetas[3].id; break;
            case 4: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_4); ProgramaPeso = TablaRecetas[4].id; break;
            case 5: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_5); ProgramaPeso = TablaRecetas[5].id; break;
            case 6: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_6); ProgramaPeso = TablaRecetas[6].id; break;
            case 7: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_7); ProgramaPeso = TablaRecetas[7].id; break;
            case 8: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_8); ProgramaPeso = TablaRecetas[8].id; break;
            case 9: DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_9); ProgramaPeso = TablaRecetas[9].id; break;
        }

    }
    if ((tecla == TECLA_MAS))
    {
        TimerIntermitenciaChef = 0;
        if (ProgramaChef < 9) ProgramaChef++;
        else ProgramaChef = 0;
        IniBeepCorto();
    }
    if ((tecla== TECLA_MENOS))
    {
        TimerIntermitenciaChef = 0;
        if (ProgramaChef > 0) ProgramaChef--;
        else ProgramaChef = 9;
        IniBeepCorto();
    }
}

void SeleccionarPesoChef(uint8_t tecla)
{
    if (((++TimerIntermitenciaChef) > (2000/BASE_TIEMPOS))) TimerIntermitenciaChef = 0;
    if ((TimerIntermitenciaChef < (1000/BASE_TIEMPOS)))
    {
        SetLED(LED_PESO);
    }

    DisplayPeso();

    if ((tecla == TECLA_MAS))
    {
        if ((ProgramaPeso != 7) || (ProgramaPeso != 8) || (ProgramaPeso != 9))
        {
            if (ValoresPeso[ProgramaPeso] < TablaRecetas[ProgramaPeso].MaxDisplay) ValoresPeso[ProgramaPeso] += TablaRecetas[ProgramaPeso].StepDisplay;
            else ValoresPeso[ProgramaPeso] = TablaRecetas[ProgramaPeso].MinDisplay;
            IniBeepCorto();
        }
    }
    if ((tecla == TECLA_MENOS))
    {
        if ((ProgramaPeso != 7) || (ProgramaPeso != 8) || (ProgramaPeso != 9))
        {
            if (ValoresPeso[ProgramaPeso] > TablaRecetas[ProgramaPeso].MinDisplay) ValoresPeso[ProgramaPeso] -= TablaRecetas[ProgramaPeso].StepDisplay;
            else ValoresPeso[ProgramaPeso] = TablaRecetas[ProgramaPeso].MaxDisplay;
            IniBeepCorto();
        }
    }
}

void DisplayPeso(void)
{
    char2BCD(ValoresPeso[ProgramaPeso]);
    SetLED(DISPLAY_HORAS_DP2);
    if (centenas != 0)
    {
        DisplayDigito7Segmentos(DISPLAY_MILES,centenas);
    }
    else
    {
        DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
    }
    DisplayDigito7Segmentos(DISPLAY_CENTENAS,decenas);
    DisplayDigito7Segmentos(DISPLAY_DECENAS,unidades);
}

void PrecalentamientoChef(void)
{
    TimerIntermitenciaChef = 0;
    ClrLED(LED_PESO);
    DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_P);
    DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_r);
    DisplayDigito7Segmentos(DISPLAY_DECENAS,CARACTER_E);
    TimerDisplayChef = 0;

    switch (ProgramaChef)
    {
        case 0:
            TiempoCocinado = (2.0997 * ValoresPeso[ProgramaPeso]) + 68.98;
            PuntoTemperaturaChef = (0.0989 * ValoresPeso[ProgramaPeso]) + 161.01;
        break;
        case 1:
            TiempoCocinado = (3.479 * ValoresPeso[ProgramaPeso]) + 35.166;
            PuntoTemperaturaChef = (0.2439 * ValoresPeso[ProgramaPeso]) + 157.56;
        break;
        case 2:
            TiempoCocinado = (1.9582 * ValoresPeso[ProgramaPeso]) + 5.3217;
            PuntoTemperaturaChef = (0.6875 * ValoresPeso[ProgramaPeso]) + 73.125;
        break;
        case 3:
            TiempoCocinado = (3.125 * ValoresPeso[ProgramaPeso]) + 24.375;
            PuntoTemperaturaChef = (1.3125 * ValoresPeso[ProgramaPeso]) + 153.44;
        break;
        case 4:
            TiempoCocinado = (2.1967 * ValoresPeso[ProgramaPeso]) + 60.131;
            PuntoTemperaturaChef = (0.1639 * ValoresPeso[ProgramaPeso]) + 143.44;
        break;
        case 5:
            TiempoCocinado = (ValoresPeso[ProgramaPeso]) + 7.0;
            PuntoTemperaturaChef = (0.8125 * ValoresPeso[ProgramaPeso]) + 103.94;
        break;
        case 6:
            TiempoCocinado = (0.69008 * ValoresPeso[ProgramaPeso]) + 1.5248;
            PuntoTemperaturaChef = 180.0;
        break;
        case 7:
            TiempoCocinado = 70;
            PuntoTemperaturaChef = 170.0;
        break;
        case 8:
            TiempoCocinado = 70;
            PuntoTemperaturaChef = 170.0;
        break;
        case 9:
            TiempoCocinado = 20;
            PuntoTemperaturaChef = 180.0;
        break;
    }
    MinutosTotalCocinado = (uint16_t)TiempoCocinado;
    f_ProgramacionDuracion = 1;
    if (TablaRecetas[ProgramaPeso].Preheat)
    {
        f_ReleON = 1;
    }
    else
    {
        f_ReleON = 0;
        f_BeepPrecalentamiento = 1;
    }

    if (TablaRecetas[ProgramaPeso].Turn)
    {
        PorcentajeTurn = (uint16_t)(MinutosTotalCocinado * TablaRecetas[ProgramaPeso].TurnPercent * 0.01);
    }
    else PorcentajeTurn = 0;
}

void FinCocinadoChef(uint8_t tecla)
{
    f_BeepAviso = 1;
    if (((++TimerIntermitenciaChef) > (500/BASE_TIEMPOS))) TimerIntermitenciaChef = 0;
    if ((TimerIntermitenciaChef < (250/BASE_TIEMPOS)))
    {
        SetLED(LED_CHEF);
    }
    DisplayH_MM(MinutosTotalCocinado,SegundosTotalCocinado);
    if ((tecla == TECLA_MAS) || (tecla == TECLA_MENOS))
    {
        PasosChef = 6;
        FinBeepAviso();
    }
    f_ReleON = 0;
    f_chef = 0;
}

void StandbyChef(void)
{
    SetLED(LED_CHEF);
    DisplayH_MM(MinutosTotalCocinado,SegundosTotalCocinado);
}

void NotificacionVolteo(void)
{
    DisplayDigito7Segmentos(DISPLAY_MILES,   CARACTER_t);
    DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_u);
    DisplayDigito7Segmentos(DISPLAY_DECENAS, CARACTER_r);
    DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_n);
    SetLED(LED_CHEF);
    ClrLED(DISPLAY_HORAS_DP1);
    ClrLED(DISPLAY_HORAS_DP2);
}


#endif

#ifdef COMPILAR_PIZZAMASTER
void Control1sPizzamasterX(void)
{
    if (f_PizzamasterON && TimerPizzamaster)    TimerPizzamaster--;    
    if (TimerAlarmPizzamaster)                  TimerAlarmPizzamaster--;    
    if (TimerCalentamientoPizzamasterON)        TimerCalentamientoPizzamasterON--;
    if (TimerCalentamientoPizzamasterOFF)       TimerCalentamientoPizzamasterOFF--;
    //if (TimerEstabilizacionPizzamaster)         TimerEstabilizacionPizzamaster--;
    //if (TimerAtenuarPrimerPico && f_PrimerCorte)TimerAtenuarPrimerPico--;
    
    if (f_PizzamasterON && (PasosPizzamaster == 3))
        DisplayContadorPizzamaster++;
    
    
    if(++TimerInerciaPM >= 10)
    {
        TimerInerciaPM = 0;
        InerciaCalentamientoPM      = TemperaturaHorno - TemperaturaHornoInerciaPM;
        TemperaturaHornoInerciaPM   = TemperaturaHorno;
    }
}

void ResetControlPizzamasterX(void)
{    
    PasosPizzamaster = 0;
    if(ModeloHorno == HORNO_H600)
    {
      TimerPizzamaster = PREHEAT_TIME_PM_H600;
    }
    else
    {
      TimerPizzamaster = PREHEAT_TIME_PM_HK;
    }
    TimerAlarmPizzamaster = 0;
    f_PizzamasterPreInicio = 0;
    f_PizzamasterON = 0;    
    f_PizzaMasterCooldownON = 0;
    f_ReleRefrigeracionON = 0;
    TimerCalentamientoPizzamasterON = 0;
    TimerCalentamientoPizzamasterOFF = 0;
    //TimerEstabilizacionPizzamaster = 0;
    DisplayContadorPizzamaster = 0;
    //TimerAtenuarPrimerPico = 0;
    LvlAtenuacion1erPico = 0;
    TemperaturaHornoInerciaPM = TemperaturaHorno;
    TimerInerciaPM = 0;
    InerciaCalentamientoPM = 0;
    TimerContadorTiempoON = 0;
    ResetProgramacionX();
    //NuevoEstadoReloj=EstadoReloj_NORMAL;
}

void StopPizzamasterCocinado(void)
{
    PasosPizzamaster++;
    f_PizzamasterON = 0;
    f_Calentando = 0;
    TemperaturaConsignaHorno = 0;
    f_PizzaMasterCooldownON = 1;      //Activar Cooldown
    TimerAlarmPizzamaster = ALARM_TIME_PM;
    ResetAvisadorX();
    IniBeepAviso(); //Emitir alarma 1:30 min    
}

//0: fijo 1:blink ° 2:blink todo
void DisplayPizzamasterTemp(uint8_t blink)
{
    switch(blink)
    {
    case 0:
        DisplayDigito7Segmentos(DISPLAY_MILES,      CARACTER_3);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,   CARACTER_4);
        DisplayDigito7Segmentos(DISPLAY_DECENAS	,   CARACTER_0);
        DisplayDigito7Segmentos(DISPLAY_UNIDADES,   CARACTER_GRADO);
        break;
    case 1:
        DisplayDigito7Segmentos(DISPLAY_MILES,      CARACTER_3);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,   CARACTER_4);
        DisplayDigito7Segmentos(DISPLAY_DECENAS	,   CARACTER_0);
        if(f_DisplayIntermitente500ms)
            DisplayDigito7Segmentos(DISPLAY_UNIDADES,   CARACTER_GRADO);
        break;
    case 2:
        if(f_DisplayIntermitente500ms)
        {
            DisplayDigito7Segmentos(DISPLAY_MILES,      CARACTER_3);
            DisplayDigito7Segmentos(DISPLAY_CENTENAS,   CARACTER_4);
            DisplayDigito7Segmentos(DISPLAY_DECENAS	,   CARACTER_0);        
            DisplayDigito7Segmentos(DISPLAY_UNIDADES,   CARACTER_GRADO);
        }
        break;
    }    
}

void DisplayPizzamasterCountdown(void)
{
    DisplayHHMM(TimerPizzamaster, 0);
}

void DisplayTempHyPT1000(void)
{
//Para visualizar temperatura PT1000 y  Compensada (centro horno)            
    if(f_DisplayIntermitente1s)
    {
        int2BCD(TemperaturaHorno);
        DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_h);
        DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS, centenas);                
        DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,  decenas);
        DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES, unidades);
        
    }
    else
    {
        int2BCD(TemperaturaPT1000);
        DisplayDigito7Segmentos(DISPLAY_HORAS_MILES,CARACTER_P);
        DisplayDigito7Segmentos(DISPLAY_HORAS_CENTENAS, centenas);                
        DisplayDigito7Segmentos(DISPLAY_HORAS_DECENAS,  decenas);
        DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES, unidades);
    }
}

void DisplayPizzamasterStop(void)
{
        DisplayDigito7Segmentos(DISPLAY_MILES,      CARACTER_S);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,   CARACTER_t);
        DisplayDigito7Segmentos(DISPLAY_DECENAS	,   CARACTER_O);
        DisplayDigito7Segmentos(DISPLAY_UNIDADES,   CARACTER_P);
}

void DisplayAvisador(void)
{
    if(TiempoAviso<10)
    {
        char2BCD(SegundosAviso);
        DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
        DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
        char2BCD(TiempoAviso);
        DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_GUION_BAJO);
        DisplayDigito7Segmentos(DISPLAY_MILES,unidades);

        f_Punto=0;

    }
    else
    {
        f_PuntoIntermitente=1;
        DisplayHHMM(TiempoAviso,HORA_FIJA);
        f_PuntoIntermitente=0;
    }                    

    if(f_DisplayIntermitente1s)
        SetLED(LED_AVISADOR);
}

void StopCalentamientoPizzamaster(uint8_t time)
{
	f_Calentando=0;   // Activa el periodo de OFF en la histeresis
    TimerCalentamientoPizzamasterON=0;
    TimerCalentamientoPizzamasterOFF=85;//60;
    
}

void IniCalentamientoPizzamaster(uint8_t time)
{
    f_Calentando=1;
    TimerCalentamientoPizzamasterOFF=0;
    if (f_PrimerCorte && (LvlAtenuacion1erPico >= LVL_ATENUACION)/*!TimerAtenuarPrimerPico*/)
        TimerCalentamientoPizzamasterON=90;//60;
}

void ControlTemperaturaPizzamasterX(void)
{     
    if (f_PizzamasterON)
    {
 
      uint16_t TempConsignaPM;
      
      if(ModeloHorno == HORNO_H600)
      {
        TempConsignaPM = TEMPERATURA_CONSIGNA_PIZZAMASTER_H600;
      }
      else
      {
        TempConsignaPM = TEMPERATURA_CONSIGNA_PIZZAMASTER_HK;
      }

        if (!f_PuertaCerrada && f_PrimerCorte && (LvlAtenuacion1erPico >= LVL_ATENUACION)/*!TimerAtenuarPrimerPico*/)
        {
            TimerCalentamientoPizzamasterON = 30;
            TimerCalentamientoPizzamasterOFF = 0;
            LvlAtenuacion1erPico = 0;
        }        
      
        if (f_Calentando==0)
        {
            if (!TimerCalentamientoPizzamasterOFF && (TemperaturaHorno<(TempConsignaPM+2))|| !f_PrimerCorte)
            {
                    if (LvlAtenuacion1erPico < LVL_ATENUACION)
                    {                        
                        IniCalentamientoPizzamaster(70);
                    }
                    else
                    {
                        IniCalentamientoPizzamaster(30);
                    }
            }
        }
        else
        {
            //Precalentamiento
            if( (!f_PrimerCorte || (LvlAtenuacion1erPico < LVL_ATENUACION)) && (TemperaturaHorno>=(TempConsignaPM - Atenuacion1erPico[LvlAtenuacion1erPico])) )
            {
                f_PrimerCorte=1;
                if (LvlAtenuacion1erPico < LVL_ATENUACION)
                {
                    LvlAtenuacion1erPico++;
                    StopCalentamientoPizzamaster(45);
                }
                else
                    StopCalentamientoPizzamaster(30);
            }
            
            //En estabilización
            if (!TimerCalentamientoPizzamasterON && (TemperaturaHorno>(TempConsignaPM-InerciaCalentamientoPM)) && f_PrimerCorte && (LvlAtenuacion1erPico >= LVL_ATENUACION))
            {                    
                StopCalentamientoPizzamaster(30);
            }                        
            
            if (f_PrimerCorte)                  //Funcionamiento normal del Pictograma de calentamiento
                SetLED(LED_CALENTAMIENTO);
        }
        //}
    }
    
    //Detección apertura y cierre de la puerta
    if (f_PuertaCerrada != f_PuertaCerradaPrev)
    {
        if (f_PuertaCerrada && (PasosPizzamaster>1) && (PasosPizzamaster<4))
        {
            f_CierrePuertePizzamaster = 1;
            DisplayContadorPizzamaster = 0;
        }
        f_PuertaCerradaPrev = f_PuertaCerrada;
    }
}

void Lamp1sX(void)
{      
    if (TimerRetardoLamp)
        --TimerRetardoLamp;
    
    if (!f_HoraNoValida && 
        ((EstadoReloj == EstadoReloj_NORMAL) || (EstadoReloj == EstadoReloj_PIZZAMASTER)) && 
        (NuevoEstadoEntradas !=  HORNO_OFF_H600) && 
        (NuevoEstadoEntradas !=  PIRO_H600) && 
        (NuevoEstadoEntradas !=  HYDROCLEAN_H600)&&
        (NuevoEstadoEntradas !=  HORNO_OFF_HK) &&
        (NuevoEstadoEntradas !=  PIRO_HK) && 
        (NuevoEstadoEntradas !=  HYDROCLEAN_HK))
        if (TimerLampara || f_LamparaPermanente)
        {
            RELE_BLOQUEO_PUERTA_ON;
            if(!f_LamparaPermanente)
                --TimerLampara;
        }
        else
        {       
            RELE_BLOQUEO_PUERTA_OFF;
            if (f_LamparaCocinado)
                ResetLampX();
        }           
}

void LampX(uint8_t Teclado)
{    
    if ((Teclado == TECLA_OK) && !f_HoraNoValida && ((EstadoReloj == EstadoReloj_NORMAL) || (EstadoReloj == EstadoReloj_PIZZAMASTER)) && (NuevoEstadoEntradas !=  HORNO_OFF_H600) && (NuevoEstadoEntradas !=  PIRO_H600) && (NuevoEstadoEntradas !=  HYDROCLEAN_H600) && (NuevoEstadoEntradas !=  HORNO_OFF_HK) && (NuevoEstadoEntradas !=  PIRO_HK) && (NuevoEstadoEntradas !=  HYDROCLEAN_HK))
    {
        if (((NuevoEstadoEntradas ==  PIZZAMASTER_H600) || (NuevoEstadoEntradas ==  PIZZAMASTER_HK))&& (PasosPizzamaster == 3) && !f_Avisando)
        {
            //Tecla OK en pizzamaster luego del precalentamiento
            f_LamparaCocinado = !f_LamparaCocinado;
            
            if (f_LamparaCocinado)
            {                
                TimerLampara = TIMEOUT_LUZ_COC_PM;
            }
            else
                ResetLampX();            
        }
        else
            if((NuevoEstadoEntradas !=  PIZZAMASTER_H600) && (NuevoEstadoEntradas !=  PIZZAMASTER_HK))
            {
                //Tecla OK en cualquier cocinado que no sea Pizzamaster y Pirolisis
                if (f_LamparaCocinado)
                {
                    TimerLampara = 0;
                    f_LamparaCocinado = 0;
                    f_LamparaPermanente = 1;
                }
                f_LamparaPermanente = !f_LamparaPermanente;
                if (!f_LamparaPermanente)
                    ResetLampX();
            }
    }   
    
    if (!f_HoraNoValida && (EstadoReloj == EstadoReloj_NORMAL) && (NuevoEstadoEntradas !=  HORNO_OFF_H600) && (NuevoEstadoEntradas !=  PIRO_H600) && (NuevoEstadoEntradas != PIZZAMASTER_H600) && (NuevoEstadoEntradas !=  HORNO_OFF_HK) && (NuevoEstadoEntradas !=  PIRO_HK) && (NuevoEstadoEntradas != PIZZAMASTER_HK)&& (NuevoEstadoEntradas !=  HYDROCLEAN_H600)&& (NuevoEstadoEntradas !=  HYDROCLEAN_HK))
    {
        if (!f_PuertaCerrada)
        {
            if (!f_LamparaPuerta)
                TimerLampara = TIMEOUT_LUZ_PUERTA;
            f_LamparaPuerta = 1;
        }
        else if (f_LamparaPuerta)
        {
            f_LamparaPuerta = 0;
            f_LamparaPermanente = 0;
            f_LamparaCocinado = 0;
            TimerLampara = 0;       
        }
    }
       
    if ((f_ReleON || f_ECO_OFF) && (NuevoEstadoEntradas !=  HORNO_OFF_H600) && (NuevoEstadoEntradas !=  PIRO_H600) && (NuevoEstadoEntradas !=  HYDROCLEAN_H600) && (NuevoEstadoEntradas != PIZZAMASTER_H600) && (NuevoEstadoEntradas != PIZZAMASTER_HK) && (NuevoEstadoEntradas !=  HORNO_OFF_HK) && (NuevoEstadoEntradas !=  PIRO_HK)&& (NuevoEstadoEntradas !=  HYDROCLEAN_HK))
    {
        //Lampara encendida durante 60s para cualquier cocinado que no sea Pizzamaster y Pirolisis
        if (!f_LamparaCocinado && (TimerContadorTiempoON == 2)/*&& !f_LamparaCocinado_inicial*/)
        {
            f_LamparaCocinado = 1;
            TimerLampara = TIMEOUT_LUZ_COCINADO;      
        } 
    }
}

void ResetLampX(void)
{    
    f_LamparaCocinado = 0;
    if (f_LamparaPermanente)
        f_LamparaPermanente = 0;
    TimerLampara = 0;
    TimerRetardoLamp = RETARDO_LUZ_COCINADO;
    RELE_BLOQUEO_PUERTA_OFF;
}

#endif

void ControlTemperaturaX(void) 
	{
		uint8_t c;

#if (!defined(COMPILAR_HLB820) && !defined(COMPILAR_SINTURBO))
		if (f_ReleON)
		{
#ifdef COMPILAR_SABBAT
            if((FuncionCocinado==SABBAT_DEFROST_O_CHEF_H600)||(FuncionCocinado==SABBAT_DEFROST_O_CHEF_HK))
            {
                ControlTemperaturaSabbatX();
            }
            else
#endif
#ifdef COMPILAR_PIZZAMASTER
            if ((FuncionCocinado==PIZZAMASTER_H600) || (FuncionCocinado==PIZZAMASTER_HK))
            {   
                ControlTemperaturaPizzamasterX();
            }
            else                
#endif                
			if ((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)||(TemperaturaConsignaHorno<50)){f_Calentando=0;}
			else //hace la histeresis de la temperatura programada
			{
				if (f_Calentando==0)
				{ // en periodo de OFF, elementos calefactores apagados
					//if (TemperaturaHorno<TemperaturaConsignaHorno-InerciaCalentamiento-Histeresis/8)
					if (((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8)&&f_NuevaTemperaturaInferior)||((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8)&&!f_NuevaTemperaturaInferior&&(TiempoConmutacion==0)))
					{
						f_Calentando=1;   // Activa el periodo de ON en la histeresis
						//si hay una pirolisis en curso se ha de ciclar de manera que salgan picos y valles
						//pronunciados, ya que es mejor para la temperatura de las puertas y otras partes del horno
						//Por eso cuando hay una pirolisis en curso no se pone a cero el flag
						//if(TimerPirolisis==0)
						if(!f_PirolisisON)
							f_NuevaTemperaturaInferior=0;
						TiempoConmutacion=5;//esto se pone para limitar las conmutaciones del rele
						Histeresis=HISTERESIS;
					}
				}
				else
				{	// En periodo de ON. Elementos calefactores conectados
					//if (TemperaturaHorno>TemperaturaConsignaHorno-InerciaCalentamiento+Histeresis/8)
					//if (((TemperaturaHorno>(TemperaturaConsignaHorno+(Histeresis/8)-InerciaCalentamiento-SupresionPicoInicial))&&f_NuevaTemperaturaSuperior)||
					//	((VariacionTemperatura>0)&&!f_NuevaTemperaturaSuperior))//U221-U222-U223-U224
					if (((TemperaturaHorno>(TemperaturaConsignaHorno+(Histeresis/8)-InerciaCalentamiento-SupresionPicoInicial))	&& f_NuevaTemperaturaSuperior && (FuncionCocinado!=TURBO_H600)&&(FuncionCocinado!=TURBO_HK)NO_MPZZ(&&(FuncionCocinado!=ECO2_HK))&&(FuncionCocinado!=ECO1_HK)) ||
						((TemperaturaHorno>(TemperaturaConsignaHorno+(Histeresis/8)-InerciaCalentamiento))						&& f_NuevaTemperaturaSuperior &&((FuncionCocinado==TURBO_H600)||(FuncionCocinado==TURBO_HK)NO_MPZZ(||(FuncionCocinado==ECO2_HK))||(FuncionCocinado==ECO1_HK)))||
						((VariacionTemperatura>1)&&!f_NuevaTemperaturaSuperior&&(TemperaturaConsignaHorno<=170))||
						((VariacionTemperatura>2)&&!f_NuevaTemperaturaSuperior&&(TemperaturaConsignaHorno>170 )))
				 	{
//				 		if(RetardoDesconexionCalentamiento){RetardoDesconexionCalentamiento--;}
//						else 
                        if(TiempoConmutacion){}//esto se pone para limitar las conmutaciones del rele
						else
						{
				 			f_Calentando=0;   // Activa el periodo de OFF en la histeresis
							//si hay una pirolisis en curso se ha de ciclar de manera que salgan picos y valles
							//pronunciados, ya que es mejor para la temperatura de las puertas y otras partes del horno
							//Por eso cuando hay una pirolisis en curso no se pone a cero el flag
							//if(TimerPirolisis==0)
							TemperaturaMinMedida=0xFFFF;
                            TiempoConmutacion=10;
							if(!f_PirolisisON)
								f_NuevaTemperaturaSuperior=0;//ya se ha alcanzado la nueva temperatura de consigna.
				 			Histeresis=HISTERESIS;
							if(!f_PrimerCorte)
							{
								f_PrimerCorte=1;
							}
						}
#ifdef COMPILAR_OLD_CHEF
                                                if((f_chef)&&(PasosChef==3)){f_BeepPrecalentamiento = 1;}
#endif
				 	}
                    if((!f_HydrocleanON)&&(!f_PirolisisON)
#ifndef COMPILAR_CHEF
                    &&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_H600)&&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_HK) // No se activa el LED de calentamiento en Sabbat o Defrost
                        //OJO: En cheff no se debe prender??
#endif
#ifdef COMPILAR_OLD_CHEF
                      ||((f_chef)&&((PasosChef==3)||(f_CocinadoChef)))
#endif
                    )SetLED(LED_CALENTAMIENTO);
				}
			}
		}

		if (f_ShowRoom                                                      ||
#ifdef COMPILAR_PIROLISIS
            BloqueoPuerta.Fallo                                             ||  // Fallo en el circuito de bloqueo durante el bloqueo
            (f_PirolisisON && (!BloqueoPuerta.Cerrado || !TimerPirolisis))  ||  //Esperar puerta bloqueada y duración seleccionada antes de calentar en una pirolisis 
#endif
            f_ShowRoom                                                      ||
            f_FinProgramacionDuracion                                       ||
            f_FinProgramacionFin                                            ||
            f_HoraNoValida                                                  ||
            f_AbrirReleBloqueoTeclado                                       ||
            f_FinHydroClean                                                 ||
            f_FinPirolisis                                                  ||
            f_ECO_OFF                                                       ||
#ifdef COMPILAR_CHEF
            f_ReleOFFChef                                                   ||
#endif
            (SegundosRetardoCocinado>0)                                     ||
            (MinutosRetardoCocinado>0))
        {
            RELE_PRINCIPAL_OFF;
            f_PausaTouchPrincipal=0;
        }
		else
#ifdef COMPILAR_PIZZAMASTER
        {
            if ((FuncionCocinado==TURBO_H600) || 
                (FuncionCocinado==TURBO_HK) ||
                (FuncionCocinado==ECO1_H600) || 
                (FuncionCocinado==ECO1_HK) || 
                (FuncionCocinado==SABBAT_DEFROST_O_CHEF_H600) || 
                (FuncionCocinado==SABBAT_DEFROST_O_CHEF_HK) || 
                (FuncionCocinado==PIRO_H600) ||
                (FuncionCocinado==PIRO_HK) || 
                (FuncionCocinado==HORNO_OFF_H600)  || // Prender M.Turbo en precalentamiento y en STANDBY para que no consuma el RELE! (es normalmente cerrado)
                (FuncionCocinado==HORNO_OFF_HK) ||
               ((FuncionCocinado==PIZZAMASTER_HK) && (PasosPizzamaster == 1) && (TemperaturaHorno<300)))
//                 || ((FuncionCocinado==PIZZAMASTER) && f_PizzamasterON && (PasosPizzamaster==1 )) ) 
            {
                RELE_PRINCIPAL_ON;
                f_PausaTouchPrincipal=1;
            }
            else
            {
                RELE_PRINCIPAL_OFF;
                f_PausaTouchPrincipal=0;
            }
        }
#else
        {
            RELE_PRINCIPAL_ON;
            f_PausaTouchPrincipal=1;
        }			
#endif

		//U225
		//Esto se pone para que el primer calentamiento que se realiza se haga de una forma más pausada y asi no aumente tanto la diferencia entre la temperatura
		//del centro del horno y la que lee la sonda. Así se pretende evitar los picos que aparecen en los calentamientos iniciales.
		//if(f_NuevaTemperaturaSuperior && !f_PirolisisON && f_Calentando && (FuncionCocinado!=ECO1_H600) && (FuncionCocinado!=ECO2_H600) && (FuncionCocinado==ECO2_H600))
		if(f_NuevaTemperaturaSuperior && !f_PirolisisON && f_Calentando && ((FuncionCocinado==TURBO_H600) || (FuncionCocinado==TURBO_HK)))
		{
			//TimerRetardoCalentamiento++;
			if(TimerRetardoCalentamiento>(TiempoCalentado+TiempoEsperaCalentando)){f_RetardoCalentamiento=0;TimerRetardoCalentamiento=0;}
			else if(TimerRetardoCalentamiento>TiempoCalentado){f_RetardoCalentamiento=1;}
		}
		else{f_RetardoCalentamiento=0;TimerRetardoCalentamiento=0;}

		if ((f_Calentando==0) || 
            (f_ShowRoom) || 
            (!f_ReleON) ||
            (!f_PuertaCerrada && f_PirolisisON)|| 
            (f_Hydro_OFF)||
#ifdef COMPILAR_CHEF
            f_ReleOFFChef ||
#endif
            ((ProgramaPiro==3)&&(TimerPirolisis<(15*60)))
            SOLO_MPZZ(|| (f_ModoECO_ON && f_ECO_OFF))
            SOLO_MPZZ(|| f_PizzamasterPreInicio) 
            )
		{
            RELE_CALOR_OFF;
            f_PausaTouchCalor=0;
        }
		else
#ifdef COMPILAR_PIZZAMASTER
            if (((TemperaturaPT1000>300) && TimerMaxTemp) && ((FuncionCocinado == TURBO_H600) || (FuncionCocinado == TURBO_HK))) /* ||  (FuncionCocinado == PIZZAMASTER_HK)))*/
            {
                RELE_CALOR_OFF;
                f_PausaTouchCalor=0;
                --TimerMaxTemp;                
            }
            else
#endif
                {
                    SOLO_MPZZ(TimerMaxTemp = 60000/BASE_TIEMPOS;)
                    RELE_CALOR_ON;
                    f_PausaTouchCalor=1;
                }

        ////// Control del ventilador de refrigeracion ///////
        static uint8_t PausaRefrigeracion=2000/BASE_TIEMPOS;
        if (PausaRefrigeracion)				PausaRefrigeracion--;
        if (PausaRefrigeracion)				f_ReleRefrigeracionON=0;else			//Después de reset no activar la refrigeración, hay que dar tiempo a leer la temperatura
#ifdef COMPILAR_PIROLISIS            
        if (BloqueoPuerta.TiempoMotorActivo)f_ReleRefrigeracionON=0;else			//El relé de refrigeración y el de bloqueo no se pueden activar a la vez porque la fuente no puede dar tanta corriente
#endif
#ifdef COMPILAR_GAS_ETRON
        if ((FuncionCocinado==PRE_GAS) || (FuncionCocinado==HORNO_ON_GAS))          //El relé de refrigeración siempre activo en funciones de Gas
            f_ReleRefrigeracionON=1;
        else  
#endif
        if (TemperaturaHorno>95)			f_ReleRefrigeracionON=1;else			//Si está caliente --> refrigerar
        if (TimerTestRefrigeracion>0)		f_ReleRefrigeracionON=1;else			//Si está hacindo el test de ventilador --> refrigerar            
        if(((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK))		//Si el conmutador no está en 0
                && !f_HoraNoValida 													//y el horno ha sido puesto en hora
                && !f_ShowRoom														//y no está en modo showroom
                && !f_AbrirReleBloqueoTeclado 										//y el horno no ha sido bloqueado con el conmutador a 0
                && !f_HydrocleanON													//y no está en función hydroclean
#ifdef COMPILAR_PIROLISIS                    
                && !(f_PirolisisON && (!BloqueoPuerta.Cerrado || !TimerPirolisis))	//y no está esperando que se bloquee la puerta y seleccione la duración en una pirolisis
                && !f_FinPirolisis 													//y no está esperando que pasen el conmutador de piro a 0
#ifdef COMPILAR_CHEF                                                            //y en función Chef NO se encuentra fuera de precalentado, cocinando o volteo
            && (!f_RefrigOFFChef)
#endif                           
                && !BloqueoPuerta.Fallo                                             //y no ha habido un fallo del circuito de bloqueo
#endif
#ifdef COMPILAR_PIZZAMASTER
                && (FuncionCocinado!=PIZZAMASTER_H600) && (FuncionCocinado!=PIZZAMASTER_HK)
#endif
                && !f_FinProgramacionDuracion && !f_FinProgramacionFin 				//y no ha terminado la función por tiempo
                && !MinutosRetardoCocinado && !SegundosRetardoCocinado)				//y no hay inicio diferido
            f_ReleRefrigeracionON=1;												//si se cumple todo (es decir, está la función activa) entonces activar refrigeración
#ifdef COMPILAR_PIZZAMASTER
        else if ((((FuncionCocinado==PIZZAMASTER_H600) || (FuncionCocinado==PIZZAMASTER_HK))&& (PasosPizzamaster > 0) && (PasosPizzamaster < 4)) || f_PizzaMasterCooldownON)
            f_ReleRefrigeracionON=1;
#endif            
        else if (TemperaturaHorno<90)												//Cuando la temperatura baja de 90 dejar de refrigerar
            f_ReleRefrigeracionON=0;
    
        if 	(f_ReleRefrigeracionON)	{RELE_VENTILADOR_ON; f_PausaTouchRefrigeracion=1;}
        else						{RELE_VENTILADOR_OFF;f_PausaTouchRefrigeracion=0;}        

		//TemperaturaPromedioHorno+=TemperaturaHorno;
		//NumeroSumasTemperatura++;
		if(++TimerVariacionTemperatura>(1000/BASE_TIEMPOS))
		{
	//		TimerInercia=0;
	//		if (TimeoutInercia)
	//			TimeoutInercia--;
	//		else
	//		{
	//
	//			InerciaCalentamiento=(TemperaturaHorno>TemperaturaHornoAnterior[1])?(TemperaturaHorno-TemperaturaHornoAnterior[1]-1):0;
	//			if (InerciaCalentamiento>10)
	//				InerciaCalentamiento=10;
	//
	//			if(f_PrimerCorte){InerciaCalentamiento*=2;TimeoutInercia=10;}
	//			else			 {TimeoutInercia=30;}
	//
	//			TemperaturaHornoAnterior[1]=TemperaturaHornoAnterior[0];
	//			TemperaturaHornoAnterior[0]=TemperaturaHorno;
	//			if (Histeresis)
	//				Histeresis--;
	//		}
			//TemperaturaPromedioHorno/=NumeroSumasTemperatura;
			TimerVariacionTemperatura=0;
			//VariacionTemperatura=TemperaturaPromedioHorno-TemperaturaHornoAnterior[1];
			//TemperaturaHornoAnterior[1]=TemperaturaHornoAnterior[0];
			//TemperaturaHornoAnterior[0]=TemperaturaPromedioHorno;

			//TemperaturaPromedioHorno=0;
			//NumeroSumasTemperatura=0;
			if (Histeresis)
			Histeresis--;
		}

		if(++TimerInercia>(4000/BASE_TIEMPOS))
		{
			TimerInercia=0;
			if((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==HYDROCLEAN_HK)||(FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==HYDROCLEAN_H600)||
			(FuncionCocinado==PIRO_H600)||(FuncionCocinado==PIRO_HK))
			{
			if (TemperaturaHornoInercia)//La primera vez que se calcula la inercia TemperaturaHornoInercia vale 0 y sale una inercia muy grande que estropea el algoritmo de regulación, con esto se evita (el relé hace RRRRRRRR si después de reset está caliente el horno)
				InerciaCalentamiento=TemperaturaHorno-TemperaturaHornoInercia;
			TemperaturaHornoInercia=TemperaturaHorno;
			}
			else{InerciaCalentamiento=0;}

		}
	///////U221-U222-U223-U224
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	///////////////////////////////////////////////// TIEMPO EXTRA TURBO H600	/////////////////////////////////////////////////
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//		if((FuncionCocinado==TURBO_H600)||(FuncionCocinado==DEFROST_H600)||(FuncionCocinado==ECO1_H600)||(FuncionCocinado==ECO2_H600))
//		{
//			if(++TimerSupresionPicoInicial>(1000/BASE_TIEMPOS))
//			{
//				TimerSupresionPicoInicial=0;
//				if(f_NuevaTemperaturaSuperior && f_Calentando && f_AumentarRetardoDesconexion)
//				{
//					//if(RetardoDesconexionCalentamiento<MAXIMO_RETARDO_TURBO_HK)RetardoDesconexionCalentamiento+=INCREMENTO_RETARDO_TURBO_HK;
//					for(c=0;c<sizeof(TiempoHornoON_TurboH600);c++)
//					{
//						if(TimerContadorTiempoON<TiempoHornoON_TurboH600[c])break;
//					}
//					RetardoDesconexionCalentamiento=TiempoRetardoDesconexion_TurboH600[c];
//				}
//			}
//	//		SupresionPicoInicial=0;
//		}
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	///////////////////////////////////////////////// SUPRESION PICOS ESTATICOS 	/////////////////////////////////////////
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		else if((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==HYDROCLEAN_HK)||(FuncionCocinado==PIRO_HK)NO_MPZZ(||(FuncionCocinado==ECO2_HK))||(FuncionCocinado==ECO1_HK))
		{
			//f_AumentarRetardoDesconexion=0;
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ESTATICO_HK)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(SupresionPicoInicial<MAXIMA_SUPRESION_ESTATICO_HK){SupresionPicoInicial++;}
				}
				else{SupresionPicoInicial=0;}
			}
		}
		else if(NO_MPZZ((FuncionCocinado==ECO2_H600)||)(FuncionCocinado==ECO1_H600))
		{
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ECO_H600)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(TemperaturaConsignaHorno<=155)
					{
						if(SupresionPicoInicial<35)SupresionPicoInicial++;
					}
					else if((TemperaturaConsignaHorno>155)&&(TemperaturaConsignaHorno<=175))
					{
						if(SupresionPicoInicial<20)SupresionPicoInicial++;
					}
					else if(TemperaturaConsignaHorno>175)
					{
						if(SupresionPicoInicial<13)SupresionPicoInicial++;
					}
				}
				else{SupresionPicoInicial=0;}
			}

		}
		else if((FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==HYDROCLEAN_H600)||(FuncionCocinado==PIRO_H600))
		{
			//f_AumentarRetardoDesconexion=0;
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ESTATICO_H600)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					//if(SupresionPicoInicial<MAXIMA_SUPRESION_ESTATICO_H600){SupresionPicoInicial++;}//U222
					for(c=0;c<sizeof(TiempoCompensacionPicoInicial);c++)
					{
						if(TimerContadorTiempoON<=TiempoCompensacionPicoInicial[c])break;
					}
					if(SupresionPicoInicial<(MAXIMA_SUPRESION_ESTATICO_H600-c)){SupresionPicoInicial++;}
	                else{SupresionPicoInicial=(MAXIMA_SUPRESION_ESTATICO_H600-c);}
				}
				else{SupresionPicoInicial=0;}
			}
		}
//		else if((FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO1_H600))
//		{
//			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ECO_H600)
//			{
//				TimerSupresionPicoInicial=0;
//				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
//				{
//					if(TimerContadorTiempoON>650)
//					{
//						if(SupresionPicoInicial>7){SupresionPicoInicial-=2;}
//					}
//					else if(SupresionPicoInicial<MAXIMA_SUPRESION_ECO_H600){SupresionPicoInicial++;}
//				}
//				else{SupresionPicoInicial=0;}
//			}
//		}
	    else{SupresionPicoInicial=0;}
	#else   // CASO COMPILAR_HLB820 DEFINIDO  Y PARA EL CASO COMPILAR_SINTURBO
		if (f_ReleON)
		{
			if ((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)||(TemperaturaConsignaHorno<50)){f_Calentando=0;}
			else //hace la histeresis de la temperatura programada
			{
				if (f_Calentando==0)
				{ // en periodo de OFF, elementos calefactores apagados
					//if (TemperaturaHorno<TemperaturaConsignaHorno-InerciaCalentamiento-Histeresis/8)
					if((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==HYDROCLEAN_HK)||(FuncionCocinado==PIRO_HK)||(FuncionCocinado==ECO2_HK))
					{
						if (((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8-SupresionPicoInicial)&&f_NuevaTemperaturaInferior)||((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8-SupresionPicoInicial)&&(VariacionTemperatura<0)&&!f_NuevaTemperaturaInferior))
						{
							f_Calentando=1;   // Activa el periodo de ON en la histeresis
							//si hay una pirolisis en curso se ha de ciclar de manera que salgan picos y valles
							//pronunciados, ya que es mejor para la temperatura de las puertas y otras partes del horno
							//Por eso cuando hay una pirolisis en curso no se pone a cero el flag
							//if(TimerPirolisis==0)
							if(!f_PirolisisON)
								f_NuevaTemperaturaInferior=0;
							Histeresis=HISTERESIS;
						}
					}
					else
					{
						if (((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8)&&f_NuevaTemperaturaInferior)||((TemperaturaHorno<TemperaturaConsignaHorno-Histeresis/8)&&(VariacionTemperatura<0)&&!f_NuevaTemperaturaInferior))
						{
							f_Calentando=1;   // Activa el periodo de ON en la histeresis
							//si hay una pirolisis en curso se ha de ciclar de manera que salgan picos y valles
							//pronunciados, ya que es mejor para la temperatura de las puertas y otras partes del horno
							//Por eso cuando hay una pirolisis en curso no se pone a cero el flag
							//if(TimerPirolisis==0)
							if(!f_PirolisisON)
								f_NuevaTemperaturaInferior=0;
							Histeresis=HISTERESIS;
						}
					}
				}
				else
				{	// En periodo de ON. Elementos calefactores conectados
					//if (TemperaturaHorno>TemperaturaConsignaHorno-InerciaCalentamiento+Histeresis/8)
					//if (((TemperaturaHorno>(TemperaturaConsignaHorno+(Histeresis/8)-InerciaCalentamiento-SupresionPicoInicial))&&f_NuevaTemperaturaSuperior)||
					//	((VariacionTemperatura>0)&&!f_NuevaTemperaturaSuperior))//U221-U222-U223-U224
					if (((TemperaturaHorno>(TemperaturaConsignaHorno+(Histeresis/8)-InerciaCalentamiento-SupresionPicoInicial))	&& f_NuevaTemperaturaSuperior)  ||
						((VariacionTemperatura>0)&&!f_NuevaTemperaturaSuperior))
					{
						//if(RetardoDesconexionCalentamiento){f_AumentarRetardoDesconexion=0;RetardoDesconexionCalentamiento--;}//U221-U222-U223-U224
						//else
						{
							f_Calentando=0;   // Activa el periodo de OFF en la histeresis
							//si hay una pirolisis en curso se ha de ciclar de manera que salgan picos y valles
							//pronunciados, ya que es mejor para la temperatura de las puertas y otras partes del horno
							//Por eso cuando hay una pirolisis en curso no se pone a cero el flag
							//if(TimerPirolisis==0)
							if(!f_PirolisisON)
								f_NuevaTemperaturaSuperior=0;//ya se ha alcanzado la nueva temperatura de consigna.
							Histeresis=HISTERESIS;
							if(!f_PrimerCorte)
							{
								f_PrimerCorte=1;
							}
						}
					}
					//if((!f_HydrocleanON)&&(EstadoReloj!=EstadoReloj_PIROLISIS)&&(FuncionCocinado!=DEFROST_H600)&&(FuncionCocinado!=DEFROST_HK))SetLED(LED_CALENTAMIENTO);
					if((!f_HydrocleanON)&&(!f_PirolisisON)&&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_H600)&&(FuncionCocinado!=SABBAT_DEFROST_O_CHEF_HK))SetLED(LED_CALENTAMIENTO);
				}
			}
		}

		if (
            f_ShowRoom                          ||
#ifdef COMPILAR_PIROLISIS
            BloqueoPuerta.Fallo                                             ||  // Fallo en el circuito de bloqueo durante el bloqueo
            (f_PirolisisON && (!BloqueoPuerta.Cerrado || !TimerPirolisis))  ||  //Esperar puerta bloqueada y duración seleccionada antes de calentar en una pirolisis 
#endif                
            f_FinProgramacionDuracion           ||
            f_FinProgramacionFin                ||
            f_HoraNoValida                      ||
            f_AbrirReleBloqueoTeclado           ||
            f_FinHydroClean                     ||
            f_FinPirolisis                      ||
            f_ECO_OFF                           ||
            (SegundosRetardoCocinado>0)         ||
            (MinutosRetardoCocinado>0))
        {
            RELE_PRINCIPAL_OFF;
            f_PausaTouchPrincipal=0;
        }
		else
        {
            RELE_PRINCIPAL_ON;
            f_PausaTouchPrincipal=1;
        }   		


	//	//U225
	//	//Esto se pone para que el primer calentamiento que se realiza se haga de una forma más pausada y asi no aumente tanto la diferencia entre la temperatura
	//	//del centro del horno y la que lee la sonda. Así se pretende evitar los picos que aparecen en los calentamientos iniciales.
	//	//if(f_NuevaTemperaturaSuperior && !f_PirolisisON && f_Calentando && (FuncionCocinado!=ECO1_H600) && (FuncionCocinado!=ECO2_H600) && (FuncionCocinado==ECO2_H600))
	//	if(f_NuevaTemperaturaSuperior && !f_PirolisisON && f_Calentando && ((FuncionCocinado==TURBO_H600) || (FuncionCocinado==TURBO_HK)))
	//	{
	//		//TimerRetardoCalentamiento++;
	//		if(TimerRetardoCalentamiento>(TiempoCalentado+TiempoEsperaCalentando)){f_RetardoCalentamiento=0;TimerRetardoCalentamiento=0;}
	//		else if(TimerRetardoCalentamiento>TiempoCalentado){f_RetardoCalentamiento=1;}
	//	}
	//	else{f_RetardoCalentamiento=0;TimerRetardoCalentamiento=0;}

		//if ((f_Calentando==0) || f_ShowRoom || !f_ReleON || (!f_PuertaCerrada && f_PirolisisON)|| f_Hydro_OFF || f_RetardoCalentamiento){RELE_CALOR_OFF;}
		if ((f_Calentando==0) || f_ShowRoom || !f_ReleON ||(!f_PuertaCerrada && f_PirolisisON)|| f_Hydro_OFF||((ProgramaPiro==3)&&(TimerPirolisis<(15*60))))
		{RELE_CALOR_OFF;f_PausaTouchCalor=0;}
		else{RELE_CALOR_ON;f_PausaTouchCalor=1;}

	////// Control del ventilador de refrigeracion ///////
	static uint8_t PausaRefrigeracion=2000/BASE_TIEMPOS;
	if (PausaRefrigeracion)				PausaRefrigeracion--;
	if (PausaRefrigeracion)				f_ReleRefrigeracionON=0;else			//Después de reset no activar la refrigeración, hay que dar tiempo a leer la temperatura
#ifdef COMPILAR_PIROLISIS
    if (BloqueoPuerta.TiempoMotorActivo)f_ReleRefrigeracionON=0;else			//El relé de refrigeración y el de bloqueo no se pueden activar a la vez porque la fuente no puede dar tanta corriente
#endif        
	if (TemperaturaHorno>95)			f_ReleRefrigeracionON=1;else			//Si está caliente --> refrigerar
	if (TimerTestRefrigeracion>0)		f_ReleRefrigeracionON=1;else			//Si está hacindo el test de ventilador --> refrigerar
	if(((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK))		//Si el conmutador no está en 0
			&& !f_HoraNoValida 													//y el horno ha sido puesto en hora
	 		&& !f_ShowRoom														//y no está en modo showroom
			&& !f_AbrirReleBloqueoTeclado 										//y el horno no ha sido bloqueado con el conmutador a 0
			&& !f_HydrocleanON													//y no está en función hydroclean
#ifdef COMPILAR_PIROLISIS
            && !(f_PirolisisON && (!BloqueoPuerta.Cerrado || !TimerPirolisis))	//y no está esperando que se bloquee la puerta y seleccione la duración en una pirolisis
			&& !f_FinPirolisis 													//y no está esperando que pasen el conmutador de piro a 0
            && !BloqueoPuerta.Fallo                                             //y no ha habido un fallo del circuito de bloqueo
#endif
			&& !f_FinProgramacionDuracion && !f_FinProgramacionFin 				//y no ha terminado la función por tiempo
			&& !MinutosRetardoCocinado && !SegundosRetardoCocinado) 			//y no hay inicio diferido
        f_ReleRefrigeracionON=1;												//si se cumple todo (es decir, está la función activa) entonces activar refrigeración
	else if (TemperaturaHorno<90)												//Cuando la temperatura baja de 90 dejar de refrigerar
		f_ReleRefrigeracionON=0;

	if 	(f_ReleRefrigeracionON)	{RELE_VENTILADOR_ON; f_PausaTouchRefrigeracion=1;}
	else						{RELE_VENTILADOR_OFF;f_PausaTouchRefrigeracion=0;}

        
        
		TemperaturaPromedioHorno+=TemperaturaHorno;
		NumeroSumasTemperatura++;
		if(++TimerVariacionTemperatura>(1000/BASE_TIEMPOS))
		{
	//		TimerInercia=0;
	//		if (TimeoutInercia)
	//			TimeoutInercia--;
	//		else
	//		{
	//
	//			InerciaCalentamiento=(TemperaturaHorno>TemperaturaHornoAnterior[1])?(TemperaturaHorno-TemperaturaHornoAnterior[1]-1):0;
	//			if (InerciaCalentamiento>10)
	//				InerciaCalentamiento=10;
	//
	//			if(f_PrimerCorte){InerciaCalentamiento*=2;TimeoutInercia=10;}
	//			else			 {TimeoutInercia=30;}
	//
	//			TemperaturaHornoAnterior[1]=TemperaturaHornoAnterior[0];
	//			TemperaturaHornoAnterior[0]=TemperaturaHorno;
	//			if (Histeresis)
	//				Histeresis--;
	//		}
			TemperaturaPromedioHorno/=NumeroSumasTemperatura;
			TimerVariacionTemperatura=0;
			VariacionTemperatura=TemperaturaPromedioHorno-TemperaturaHornoAnterior[1];
			TemperaturaHornoAnterior[1]=TemperaturaHornoAnterior[0];
			TemperaturaHornoAnterior[0]=TemperaturaPromedioHorno;

			TemperaturaPromedioHorno=0;
			NumeroSumasTemperatura=0;
			if (Histeresis)
			Histeresis--;
		}

		if(++TimerInercia>(4000/BASE_TIEMPOS))
		{
			TimerInercia=0;
			if((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==HYDROCLEAN_HK)||(FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==HYDROCLEAN_H600)||
			(FuncionCocinado==PIRO_H600)||(FuncionCocinado==PIRO_HK))
			{
				InerciaCalentamiento=TemperaturaHorno-TemperaturaHornoInercia;
				TemperaturaHornoInercia=TemperaturaHorno;
			}
			else{InerciaCalentamiento=0;}

		}
	///////U221-U222-U223-U224
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	///////////////////////////////////////////////// TIEMPO EXTRA TURBO HK	/////////////////////////////////////////////////
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	if((FuncionCocinado==TURBO_HK)||(FuncionCocinado==DEFROST_HK)||(FuncionCocinado==ECO1_HK))
	//	{
	//		if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_TURBO_HK)
	//		{
	//			TimerSupresionPicoInicial=0;
	//			if(f_NuevaTemperaturaSuperior && f_Calentando && f_AumentarRetardoDesconexion)
	//			{
	//				if(RetardoDesconexionCalentamiento<MAXIMO_RETARDO_TURBO_HK)RetardoDesconexionCalentamiento+=INCREMENTO_RETARDO_TURBO_HK;
	//			}
	//		}
	//		SupresionPicoInicial=0;
	//	}
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	///////////////////////////////////////////////// SUPRESION PICOS ESTATICOS 	/////////////////////////////////////////
	//	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		if((FuncionCocinado==ESTATICO_HK)||(FuncionCocinado==HYDROCLEAN_HK)||(FuncionCocinado==PIRO_HK))
		{
			//f_AumentarRetardoDesconexion=0;
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ESTATICO_HK)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(!f_IncrementoTemperaturaCO2)
					{
						if(SupresionPicoInicial<MAXIMA_SUPRESION_ESTATICO_HK){SupresionPicoInicial++;}
					}
					else
					{
						if(SupresionPicoInicial<MAXIMA_SUPRESION_CO2_HK){SupresionPicoInicial++;}
					}
				}
				else if(SupresionPicoInicial){SupresionPicoInicial--;}
			}
		}
		else if((FuncionCocinado==ECO2_HK)||(FuncionCocinado==ECO1_HK))
		{
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ESTATICO_HK)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(SupresionPicoInicial<MAXIMA_SUPRESION_ECO_HK){SupresionPicoInicial++;}
				}
				else if(SupresionPicoInicial){SupresionPicoInicial--;}
			}
		}
		else if(FuncionCocinado==TURBO_HK)
		{
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_TURBO_HK)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(SupresionPicoInicial<MAXIMA_SUPRESION_TURBO_HK){SupresionPicoInicial++;}
				}
				else{SupresionPicoInicial=0;}
			}
		}
		else if((FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==HYDROCLEAN_H600)||(FuncionCocinado==PIRO_H600)||(FuncionCocinado==TURBO_H600))
		{
			//f_AumentarRetardoDesconexion=0;
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ESTATICO_H600)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					//if(SupresionPicoInicial<MAXIMA_SUPRESION_ESTATICO_H600){SupresionPicoInicial++;}//U222
					for(c=0;c<sizeof(TiempoCompensacionPicoInicial);c++)
					{
						if(TimerContadorTiempoON<=TiempoCompensacionPicoInicial[c])break;
					}
					if(SupresionPicoInicial<(MAXIMA_SUPRESION_ESTATICO_H600-c)){SupresionPicoInicial++;}
					else{SupresionPicoInicial=(MAXIMA_SUPRESION_ESTATICO_H600-c);}
				}
				else{SupresionPicoInicial=0;}
			}
		}
		else if((FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO1_H600))
		{
			if(++TimerSupresionPicoInicial>TIEMPO_INCREMENTO_ECO_H600)
			{
				TimerSupresionPicoInicial=0;
				if(f_NuevaTemperaturaSuperior && f_Calentando && !f_PirolisisON)
				{
					if(TimerContadorTiempoON>650)
					{
						if(SupresionPicoInicial>7){SupresionPicoInicial-=2;}
					}
					else if(SupresionPicoInicial<MAXIMA_SUPRESION_ECO_H600){SupresionPicoInicial++;}
				}
				else{SupresionPicoInicial=0;}
			}
		}
		else{SupresionPicoInicial=0;}
	#endif
	}
#endif
void Control1sX(void)
{
#ifdef COMPILAR_SABBAT
    Control1sSabbatX();
#endif
#ifdef COMPILAR_OLD_CHEF
    Control1sChefX();
#endif    
#ifdef COMPILAR_PIZZAMASTER
    Control1sPizzamasterX();
    Lamp1sX();
#endif     
    word2bytes w;
    w.UINT16=0;
  //HYDROCLEAN
#ifdef COMPILAR_PIROLISIS
    if(TiempoConmutacion)TiempoConmutacion--;
	//Esto se pone para que si después de haber alcanzado la temperatura de consigna y haberse estabilizado
	//se abre la puerta y baja mucha la temperatura del horno se empice a calentar de nuevo de manera estandar.
	if(!f_NuevaTemperaturaSuperior && !f_NuevaTemperaturaInferior && f_PrimerCorte &&
	((FuncionCocinado==TURBO_H600)||(FuncionCocinado==TURBO_HK)||(FuncionCocinado==ESTATICO_H600)||(FuncionCocinado==ESTATICO_HK)))
	{
		if(TemperaturaConsignaHorno>TemperaturaHorno)
		{
			if((TemperaturaConsignaHorno-TemperaturaHorno)>30)
			{
				f_NuevaTemperaturaSuperior=1;
				f_NuevaTemperaturaInferior=1;
			}
		}
	}

	if(f_NuevaTemperaturaSuperior && !f_PirolisisON && f_Calentando){TimerRetardoCalentamiento++;}
#endif
	if(TimerONHydroclean>0)			TimerONHydroclean--;
	else if(TimerOFFHydroclean>0)	TimerOFFHydroclean--;

	if(f_ShowRoom)
	{
		if(TimerMuestraDemo==0)
		{
			TimerMuestraDemo=60;
			TimerVisualizacion=TIMEOUT_VISUALIZACION_SHO;
			f_VisualizacionDemo=1;
		}
		TimerMuestraDemo--;
	}
	else{TimerMuestraDemo=0;}
#ifdef COMPILAR_OLD_CHEF
        if ((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)||f_HydrocleanON
            ||(FuncionCocinado==ECO1_H600)||(FuncionCocinado==ECO2_H600)||(FuncionCocinado==ECO1_HK)
              ||(FuncionCocinado==ECO2_HK)||(FuncionCocinado==PIRO_H600)||(FuncionCocinado==PIRO_HK))
        { ClrLED(LED_CHEF); f_chef = 0;}
#endif

	////// Control del ventilador de refrigeracion ///////
	f_ReleRefrigeracionON=0;
	if(TimerRefrigeracion) //La refrigeración después del cocinado es preponderante a los demas
	{
		TimerRefrigeracion--;
		f_ReleRefrigeracionON=1;
	}

#ifdef COMPILAR_PIROLISIS
	if(((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)) && !f_FinProgramacionDuracion && !f_FinProgramacionFin && !f_HoraNoValida && !f_AbrirReleBloqueoTeclado && !f_HydrocleanON
		&& (MinutosRetardoCocinado==0) && (SegundosRetardoCocinado==0) && !f_FinPirolisis SOLO_MPZZ(&& (FuncionCocinado!=PIZZAMASTER_H600) && (FuncionCocinado!=PIZZAMASTER_HK)))
#else
	if(((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
                    &&(FuncionCocinado!=HORNO_OFF_GAS)&&(FuncionCocinado==ESTATICO_H600)
#endif
                      ) && !f_HoraNoValida && !f_AbrirReleBloqueoTeclado && !f_HydrocleanON
#ifdef COMPILAR_CHEF //y en función Chef NO se encuentra configurando la receta
            && (!f_RefrigOFFChef)
#endif
		&& (MinutosRetardoCocinado==0) && (SegundosRetardoCocinado==0))
#endif
	{
	 	if(f_RetardoRefrigeracion)//el retardo de refrigeración está ACTIVADO
		{
			if(TimerHornoOFF<TIEMPO_MINIMO_HORNO_OFF) //si el horno ha estado apagado menos de una hora (3600s) la refirgeraciçon se activa al iniciar el cocinado
				TimerRetardoRefrigeracion=TIEMPO_RETARDO_REFRIGERACION+1;//se pone TIEMPO_RETARDO_REFRIGERACION+1 para forzar que active la refrigeración
			if(TimerRetardoRefrigeracion>(TIEMPO_RETARDO_REFRIGERACION))
				f_ReleRefrigeracionON=1;
			else
				TimerRetardoRefrigeracion++;
		}
		else//el retardo de refrigeración está DESACTIVADO y no hay una refrigeración de pirolisis.
	 		f_ReleRefrigeracionON=1;
	}
	else{TimerRetardoRefrigeracion=0;}

//#ifdef COMPILAR_PIZZAMASTER
//    if (!f_HoraNoValida && !f_AbrirReleBloqueoTeclado && !f_HydrocleanON && (FuncionCocinado==PIZZAMASTER))
//    {
//        if ((PasosPizzamaster > 0) && (PasosPizzamaster < 4))
//            f_ReleRefrigeracionON=1;
//        else
//            f_ReleRefrigeracionON=0;    //Se activa solo por control de temperatura
//    }
//#endif    

#ifdef COMPILAR_PIROLISIS	
	if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK) && !f_FinPirolisis && !f_FinProgramacionDuracion && !f_FinProgramacionFin SOLO_MPZZ(&& !f_PizzaMasterCooldownON && !f_PizzamasterPreInicio))//el horno está cocinando.
#else
	if((FuncionCocinado!=HORNO_OFF_H600)&&(FuncionCocinado!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
           &&(FuncionCocinado!=HORNO_OFF_GAS)&&(FuncionCocinado==ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS
           &&(FuncionCocinado!=HORNO_OFF_GAS)&&((FuncionCocinado==ESTATICO_H600))
#endif               
             )//el horno está cocinando.
#endif
	{
		f_EventoApagarHorno=1;
		//el tiempo máximo de refrigeración se alcanza con 45 o más minutos de cocinado.
		//45*60= 2700s. No contamos más de 2700s porque no es necesario
		if(f_ReleON || f_ECO_OFF)
		{
			//if(TimerContadorTiempoON<(45*60))
			if(TimerContadorTiempoON<0xFFFF)
				TimerContadorTiempoON++;
		}
	}
	else//se ha parado el cocinado.Tenemos que mirar el tiempo que ha estado cocinando y aplicar un tiempo
		//de refrigeración determinado
		// TIEMPO COCINADO		TIEMPO REFRIGERACION
		// 	5  - 10  -----------------	 5
		// 	10 - 20	 -----------------	 10
		// 	20 - 25	 -----------------	 15
		// 	25 - 35	 -----------------	 20
		// 	35 - 45	 -----------------	 25
		// 	>45		 -----------------	 30
	{
		if(f_EventoApagarHorno)
		{
			TimerHornoOFF=0;
			f_EventoApagarHorno=0;
#ifdef COMPILAR_PIZZAMASTER
            ResetLampX();
#endif                
#ifdef COMPILAR_PIROLISIS
			if(!f_RefrigeracionPiroON)
			{
#endif
#ifdef  COMPILAR_SABBAT
                if(f_EventoRefrigeracionSabbat)
                {
                    f_EventoRefrigeracionSabbat=0;
                    TimerRefrigeracion=(20*60);
                }
                else
                {
#endif

                    if((TimerContadorTiempoON>(5*60)) && (TimerContadorTiempoON<(10*60)))		TimerRefrigeracion=(5*60);
                    else if((TimerContadorTiempoON>=(10*60)) && (TimerContadorTiempoON<(20*60)))TimerRefrigeracion=(10*60);
                    else if((TimerContadorTiempoON>=(20*60)) && (TimerContadorTiempoON<(25*60)))TimerRefrigeracion=(15*60);
                    else if((TimerContadorTiempoON>=(25*60)) && (TimerContadorTiempoON<(35*60)))TimerRefrigeracion=(20*60);
                    else if((TimerContadorTiempoON>=(35*60)) && (TimerContadorTiempoON<(45*60)))TimerRefrigeracion=(25*60);
                    else if(TimerContadorTiempoON>=(45*60))
                    //PIROLISIS
                    {
    #if (defined(COMPILAR_PIROLISIS) || defined(COMPILAR_GAS)) || (defined(COMPILAR_GAS_ETRON))
                        if(f_PuertaCerrada)
    #endif
                            TimerRefrigeracion=(55*60);
    #if (defined(COMPILAR_PIROLISIS) || defined(COMPILAR_GAS)) || (defined(COMPILAR_GAS_ETRON))
                        else
                            TimerRefrigeracion=(30*60);
    #endif
                    }
#ifdef  COMPILAR_SABBAT
                }
#endif
#ifdef COMPILAR_PIROLISIS
			}
			else{f_RefrigeracionPiroON=0;}
#endif
		}
		//Este descuento de tiempo se pone para que si se hacen cocinados muy cortos y muy seguidos entre ellos
		//el tiempo se sume entre ellos.
		//if(TimerContadorTiempoON)
		//	TimerContadorTiempoON--;
		TimerContadorTiempoON=0;
#ifdef COMPILAR_PIROLISIS
		f_IncrementoTemperaturaCO2=0;
#endif
	}
//}
	//PIROLISIS	- HYDROCLEAN
#ifdef COMPILAR_PIROLISIS
	if(((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK) || !f_ReleON) && !f_PirolisisON && !f_HydrocleanON)
#else
	if(((FuncionCocinado==HORNO_OFF_H600)||(FuncionCocinado==HORNO_OFF_HK)
#ifdef COMPILAR_GAS
            ||(FuncionCocinado==HORNO_OFF_GAS)||(FuncionCocinado!=ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS_ETRON
            ||(FuncionCocinado==HORNO_OFF_GAS)||(FuncionCocinado==PRE_GAS)||(FuncionCocinado!=ESTATICO_H600)||(FuncionCocinado!=HORNO_ON_GAS)
#endif                
              || !f_ReleON) && !f_HydrocleanON)
#endif
	{
		if(TimerHornoOFF<TIEMPO_MINIMO_HORNO_OFF)
			TimerHornoOFF++;
	}
#ifdef COMPILAR_PIROLISIS
	//PIROLISIS
	//Contador del tiempo de pirolisis
	if(TimerPirolisis)
	{
		TimerPirolisis--;
		if(TimerPirolisis==0)
        {
			f_FinPirolisis=1;
			EstadoPirolisis=EstadoPirolisis_ESPERA_DESBLOQUEO;
			TimerRefrigeracion=(55*60);
			f_RefrigeracionPiroON=1;
			IniBeepAviso();
			if(LeerDatoEEPROM(CICLOS_PIROLISIS)<999)IncrementoDatoEEPROM(CICLOS_PIROLISIS);
        }
	}
    //Timer para forzar desbloquear la puerta en caso que aún la no se ha desbloqueado por temperatura luego de 1 hora
    if(TimerForzarDesbloqueoPuerta)
        TimerForzarDesbloqueoPuerta--;    
#endif

	//HYDROCLEAN
	if((f_HydrocleanON==1) && (TimerRefrigeracion==0))
		f_ReleRefrigeracionON=0;
	//ECO
	if(f_ModoECO_ON && (MinutosRetardoCocinado==0) && (SegundosRetardoCocinado==0))	{TimerModoEco++;}
	else																			{TimerModoEco=0;}
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
	if(RELE_VENTILADOR_IS_ON)
	{
		if(++TimerTestOcultoRefrigeracion>3600)
		{
			TimerTestOcultoRefrigeracion=0;
			if(LeerDatoEEPROM(TIEMPO_REFRIGERACION)<0xFFF)IncrementoDatoEEPROM(TIEMPO_REFRIGERACION);
		}
	}
	if(RELE_CALOR_IS_ON)
	{
		if(++TimerHorasCalor>3600)
		{
			TimerHorasCalor=0;
			if(LeerDatoEEPROM(HORAS_CALOR)<0xFFF)IncrementoDatoEEPROM(HORAS_CALOR);
		}
	}
	if(++TimerConexionRed>3600)
	{
		TimerConexionRed=0;
		if(LeerDatoEEPROM(TIEMPO_CONEXION_RED)<0xFFFF)IncrementoDatoEEPROM(TIEMPO_CONEXION_RED);
		else
		{
			GrabarDatoEEPROM(TIEMPO_CONEXION_RED,w);
			if(LeerDatoEEPROM(DESBORDAMIENTO_CONEXION_RED)<2)IncrementoDatoEEPROM(DESBORDAMIENTO_CONEXION_RED);
		}
	}
	if((EstadoEntradas!=HORNO_OFF_H600)&&(EstadoEntradas!=HORNO_OFF_HK)
#ifdef COMPILAR_GAS
           &&(EstadoEntradas!=HORNO_OFF_GAS)&&(EstadoEntradas==ESTATICO_H600)
#endif
#ifdef COMPILAR_GAS_ETRON
           &&(EstadoEntradas!=HORNO_OFF_GAS)&&((EstadoEntradas==ESTATICO_H600) || (FuncionCocinado==PRE_GAS) || (FuncionCocinado==HORNO_ON_GAS))
#endif
             )
//	if(EstadoEntradas!=HORNO_OFF)
	{
		if(++TimerHorasActivacion>3600)
		{
			TimerHorasActivacion=0;
			if(LeerDatoEEPROM(HORAS_ACTIVACION)<0xFFF)IncrementoDatoEEPROM(HORAS_ACTIVACION);
		}
	}
}

#ifdef COMPILAR_GAS_ETRON
void GasX(void){    //Se hace un monitoreo constante del estado del conmutador

    //f_PREGAS = 0;
    
    if((FuncionCocinado!=HORNO_OFF_GAS) && (!(f_ProgramacionDuracion && f_ProgramacionFin) && (FuncionCocinado==PRE_GAS || (FuncionCocinado==HORNO_ON_GAS)))){                 //Si el conmutador ha sido activado
        
        if ((FuncionCocinado==PRE_GAS || ((EstadoEntradas==HORNO_ON_GAS) && (NuevoEstadoEntradas==PRE_GAS))) && (!f_E01_GAS)) {   //Se evalua si se detecto pines 1,2,3
            TimerSignal_P4--;  
            if(TimerSignal_P4==0){                      //Finalizado tiempo de deteccion
                f_E01_GAS = 1; 
                TimerSignal_P4 = E01_TIMEUOT;
            }
        }
       
        if ((NuevoEstadoEntradas==HORNO_ON_GAS) && (f_E01_GAS)){  //Deteccion pines 1,2,3,4
            f_E01_GAS_Blink = 1;
        }
  
    }
    else {
        f_E01_GAS_Blink = 0;
        f_E01_GAS = 0;
        TimerSignal_P4 = E01_TIMEUOT;
    }
    

}
#endif



