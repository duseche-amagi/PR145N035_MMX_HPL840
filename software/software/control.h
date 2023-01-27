//////////////////////control.h////////////////////////
extern void ResetControlX(void);
extern void ControlX(void);
extern void Control1sX(void);
extern void ResetSCI(void);
extern void ResetControlTemperaturaX(void);
extern void ControlTemperaturaX(void);
extern void ECOX(void);
extern void MPZx(void);
extern void GasX(void);
extern void Error_Mensaje(void);
extern _Bool f_Punto;
extern _Bool f_PuntoIntermitente;
extern _Bool f_ShowRoom;
extern _Bool f_AbrirReleBloqueoTeclado;
extern uint16_t TimerTestRefrigeracion;
extern _Bool f_FinPirolisis;
extern _Bool f_PirolisisON;
extern _Bool f_Hydro_OFF;
extern _Bool f_ECO_OFF;
extern _Bool f_FinHydroClean;
extern uint16_t TimerRefrigeracion;
extern uint8_t EstadoEntradas;

#ifdef COMPILAR_PIROLISIS
extern uint8_t NuevoEstadoEntradas;
extern uint16_t TimerForzarDesbloqueoPuerta;
#endif





#define FuncionCocinado EstadoEntradas



////////////////////////////////
//1000 -- PIRO_H600
//1001 -- LIBRE
//1010 -- ECO_H600
//1011 -- HYDROCLEAN_H600
//1100 -- TURBO_H600
//1101 -- ESTATICO_H600
//1110 -- LIBRE --> SABBAT H600 //AMAGI/imarquez 
//1111 -- OFF
//0000 -- PIRO_HK
//0001 -- LIBRE
//0010 -- ECO_HK
//0011 -- HYDROCLEAN_HK
//0100 -- TURBO_HK
//0101 -- ESTATICO_HK
//0110 -- LIBRE --> SABBAT HK   //AMAGI/imarquez 
//0111 -- OFF

#ifdef COMPILAR_PIZZAMASTER
//#define	HORNO_OFF_H600				B01101100 //PIN 2345 o SEL 0123: 0111
//#define	ESTATICO_H600				B01100100 //PIN 2345 o SEL 0123: 0110
//#define	HYDROCLEAN_H600				B01001100 //PIN 2345 o SEL 0123: 0101
//#define	PIZZAMASTER					B01000100 //PIN 2345 o SEL 0123: 0100
//#define	SABBAT_DEFROST_O_CHEF_H600	B01101000 //PIN 2345 o SEL 0123: 0011
//#define	TURBO_H600					B01100000 //PIN 2345 o SEL 0123: 0010
//#define	ECO1_H600					B01001000 //PIN 2345 o SEL 0123: 0001
//#define	PIRO_H600					B01000000 //PIN 2345 o SEL 0123: 0000
//
////TODO: no deben estar definidos
//    #define	HORNO_OFF_HK 	            B10101100
//	#define	SABBAT_DEFROST_O_CHEF_HK    B10101000
//	#define	ESTATICO_HK 	            B10100100
//	#define	TURBO_HK 		            B10100000
//	#define	HYDROCLEAN_HK 	            B10001100
//	#define	ECO1_HK			            B10001000
//	#define	ECO2_HK			            B10000100
//	#define	PIRO_HK 	                    B10000000  
//    #define	ECO2_H600			        B11000000 
////#else   //COMPILAR_PIZZAMASTER


#define	HORNO_OFF_H600				B01101100 //PIN 2345 o SEL 0123: 0111
#define	ESTATICO_H600				B01100100 //PIN 2345 o SEL 0123: 0110
#define	HYDROCLEAN_H600				B01001100 //PIN 2345 o SEL 0123: 0101
#define	PIZZAMASTER_H600			B01000100 //PIN 2345 o SEL 0123: 0100
#define	SABBAT_DEFROST_O_CHEF_H600	        B01101000 //PIN 2345 o SEL 0123: 0011
#define	TURBO_H600				B01100000 //PIN 2345 o SEL 0123: 0010
#define	ECO1_H600				B01001000 //PIN 2345 o SEL 0123: 0001
#define	PIRO_H600				B01000000 //PIN 2345 o SEL 0123: 0000

