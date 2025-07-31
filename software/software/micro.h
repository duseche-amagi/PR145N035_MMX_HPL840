/////////////////////micro.h////////////////////////
extern void IniMicro(void);
extern uint32_t LSIMeasurment(void);

#define WWDG_COUNTER_INIT 4
#define WWDG_WINDOW_VALUE 2

//#define BeepON()	BEEP_Cmd(ENABLE)
//#define BeepOFF()	BEEP_Cmd(DISABLE)
#define BeepON()  TIM2_Cmd(ENABLE);	
#define BeepOFF() TIM2_Cmd(DISABLE);
#define BeepIsON()	((BEEP->CSR) & BEEP_CSR_BEEPEN)

#define CLRWDT()	IWDG_ReloadCounter()

extern uint16_t TimerReloj;
