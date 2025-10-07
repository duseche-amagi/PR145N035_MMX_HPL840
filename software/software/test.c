///////////////////////////////ad.c////////////////////////////
#include "compiler.h"
#include "iodefine.h"
#include "test.h"
#include "micro.h"
#include "hora.h"
#include "touch.h"
#include "io.h"
#include "display.h"
#ifdef COMPILAR_PIROLISIS
	#include "temperat.h"
#endif
#ifdef COMPILAR_TEST_MANUAL
	#include "beep.h"
	#include "mat.h"
#endif
#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
    #include "iodefine.h"
#endif

#ifdef COMPILAR_TEST_MANUAL
	#define TEST_RELES_OK 		B11111110
	#define TEST_RELES_SYNC_OK	B11111101
	#define TEST_RELES_TOUCH_OK	B11111011
	#define TEST_RELES_HYDRO_OK B11110111

	#define TIEMPO_LED_ON (200/BASE_TIEMPOS)

	uint16_t TimerTest;
	uint8_t TestReles;
	uint8_t TestDisplay;
	uint8_t TimerEsperaRele;
	uint8_t TimerDisplay;
	uint8_t Errores;
	uint8_t ErroresHydro;
	uint8_t EstadoEntradasTest;
	_Bool f_TestManual;
//	__no_init __eeprom uint8_t f_TestOK;

	void IniTestManualX(void)
	{
//		if(f_TestOK==0)
		{
			//f_TestManual=1;//para depurar
			TimerTest=0;
			TestReles=0;
			Errores=B00001111;
			ErroresHydro=B00000111;
			TestDisplay=0;
			TimerEsperaRele=0;
			TimerDisplay=0;
			RELE_CALOR_ON;
			RELE_VENTILADOR_OFF;
		}
	}
	//se conecta el rele1(RELE CALOR) a la entrada de conmutador
	//se conecta el rele2(RELE VENTILADOR) a la entrada de térmico
	void TestManualX(void)
	{
		if(++TimerTest>(500/BASE_TIEMPOS))
		{
			////////////////// TEST DE RELES ////////////////////
			switch(TestReles)
			{

			}
			////////////////// TEST DE SYNC ////////////////////
			if(SegundosActual>1){Errores&=TEST_RELES_SYNC_OK;}
			////////////////// TEST DE TOUCH ////////////////////
			if(((ValorReposo[0]<118)&&(ValorReposo[0]>97))&&((ValorReposo[1]<98)&&(ValorReposo[1]>80))&&((ValorReposo[2]<104)&&(ValorReposo[2]>85)))
				Errores&=TEST_RELES_TOUCH_OK;
			////////////////// TEST DE DISPLAY ////////////////////
			switch(TestDisplay)
			{
				case 0://encendemos todos los leds durante 3 segundos
					//int2BCD(ValorReposo[2]);
					//DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
					//DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
					//DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
					//DisplayDigito7Segmentos(DISPLAY_MILES,miles);

					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_8);
					SetLED(LED_DURACION);
					SetLED(LED_CALENTAMIENTO);
					SetLED(LED_AVISADOR);
					SetLED(LED_BLOQUEO);
					SetLED(LED_HORA_FIN);
					SetLED(LED_PIROLISIS);
					if(++TimerDisplay>(3000/BASE_TIEMPOS)){TestDisplay++;TimerDisplay=0;}
				break;
				case 1:
					SetLED(LED_DURACION);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 2:
					SetLED(LED_CALENTAMIENTO);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 3:
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_8);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 4:
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 5:
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 6:
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_8);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_ESPACIO);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_ESPACIO);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 7:
					SetLED(LED_AVISADOR);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 8:
					SetLED(LED_BLOQUEO);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 9:
					SetLED(LED_HORA_FIN);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay++;}
				break;
				case 10:
					SetLED(LED_PIROLISIS);
					if(++TimerDisplay>TIEMPO_LED_ON){TimerDisplay=0;TestDisplay=1;}
				break;

				case 12:
					DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_H);
					DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_S);
					DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_U);
					DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_P);
				break;
				case 13:
				break;
			}
			////////////////// TEST DE HYDROCLEAN ////////////////////
			EstadoEntradasTest=(PUERTO_D & B00001101);
			if(EstadoEntradasTest==B00001100)
			{
				TestDisplay=12;
				ErroresHydro&=B11111110;
				IniBeepCorto();
			}
			else if(EstadoEntradasTest==B00001001)
			{
				TestDisplay=12;
				ErroresHydro&=B11111101;
				IniBeepCorto();
			}
			else if(EstadoEntradasTest==B00000101)
			{
				TestDisplay=12;
				ErroresHydro&=B11111011;
				IniBeepCorto();
			}
		}
		if(ErroresHydro==0)//fin de test, se muestra el resultado
		{
			Errores&=TEST_RELES_HYDRO_OK;
			if(Errores==0)
			{
				DisplayDigito7Segmentos(DISPLAY_UNIDADES,CARACTER_n);
				DisplayDigito7Segmentos(DISPLAY_DECENAS ,CARACTER_E);
				DisplayDigito7Segmentos(DISPLAY_CENTENAS,CARACTER_1);
				DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_b);
				IniBeepOK();
//				f_TestOK=1;
			}
			else
			{
				int2BCD(Errores);
				DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
				DisplayDigito7Segmentos(DISPLAY_DECENAS ,decenas);
				DisplayDigito7Segmentos(DISPLAY_CENTENAS,centenas);
				DisplayDigito7Segmentos(DISPLAY_MILES,CARACTER_E);
				IniBeepBloqueo();
			}
		}
		if(TimerTest>(60000/BASE_TIEMPOS))f_TestManual=0;
	}