#define	HORNO_OFF_HK 	            B00101100   //pin 2 en 1
#define	SABBAT_DEFROST_O_CHEF_HK    B00101000   //pin 2 y 3
#define	ESTATICO_HK 	            B00100100   //pin 2 y 5 
#define	TURBO_HK 		    B00100000   //pin 2,3 y 5 
#define	HYDROCLEAN_HK 	            B00001100   //pin 2,4
#define	ECO1_HK			    B00001000   //pin 2,3,4
#define	ECO2_HK			    B10000100  //todo: cambiar
#define	PIRO_HK 	            B00000000   //pin 2,3,4,5
#define	PIZZAMASTER_HK	            B00000100   //pin 2,4,5
#define ECO2_H600                   B11000000

//#define PIZZAMASTER                 (PUERTO_D & B01000100)

#else

#ifdef COMPILAR_GAS_ETRON
                
    #define HORNO_OFF_GAS               B01101100
    #define HORNO_OFF_H600              B01101100
    #define HORNO_OFF_HK                B01001100
    #define ESTATICO_H600               B00101100
    #define PRE_GAS                     B00001100
    #define HORNO_ON_GAS                B00000100

#else

#ifndef COMPILAR_GAS
#ifdef COMPILAR_PIROLISIS
// BITS DE SELECCIÓN                    BX43X21XX 
	#define	HORNO_OFF_H600 	            B01101100

    #define	SABBAT_DEFROST_O_CHEF_H600       B01101000

	#define	ESTATICO_H600 	            B01100100
	#define	TURBO_H600 		            B01100000
	#define	HYDROCLEAN_H600	            B01001100
	#define	ECO1_H600		            B01001000
	#define	ECO2_H600		            B01000100
	#define	PIRO_H600 		            B01000000
	#define	HORNO_OFF_HK 	            B00101100

	#define	SABBAT_DEFROST_O_CHEF_HK 		B00101000

	#define	ESTATICO_HK 	            B00100100
	#define	TURBO_HK 		            B00100000
	#define	HYDROCLEAN_HK 	            B00001100
	#define	ECO1_HK			            B00001000
	#define	ECO2_HK			            B00000100
	#define	PIRO_HK 		            B00000000               
#else
	#define	HORNO_OFF_HK	            B01101100
	#define	HYDROCLEAN_HK	            B01101000
	#define	ECO1_HK			            B00100000
	#define	ECO2_HK			            B00000000
	#define	HORNO_OFF_H600	            B11101100
	#define	HYDROCLEAN_H600	            B11101000
	#define	ECO1_H600		            B10100000
	#define	ECO2_H600		            B10000000
#endif
#else
    #define HORNO_OFF_H600              B01101100
    #define ESTATICO_H600               B00101100
    #define HORNO_OFF_HK                B01001100
    #define HORNO_OFF_GAS               B01100100
    //#define HYDROCLEAN_H600             B01101000        

#endif //else de GAS_ETRON
#endif  //else por ifdef COMPILAR_PIZZAMASTER
#endif

#ifdef  COMPILAR_SABBAT
    #define TIEMPO_CALENTAMIENTO_SABBAT_MAX			10 //Amagi/imarquez
    #define TIEMPO_CALENTAMIENTO_SABBAT_MIN			7  //Amagi/imarquez
    #define TEMPERATURA_TOPE_SABBAT                 95 //Amagi/imarquez
    #define TEMPERATURA_CONSIGNA_SABBAT             90 //Amagi/imarquez

    extern _Bool f_EventoRefrigeracionSabbat;
    extern _Bool f_SabbatCalentando;               // Maneja la histéresis del Sabbat
    extern _Bool f_AlcanzadaTemperaturaConsigna;
    extern uint8_t TimerCalentamientoSabbatON;
    extern uint8_t TimerCalentamientoSabbatOFF;
    extern uint8_t TimerDisplaySabbat;
    extern uint16_t TimerOperacionSabbat;
    extern void ResetControlTemperaturaSabbat(void);
    extern void StopCalentamientoSabbat(void);
    extern void IniCalentamientoSabbat(void);
    extern void Control1sSabbatX(void);
    extern void ControlTemperaturaSabbatX(void);
    extern void CambioFuncion(void);
#endif
    
#ifdef COMPILAR_CHEF
    extern uint8_t TimerDisplayChef;
    extern void Control1sChefX(void);
    extern void ResetControlChef(void);
    extern void SeleccionarProgramaChef(uint8_t tecla);
    extern void SeleccionarPesoChef(uint8_t tecla);
    extern void DisplayPeso(void);
    extern void PrecalentamientoChef(void);
    extern void FinCocinadoChef(uint8_t tecla);
    extern void NotificacionVolteo(void);
    extern void ValidacionesChef(uint8_t tecla);
    extern void StandbyChef(void);
