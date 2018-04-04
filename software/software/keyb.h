extern void ResetTecladoX(void);
extern void TecladoX(void);
extern uint8_t LeeTeclado(void);
extern uint8_t TiempoPulsacion;//Variable que se establece desde otra tarea para indicar el tiempo mínimo de pulsación
extern uint8_t RepeticionesTecla;

#define	TECLA_LIBRE				0

//#define TECLA_	0x01	//TOUCH_S1
#define TECLA_MENOS	0x02	//TOUCH_S2
#define TECLA_OK	0x04	//TOUCH_S3
#define TECLA_MAS	0x08	//TOUCH_S4
//#define TECLA_	0x10	//TOUCH_S5


#define	TECLA_LARGA				0x40
#define	TECLA_MUY_LARGA			0x80

#define TECLA_CAMBIO_HORA	(TECLA_MAS+TECLA_MENOS)
//#ifndef COMPILAR_PIROLISIS
//	#define TECLA_SEGURIDAD		(TECLA_MAS+TECLA_MENOS)
//#else
	#define TECLA_SEGURIDAD		(TECLA_OK+TECLA_LARGA)
//#endif
//#define TECLA_TEST_LACKEY	(TECLA_AVISADOR+TECLA_PRECALENTAMIENTO)
#define TECLA_VERSION		(TECLA_MAS+TECLA_MENOS)	
#define TECLA_DEMO			(TECLA_OK+TECLA_MENOS)
#define TECLA_RETARDO_REFRIGERACION			(TECLA_OK+TECLA_MAS)
#define TECLA_TEST_OCULTO	(TECLA_MAS+TECLA_MENOS+TECLA_OK)

#define TIMEOUT_PULSACION_CORTA		(60/BASE_TIEMPOS)
#define TIMEOUT_PULSACION_MEDIA		(500/BASE_TIEMPOS)
#define TIMEOUT_PULSACION_LARGA		(2000/BASE_TIEMPOS)
#define TIMEOUT_PULSACION_MUY_LARGA	(3000/BASE_TIEMPOS)