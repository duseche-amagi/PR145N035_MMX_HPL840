#define F50Hz 50
#define F60Hz 60
#define F55Hz 55

extern uint8_t Timer2Puntos;
extern uint16_t  HoraActual;			//Reloj: de 0 a 23*60+59 minutos (incluye las horas en minutos)
extern uint8_t SegundosActual;
extern uint8_t FrecuenciaRed;
//extern _Bool f_1ms;
extern _Bool f_20ms;
//extern _Bool f_26ms;
extern _Bool f_1s;
extern _Bool f_1m;							//Flag activado cada 60s desde RelojX cuando SegundosActual es 0
extern _Bool f_60Hz;						//Indica si se detectan 50Hz (0) o 60Hz (1)
extern _Bool f_HoraNoValida;

extern uint8_t Timer20ms;
extern void Interrupcion50Hz60Hz(void);
extern void Interrupcion1ms(void);	//Interrupción de timer 1ms
extern void Interrupcion20ms(void);
extern void ResetRelojX(void);
extern void RelojX(void);
extern void IncTiempoReloj(_Bool f_Horas);
extern void DecTiempoReloj(_Bool f_Horas);


