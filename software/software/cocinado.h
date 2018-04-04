extern _Bool f_ProgramacionDuracion;
extern _Bool f_ProgramacionFin;
extern _Bool f_FinProgramacionFin;
extern _Bool f_FinProgramacionDuracion;
extern _Bool f_FinProgramacionPincho;
extern _Bool f_EditandoProgramacion;
extern _Bool f_ProgramacionModificada;
extern _Bool f_ReleRefrigeracionON;
extern _Bool f_ReleON;
extern uint8_t SegundosTotalCocinado;	//Para contar segundos
extern uint16_t MinutosTotalCocinado;
//extern bank1 unsigned int  MinutosDuracionCocinado;	//Duración del cocinado en minutos
extern uint8_t SegundosRetardoCocinado;
extern uint16_t  MinutosRetardoCocinado;		//Minutos que quedan para terminar la cocción
//extern bank1 unsigned char SegundosDuracionCocinado;
//extern bank1 unsigned int  MinutosDuracionCocinado;	//Duración del cocinado en minutos
extern void ResetProgramacionX(void);
extern void ProgramacionX(void);
//extern void DisplayProgramacionDuracionMMSS(void);
//extern void DisplayProgramacionDuracionHHMM(void);
//#define DisplayProgramacionDuracionHHMM()	(DisplayHHMM(MinutosDuracionCocinado))
//extern void DisplayLEDprogramacionDuracion(void);
//extern void DisplayLEDprogramacionFin(void);
extern void DecProgramacionDuracion(void);
extern void IncProgramacionDuracion(void);
extern void DecProgramacionFin(void);
extern void IncProgramacionFin(void);
//extern void IncProgramacionInicio(void);
//extern void DecProgramacionInicio(void);
//extern void CalculaDuracionCocinado(void);
//extern void CalculaRetardoCocinado(void);
extern void FinEdicionProgramacionDuracion(void);
extern void FinEdicionProgramacionFin(void);
//extern void FinEdicionProgramacionInicio(void);
//extern void DisplayProgramacionDuracionMMSS(void);
extern void DisplayProgramacionFin(void);
//extern void DisplayProgramacionInicio(void);

#define MINUTOS_MOSTRAR_SEGUNDOS	10
