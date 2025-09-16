//display.h
//#########################################################
//# ICO1  |       ICO4     ICO5     ICO6          | ICO10 #
//#        |                                     |        #
//#         |                                   |         #
//#          |        __   __     __   __      |          #
//# ICO2      |      |__| |__| . |__| |__|    |     ICO11 # 
//#           |      |__| |__| . |__| |__|    |           #
//#          |                                 |          #
//#         |                                   |         #
//#        |                                     |        #
//# ICO3  |       ICO7     ICO8     ICO9          | ICO12 #
//#########################################################

//Dirección de los bytes		
#define	DISPLAY_MILES			0
#define	DISPLAY_CENTENAS		1
#define	DISPLAY_DECENAS			2
#define	DISPLAY_UNIDADES		3
#define DISPLAY_ARCOS			4
#define	SIZE_MAPA_DISPLAY		5

//Dirección de los bits		
//////////////INT0////////////////////BANCO1			
#define	DISPLAY_MILES_A		0//a	
#define	DISPLAY_MILES_B		1//b
#define	DISPLAY_MILES_C		2//c
#define	DISPLAY_MILES_D		3//d
#define	DISPLAY_MILES_E		4//e
#define	DISPLAY_MILES_F		5//f
#define	DISPLAY_MILES_G		6//g
#define	LED_ico1			7//h
#define	LED_ico6			8//i
#define	LED_ico11			9//j
//#define	10	
//#define	11	
//#define	12	
//#define	13	
//#define	14	
//#define	15	
//////////////INT1////////////////////BANCO2			
#define	DISPLAY_CENTENAS_A	16	//a	
#define	DISPLAY_CENTENAS_B	17	//b
#define	DISPLAY_CENTENAS_C	18	//c
#define	DISPLAY_CENTENAS_D	19	//d
#define	DISPLAY_CENTENAS_E	20	//e
#define	DISPLAY_CENTENAS_F	21	//f
#define	DISPLAY_CENTENAS_G	22	//g
#define	LED_ico2			23	//h
#define	LED_ico7			24	//i
#define	LED_ico12			25	//j
#define	ARO_IZD_1			26	//k
//#define			27	
//#define			28	
//#define			29	
//#define			30	
//#define							31	
//////////////INT2////////////////////BANCO3			
#define	DISPLAY_DECENAS_A	32	//a	
#define	DISPLAY_DECENAS_B	33	//b
#define	DISPLAY_DECENAS_C	34	//c
#define	DISPLAY_DECENAS_D	35	//d
#define	DISPLAY_DECENAS_E	36	//e
#define	DISPLAY_DECENAS_F	37	//f
#define	DISPLAY_DECENAS_G	38	//g
#define	LED_ico3			39	//h
#define	LED_ico8		 	40	//i
//#define		 			41	//j
#define ARO_IZD_2			42	//k	
//#define			43	
//#define			44	
//#define			45	
//#define			46	
//#define			47	
//////////////INT3////////////////////BANCO4			
#define	DISPLAY_UNIDADES_A	48	//a
#define	DISPLAY_UNIDADES_B	49	//b
#define	DISPLAY_UNIDADES_C	50	//c
#define	DISPLAY_UNIDADES_D	51	//d
#define	DISPLAY_UNIDADES_E	52	//e
#define	DISPLAY_UNIDADES_F	53	//f
#define	DISPLAY_UNIDADES_G	54	//g
#define	LED_ico4			55	//h
#define	LED_ico9			56	//i
//#define 			57	//j
#define	ARO_DRCH_1			58	//k
//#define			59	
//#define			60	
//#define			61	
//#define			62	
//#define			63
//////////////INT4////////////////////BANCO5			
#define	LED_dp1		64	//a
#define	LED_dp2		65	//b
//#define		66	//c
//#define		67	//d
//#define		68	//e
//#define		69	//f
//#define		70	//g
#define	LED_ico5 	71	//h
#define	LED_ico10	72	//i
//#define 			73	//j
#define	ARO_DRCH_2	74	//k
//#define			75	//h
//#define			76	
//#define			77	
//#define			78	
//#define			79	


//Nombres de los LED según funcionalidad
//#define	LED_P1				LED_ico1
//#define	LED_P2				LED_ico2
//#define	LED_P3				LED_ico3

#ifdef COMPILAR_SABBAT
    #define LED_SABBAT          LED_ico7
#endif

#ifdef COMPILAR_OLD_CHEF
    #define LED_CHEF          LED_ico6
    #define LED_PESO          LED_ico9
#endif

#ifdef COMPILAR_CHEF
    #define LED_CHEF          LED_ico4
    #define LED_TEMP_CHEF     LED_ico6      
    #define LED_PESO          LED_ico9
#endif

#ifdef COMPILAR_ETNA
	#define	LED_CALENTAMIENTO	LED_ico4
#else
	#define	LED_CALENTAMIENTO	LED_ico5
