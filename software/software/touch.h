#ifdef COMPILAR_5_TECLAS
	#define NUMERO_TOUCH	5
#endif
#ifdef COMPILAR_3_TECLAS
	#define NUMERO_TOUCH	3
#endif
#define NUMERO_MEDIDAS	32
extern void ResetTouchX(void);
extern void ScanTouch(void);
extern void TouchX(void);
extern uint8_t EstadoTouch;
extern _Bool f_ValorInstantaneoActualizado;
#ifdef COMPILAR_PIROLISIS
	extern uint16_t ValorInstantaneo[NUMERO_TOUCH+4];
	extern uint16_t ValorReposo[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneo[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneoTouch0[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneoTouch1[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneoTouch2[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneoTouch3[NUMERO_TOUCH+4];
	extern uint16_t ValorInstantaneoTouch4[NUMERO_TOUCH+4];
	extern int16_t VariacionTouch[NUMERO_TOUCH+4];
#else
	extern uint16_t ValorInstantaneo[NUMERO_TOUCH+2];
	extern uint16_t ValorReposo[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneo[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneoTouch0[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneoTouch1[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneoTouch2[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneoTouch3[NUMERO_TOUCH+2];
	extern uint16_t ValorInstantaneoTouch4[NUMERO_TOUCH+2];
	extern int16_t VariacionTouch[NUMERO_TOUCH+2];
#endif

extern uint8_t PausaTouch;
extern int16_t VariacionTotalTouch;
extern _Bool f_ValorInstantaneoActualizado2;
#define TOUCH_S1	0x01
#define TOUCH_S2	0x02
#define TOUCH_S3	0x04
#define TOUCH_S4	0x08
#define TOUCH_S5	0x10
//#define TOUCH_S6	0x20
//#define TOUCH_S7	0x40
//#define TOUCH_S8	0x80
//#define TOUCH_S6	0x20
//#define TOUCH_S7	0x40
//#define TOUCH_S8	0x80
//Valor que tiene que aumentar la tensión de una tecla para interpretarla como detectada



