#include "compiler.h"
#ifdef COMPILAR_PIROLISIS
	extern uint16_t TemperaturaHorno;
	extern void MedidaTemperaturaX(void);//Ejecutar cada 1s
	extern void ResetMedidaTemperaturaX(void);
	extern uint16_t LeeTemperaturaHorno(void);
	extern uint8_t LeeTemperaturaConsigna(void);
	extern int16_t VariacionTemperatura;
	extern uint16_t TemperaturaMinMedida;
#endif
    
#ifdef COMPILAR_PIZZAMASTER
    extern uint16_t TemperaturaPT1000;
#endif    