#elif defined(COMPILAR_TEST_COMPROBADOR)
	uint8_t Comando;
	uint8_t Parametro_1;
	uint8_t Parametro_2;

	uint8_t DatoEnvio;
	uint8_t ParametroEnvio_1;
	uint8_t ParametroEnvio_2;

	_Bool f_Test;
	_Bool f_EnComprobador;
	_Bool f_EncenderArcos;

	uint8_t BancoArcoON;


	void IniTestX(void)
	{
		f_Test=0;
		Comando=0;
		Parametro_1=0;
		Parametro_2=0;
		f_EnComprobador=1;
		f_EncenderArcos=0;
		BancoArcoON=0;
	}

	void TestX(void)
	{
		word2bytes valortouch;
		DatoEnvio=0;
		ParametroEnvio_1=0;
		ParametroEnvio_2=0;
		if(f_EncenderArcos){SetLED(ARO_DRCH_1);SetLED(ARO_DRCH_2);SetLED(ARO_IZD_1);SetLED(ARO_IZD_2);}

		switch(Comando)
		{
			case COMANDO_INI_TEST:
				DatoEnvio=RESPUESTA_ACK;
				////ParametroEnvio_1=RESPUESTA_ACK;
			break;
			case COMANDO_SYNC:
				DatoEnvio=COMANDO_SYNC;
				ParametroEnvio_1=FrecuenciaRed;
				ParametroEnvio_2=0;
			break;
			case COMANDO_TOUCH:
				DatoEnvio=COMANDO_TOUCH;
				valortouch.UINT16=ValorInstantaneo[Parametro_1];
				ParametroEnvio_1=valortouch.UINT8.L;
				ParametroEnvio_2=valortouch.UINT8.H;
				f_EncenderArcos=1;
			break;
			case COMANDO_SEL0:
				DatoEnvio=COMANDO_SEL0;
#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
				if(SEL0)ParametroEnvio_1=1;
				else ParametroEnvio_1=0;
#else
				if(SEL0==4)ParametroEnvio_1=1;
				else ParametroEnvio_1=0;
#endif

			break;
			case COMANDO_SEL1:
				DatoEnvio=COMANDO_SEL1;
#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
				if(SEL1)ParametroEnvio_1=1;
				else ParametroEnvio_1=0;
#else
				if(SEL1==8)ParametroEnvio_1=1;
				else ParametroEnvio_1=0;
#endif
			break;
			case COMANDO_RELES:
				if(Parametro_1 & CTEBITSET0)RELE_PRINCIPAL_ON		;else RELE_PRINCIPAL_OFF;
				if(Parametro_1 & CTEBITSET1)RELE_VENTILADOR_ON		;else RELE_VENTILADOR_OFF;
				if(Parametro_1 & CTEBITSET2)RELE_CALOR_ON			;else RELE_CALOR_OFF;
				if(Parametro_1 & CTEBITSET3)RELE_BLOQUEO_PUERTA_ON	;else RELE_BLOQUEO_PUERTA_OFF;
				DatoEnvio=COMANDO_RELES;
				ParametroEnvio_1=RESPUESTA_ACK;
			break;
			case COMANDO_BUZZER:
				if(Parametro_2 & CTEBITSET0){BeepON();}else{BeepOFF();}
				DatoEnvio=COMANDO_BUZZER;
				ParametroEnvio_1=RESPUESTA_ACK;
			break;
			case COMANDO_SONDA:
				DatoEnvio=COMANDO_SONDA;
#ifdef COMPILAR_PIROLISIS
				ParametroEnvio_1=TemperaturaHorno;
#else
				ParametroEnvio_1=0;
#endif
			break;
			case COMANDO_POTENC:
				DatoEnvio=COMANDO_POTENC;
#ifdef COMPILAR_PIROLISIS
				ParametroEnvio_1=LeeTemperaturaConsigna();
#else
				ParametroEnvio_1=0;
#endif
			break;
			case COMANDO_DOOR:
				DatoEnvio=COMANDO_DOOR;
				ParametroEnvio_1=DOOR;
			break;
			case COMANDO_TERMICO:
				DatoEnvio=COMANDO_TERMICO;
				ParametroEnvio_1=f_TermicoON;
			break;
			case COMANDO_DISPLAY:
				if(Parametro_1 & CTEBITSET0)SEG_A_ON;else SEG_A_OFF;//a
				if(Parametro_1 & CTEBITSET1)SEG_B_ON;else SEG_B_OFF;//b
				if(Parametro_1 & CTEBITSET2)SEG_C_ON;else SEG_C_OFF;//c
				if(Parametro_1 & CTEBITSET3)SEG_D_ON;else SEG_D_OFF;//d
				if(Parametro_1 & CTEBITSET4)SEG_E_ON;else SEG_E_OFF;//e
				if(Parametro_1 & CTEBITSET5)SEG_F_ON;else SEG_F_OFF;//f
				if(Parametro_1 & CTEBITSET6)SEG_G_ON;else SEG_G_OFF;//g
				if(Parametro_1 & CTEBITSET7)SEG_H_ON;else SEG_H_OFF;//h
				if(Parametro_2 & CTEBITSET0)SEG_I_ON;else SEG_I_OFF;//i
				if(Parametro_2 & CTEBITSET1)SEG_J_ON;else SEG_J_OFF;//j
				if(Parametro_2 & CTEBITSET2)SEG_K_ON;else SEG_K_OFF;//j
				if(Parametro_2 & CTEBITSET3){BA1_ON;}//BANCO1
				if(Parametro_2 & CTEBITSET4){BA2_ON;}//BANCO2
				if(Parametro_2 & CTEBITSET5){BA3_ON;}//BANCO3
				if(Parametro_2 & CTEBITSET6){BA4_ON;}//BANCO4
				if(Parametro_2 & CTEBITSET7){BA5_ON;}//BANCO5
				DatoEnvio=COMANDO_DISPLAY;
				ParametroEnvio_1=RESPUESTA_ACK;
			default:

			break;
		}
		Comando=0;
	}
#endif
