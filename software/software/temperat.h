#include "compiler.h"
#ifdef COMPILAR_PIROLISIS
	extern uint16_t TemperaturaHorno;
	extern void MedidaTemperaturaX(void);//Ejecutar cada 1s
	extern void ResetMedidaTemperaturaX(void);
	extern uint16_t LeeTemperaturaHorno(void);
#ifdef COMPILAR_TEMP_275
	extern uint16_t LeeTemperaturaConsigna(void);
#else
#ifdef COMPILAR_T300
    extern uint16_t LeeTemperaturaConsigna(void);
#else   
	extern uint8_t LeeTemperaturaConsigna(void);
#endif    
#endif
	extern int16_t VariacionTemperatura;
	extern uint16_t TemperaturaMinMedida;
#endif
    
#ifdef COMPILAR_PIZZAMASTER
    extern uint16_t TemperaturaPT1000;
#endif    
