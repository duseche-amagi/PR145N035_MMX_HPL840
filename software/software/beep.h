extern void ResetBeepX(void);
extern void BeepX(void);
extern void ResetBeepX(void);
extern void BeepX(void);

#if 1
typedef union{
	struct{
		uint8_t fBeepAviso				:1;
		uint8_t fBeepOK					:1;
		uint8_t fBeepBloqueo			:1;
		uint8_t fBeepTecla				:1;
		uint8_t fBeepON					:1;
		uint8_t fBeepPrecalentamiento	:1;
		uint8_t fBeepTestOculto			:1;
		uint8_t fBeepHydro				:1;
	};
	uint8_t Todos;
}FlagsBeep_t;
extern __tiny FlagsBeep_t FlagsBeep;
#define f_BeepAviso				(FlagsBeep.fBeepAviso           )
#define f_BeepOK                (FlagsBeep.fBeepOK              )
#define f_BeepBloqueo           (FlagsBeep.fBeepBloqueo         )
#define f_BeepTecla             (FlagsBeep.fBeepTecla           )
#define f_BeepON                (FlagsBeep.fBeepON              )
#define f_BeepPrecalentamiento  (FlagsBeep.fBeepPrecalentamiento)
#define f_BeepTestOculto        (FlagsBeep.fBeepTestOculto      )
#define f_BeepHydro             (FlagsBeep.fBeepHydro           )
#else
extern _Bool f_BeepAviso;
extern _Bool f_BeepOK;
extern _Bool f_BeepBloqueo;
extern _Bool f_BeepTecla;
extern _Bool f_BeepON;
extern _Bool f_BeepPrecalentamiento;
extern _Bool f_BeepTestOculto;
extern _Bool f_BeepHydro;
#endif
#define IniBeepBloqueo()			f_BeepBloqueo=(1)
#define IniBeepOK()					f_BeepOK=(1)
#define IniBeepAviso()				f_BeepAviso=(1)
#define IniBeepCorto()				f_BeepTecla=(1)
#define IniBeepPiro()				f_BeepHydro=(1)
#define IniBeepHydro()				IniBeepPiro()
#define IniBeepPrecalentamiento() 	f_BeepPrecalentamiento=(1)
#define IniBeepTestOculto()			f_BeepTestOculto=(1)
#define FinBeepAviso()				ResetBeepX()

#ifdef COMPILAR_CHEF
extern uint8_t RepeticionesBeepPrecalentamiento;
#endif