#endif
#define LED_PIROLISIS		LED_ico3
#define LED_HYDROCLEAN		LED_ico1
#define	LED_AVISADOR 		LED_ico11	 
#define	LED_DURACION 		LED_ico10
#define	LED_HORA_FIN 		LED_ico12
#define LED_SEGURIDAD		LED_ico2
#ifdef COMPILAR_ETNA
	#define LED_BLOQUEO			LED_ico6
#else
	#define LED_BLOQUEO			LED_ico8
#endif
#ifdef COMPILAR_ETNA
	#define LED_ETNA			LED_ico8
#endif
#define DISPLAY_HORAS_DP1	LED_dp1	
#define DISPLAY_HORAS_DP2	LED_dp2

#define DISPLAY_HORAS_MILES		DISPLAY_MILES
#define DISPLAY_HORAS_CENTENAS	DISPLAY_CENTENAS
#define DISPLAY_HORAS_DECENAS	DISPLAY_DECENAS
#define DISPLAY_HORAS_UNIDADES	DISPLAY_UNIDADES

#define HORA_FIJA				0
#define HORAS_INTERMITENTES		1
#define MINUTOS_INTERMITENTES	2

		
//Función para escribir un caracter en un digito de 7 segmentos
extern void DisplayDigito7Segmentos(uint8_t display,uint8_t caracter);
//parámetros de la función:DISPLAY_HORAS_UNIDADES,DISPLAY_HORAS_DECENAS,DISPLAY_HORAS_CENTENAS,DISPLAY_HORAS_MILES,
//DISPLAY_TEMPERATURA_UNIDADES,DISPLAY_TEMPERATURA_DECENAS,DISPLAY_TEMPERATURA_CENTENAS,DISPLAY_TEMPERATURA_MILES,
//DISPLAY_PINCHO_UNIDADES,DISPLAY_PINCHO_DECENAS,DISPLAY_PINCHO_CENTENAS
//Variable donde indicar el carácter que se tiene que escribir en el display
#define	CARACTER_0	0
#define	CARACTER_1	1
#define	CARACTER_2	2
#define	CARACTER_3	3
#define	CARACTER_4	4
#define	CARACTER_5	5
#define	CARACTER_6	6
#define	CARACTER_7	7
#define	CARACTER_8	8
#define	CARACTER_9	9
#define	CARACTER_A	10
#define	CARACTER_B	11
#define	CARACTER_C	12
#define	CARACTER_D	13
#define	CARACTER_E	14
#define	CARACTER_F	15
#define	CARACTER_GUION_BAJO	16
#define	CARACTER_ESPACIO	17
#define	CARACTER_P	18
#define	CARACTER_r	19
#define	CARACTER_t	20
#define	CARACTER_u	21
#define	CARACTER_n	22
#define	CARACTER_L	23
#define	CARACTER_h	24
#define	CARACTER_d	25
#define	CARACTER_U	26
#define CARACTER_H	27
#define CARACTER_i	28
#define CARACTER_b	29
#define CARACTER_GRADO	30
#define CARACTER_o	31
#define GUION_ECO1	32 //,
#define GUION_ECO2	33 //'
#define	NUMERO_CARACTERES_7SEGMENTOS	34
#define	CARACTER_O	CARACTER_0
#define	CARACTER_S	CARACTER_5
#define	CARACTER_I	CARACTER_1
//Ejemplo: poner un 0 en las unidades de hora: Digito7Segmentos=0;DisplayDigito7Segmentos(DISPLAY_HORAS_UNIDADES);
extern void Display(uint8_t NumeroDisplay);

extern _Bool f_PausaDisplay;//para parar el refresco de display durante el test de display

extern uint16_t MapaDisplayInstantaneo[SIZE_MAPA_DISPLAY];
extern uint16_t MapaDisplay[SIZE_MAPA_DISPLAY];

extern void ResetDisplayX(void);
extern void DisplayHHMM(uint16_t Minutos,uint8_t edicion);
extern void DisplayH_MM(uint16_t tiempo,uint8_t segundos);
extern void DisplayAviso(uint16_t tiempo);

//extern void ClrLED(uint8_t NumeroLED);
//extern void SetLED(uint8_t NumeroLED);
#define SetLED(NumeroLED)	(MapaDisplay[((NumeroLED)/16)]|=(CTEBITSET0<<((NumeroLED) & 0x0F)))
#define ClrLED(NumeroLED)	(MapaDisplay[((NumeroLED)/16)]&=~(CTEBITSET0<<((NumeroLED) & 0x0F)))
extern _Bool f_DisplayIntermitente1s;
extern _Bool f_DisplayIntermitente500ms;
extern volatile uint8_t LuminosidadDisplay;
extern _Bool f_BajarLuminosidad;


extern void InterrupcionDisplayX(void);
extern void DisplayX(void);
extern void Display1sX(void);
extern void DisplayDuracion(void);
extern void Display_HMM_Piro(uint16_t segundospiro);
extern void DisplayNumeroHEX(uint16_t numero);

#ifdef COMPILAR_PIROLISIS
extern void Display_Espera();
#endif
