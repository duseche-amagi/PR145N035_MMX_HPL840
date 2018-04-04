#ifndef TOUCH_H
#define TOUCH_H

#define NUMERO_TOUCH	5

extern void ResetTouch(void);
extern void TouchX(void);
extern uint8_t EstadoTouch;
extern uint8_t PausaTouch;
extern _Bool f_InicioLecturaAD;
extern _Bool f_ValorInstantaneoActualizado;

extern uint16_t ValorReposo			[NUMERO_TOUCH];
extern uint16_t ValorInstantaneo	[NUMERO_TOUCH];
extern int16_t VariacionTouch		[NUMERO_TOUCH];
extern int16_t VariacionTotalTouch;


#define TOUCH_S1	0x01
#define TOUCH_S2	0x02
#define TOUCH_S3	0x04
#define TOUCH_S4	0x08
#define TOUCH_S5	0x10

#endif


