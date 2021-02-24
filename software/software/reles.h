#ifndef RELE_H
#define RELE_H
#ifdef COMPILAR_PIROLISIS


typedef enum{
	RELE_1		= 16,//0x10
	RELE_2		= 32,//0x20
	RELE_3		= 64,//0x40
	RELE_4		=128,//0x80
}Rele_t;
typedef union{
	Rele_t Reles;//bit a 1 indica relé activo, el pin lo activará con 0 o 1 según el hardware
	struct{
		uint8_t TimerPWR24:4;//Contador para conmutar los relés siempre con tensión en PWR24
		uint8_t Rele1	:1;//Cargas
		uint8_t Rele2	:1;//Turbina
		uint8_t Rele3	:1;//Refrigeración
		uint8_t Rele4	:1;//Bloqueo
	};
}EstadoReles_t;
extern __tiny EstadoReles_t EstadoReles;
extern inline Rele_t ReleIsOn(Rele_t reles);
extern inline void ReleOn(Rele_t reles);
extern inline void ReleOff(Rele_t reles);
extern void ReleX(void);


//    #define RELE_PRINCIPAL_ON	    ReleOn  (RELE_2)
//    #define RELE_PRINCIPAL_OFF		ReleOff (RELE_2)
//    #define RELE_VENTILADOR_ON		ReleOn  (RELE_3)
//    #define RELE_VENTILADOR_OFF		ReleOff (RELE_3)
//    #define RELE_VENTILADOR_IS_ON 	ReleIsOn(RELE_3)
//    #define RELE_CALOR_ON			ReleOn  (RELE_1)
//    #define RELE_CALOR_OFF			ReleOff (RELE_1)
//    #define RELE_CALOR_IS_ON 		ReleIsOn(RELE_1)
    #define RELE_BLOQUEO_PUERTA_ON	ReleOn  (RELE_4)
    #define RELE_BLOQUEO_PUERTA_OFF	ReleOff (RELE_4)

#endif
#endif//RELE_H