extern void ResetBeepX(void);
extern void BeepX(void);
extern void ResetBeepX(void);
extern void BeepX(void);

extern _Bool f_BeepAviso;
extern _Bool f_BeepOK;
extern _Bool f_BeepBloqueo;
extern _Bool f_BeepTecla;
extern _Bool f_BeepON;
extern _Bool f_BeepPrecalentamiento;
extern _Bool f_BeepTestOculto;
extern _Bool f_BeepHydro;
#define IniBeepBloqueo()	f_BeepBloqueo=(1)
#define IniBeepOK()			f_BeepOK=(1)
#define IniBeepAviso()		f_BeepAviso=(1)
#define IniBeepCorto()		f_BeepTecla=(1)
#define IniBeepPiro()		f_BeepHydro=(1)
#define IniBeepHydro()		IniBeepPiro()
#define IniBeepPrecalentamiento() f_BeepPrecalentamiento=(1) 
#define IniBeepTestOculto()	f_BeepTestOculto=(1)
#define FinBeepAviso()		ResetBeepX()


