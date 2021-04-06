///////////////////////////////ad.c////////////////////////////
//#include "compiler.h"
//#include "iodefine.h"
#ifdef COMPILAR_TEST_MANUAL
	extern void IniTestManualX(void);
	extern void TestManualX(void);
	extern _Bool f_TestManual;
#elif defined(COMPILAR_TEST_COMPROBADOR)

	#define COMANDO_INI_TEST 	0xFF
	#define COMANDO_SYNC		0x01
	#define COMANDO_TOUCH		0x02
	#define COMANDO_SEL0		0x03
	#define COMANDO_SEL1		0x04
	#define COMANDO_RELES		0x05
	#define COMANDO_BUZZER		0x06
	#define COMANDO_DISPLAY		0x07
	#define COMANDO_SONDA		0x08
	#define COMANDO_POTENC		0x09
	#define COMANDO_DOOR		0x10
	#define COMANDO_TERMICO		0x11

	#define RESPUESTA_ACK		0x2F

	extern uint8_t Comando;
	extern uint8_t Parametro_1;
	extern uint8_t Parametro_2;

	extern uint8_t DatoEnvio;
	extern uint8_t ParametroEnvio_1;
	extern uint8_t ParametroEnvio_2;

	extern _Bool f_Test;
	extern _Bool f_EnComprobador;
	extern _Bool f_EncenderArcos;

	extern void IniTestX(void);
	extern void TestX(void);
#else
	#define f_Test			0
	#define f_EnComprobador	0
#endif