#endif
    
#ifdef COMPILAR_PIZZAMASTER
    #define TEMPERATURA_CONSIGNA_PIZZAMASTER_H600        345//340
    #define TEMPERATURA_CONSIGNA_PIZZAMASTER_HK         330
    
    void LampX(uint8_t Teclado);
    extern void ResetLampX(void);
    void ControlTemperaturaPizzamasterX(void);
    extern void ResetControlPizzamasterX(void);
    void DisplayPizzamasterTemp(uint8_t blink);
    void DisplayPizzamasterCountdown(void);
    void DisplayTempHyPT1000(void);
    void DisplayPizzamasterStop(void);
    void DisplayAvisador(void);
    void StopPizzamasterCocinado(void);
    
    extern uint8_t f_PizzamasterON;
    extern uint8_t PasosPizzamaster;
#endif

////////////////////////////////
//0000 -- NC
//0001 -- LIBRE
//0010 -- ESTATICO H600
//0011 -- TURBO H600
//0100 -- HYDROCLEAN H600
//0101 -- ECO1 H600
//0110 -- ECO2 H600 
//0111 -- PIRO H600
//1000 -- LIBRE 
//1001 -- LIBRE
//1010 -- ESTATICO HK
//1011 -- TURBO HK
//1100 -- HYDROCLEAN HK
//1101 -- ECO1 HK
//1110 -- ECO2 HK
//1111 -- PIRO HK
#define FUNCION_OFF				0
#define FUNCION_NORMAL_H600		1
#define FUNCION_TURBO_H600		2
#define FUNCION_HYDROCLEAN_H600	3
#define FUNCION_ECO1_H600		4
#define FUNCION_ECO2_H600		5
#define FUNCION_PIRO_H600		6
#define FUNCION_NORMAL_HK		7
#define FUNCION_TURBO_HK		8
#define FUNCION_HYDROCLEAN_HK	9
#define FUNCION_ECO1_HK			10
#define FUNCION_ECO2_HK			11
#define FUNCION_PIRO_HK			12



extern byte8bits f_Visualizaciones;
#define f_VisualizacionDemo 			f_Visualizaciones.BIT.BIT0
#define f_VisualizacionTemperatura 		f_Visualizaciones.BIT.BIT1
#define f_VisualizacionPirolisis		f_Visualizaciones.BIT.BIT2
#define f_VisualizacionVersion			f_Visualizaciones.BIT.BIT3
#define f_VisualizacionRefrigeracion 	f_Visualizaciones.BIT.BIT4
#define f_VisualizacionECO			 	f_Visualizaciones.BIT.BIT5
#define f_PuertaCerrada					!DOOR
	

//ECO
extern _Bool f_ModoECO_ON;
extern void ResetFuncionECO(void);
extern void ResetHydroclean(void);
#ifdef COMPILAR_PIROLISIS
extern byte8bits ControlCalentamiento;
extern uint8_t TimerEntradaModoTest;
#define f_NuevaTemperaturaSuperior		ControlCalentamiento.BIT.BIT0
#define f_NuevaTemperaturaInferior		ControlCalentamiento.BIT.BIT1
#define f_CambioFuncion					ControlCalentamiento.BIT.BIT2
//#define f_AumentarRetardoDesconexion	ControlCalentamiento.BIT.BIT3 //U224
#define f_RetardoCalentamiento			ControlCalentamiento.BIT.BIT3 //U225
#define f_IncrementoTemperaturaCO2		ControlCalentamiento.BIT.BIT4
#endif

extern byte8bits ControlPausaTouch;
#define f_PausaTouchPrincipal               ControlPausaTouch.BIT.BIT0
#define f_PausaTouchPrincipalAnterior       ControlPausaTouch.BIT.BIT1
#define f_PausaTouchCalor                   ControlPausaTouch.BIT.BIT2
#define f_PausaTouchCalorAnterior           ControlPausaTouch.BIT.BIT3
#define f_PausaTouchBloqueo                 ControlPausaTouch.BIT.BIT4
#define f_PausaTouchBloqueoAnterior         ControlPausaTouch.BIT.BIT5
#define f_PausaTouchRefrigeracion           ControlPausaTouch.BIT.BIT6
#define f_PausaTouchRefrigeracionAnterior   ControlPausaTouch.BIT.BIT7


