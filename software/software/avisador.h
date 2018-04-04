//Avisador.H
//Cuenta un tiempo hacia atrás y cuando llega a 0 emite un sonido y pone intermitente el LED
//indefinidamente (en otra especificación era durante 2 minutos)
extern _Bool f_Aviso;
extern _Bool f_Avisando;	//Indica que el tiempo programado ha terminado y está avisando
extern _Bool f_EditandoAviso;//Flag para saber cuando se ha modificado el tiempo de aviso
extern uint16_t TiempoAviso;//Minutos que hay que esperar para avisar
extern uint8_t SegundosAviso;//Segundos que hay que esperar para avisar
extern void ResetAvisadorX(void);
extern void AvisadorX(void);
extern void CancelarEdicionAvisador(void);

//extern void DisplayAvisoMMSS(void);
//#define DisplayAvisoMMSS()	{uchar c;if(TiempoAviso<10){f_Punto=0;c=TiempoAviso;DisplayHHMM(c*60+SegundosAviso);}else{DisplayHHMM(TiempoAviso);}}

#define IncTiempoAviso()	{if(TiempoAviso<(24*60-1)){TiempoAviso++;}SegundosAviso=0;f_EditandoAviso=1;}
#define DecTiempoAviso()	{if (TiempoAviso){TiempoAviso--;}SegundosAviso=0;f_EditandoAviso=1;}
#define FinEdicionAviso()	{if (TiempoAviso>0){f_Aviso=1;IniBeepOK();}else{ResetAvisadorX();}}


//#ifdef COMPILAR_AVISADOR_99M_59S
//	#define DisplayAviso() 		DisplayHHMM(TiempoAviso*60+SegundosAviso)
//	#define DisplayLEDaviso()	{uchar Estado;if(f_Avisando){Estado=RAPIDO;}else{if(f_Aviso){Estado=ON;}else{Estado=OFF;}}SetLEDfuncion(LED_AVISADOR,Estado);}
//	#define IncTiempoAviso()	{if (RepeticionesTecla>8){SegundosAviso+=60;}else{SegundosAviso+=10;}if(SegundosAviso>=60){SegundosAviso-=60;if(++TiempoAviso>99){TiempoAviso=99;SegundosAviso=59;}}PausaAviso=PAUSA_AVISO;f_TiempoModificado=1;}
//	#define DecTiempoAviso()	{if (RepeticionesTecla>8){SegundosAviso-=60;}else{SegundosAviso-=10;}if(SegundosAviso>=60){SegundosAviso+=60;if(--TiempoAviso>99){TiempoAviso=0;SegundosAviso=0;}}PausaAviso=PAUSA_AVISO;f_TiempoModificado=1;}
//	#define FinEdicionAviso()	{if ((TiempoAviso>0)||(SegundosAviso>0)){f_Aviso=1;IniBeepOK();}else{ResetAvisadorX();}}
//#endif
//
//#ifdef COMPILAR_AVISADOR_23H_59M
//	#define DisplayAvisoMMSS()	{uchar c;if(TiempoAviso<10){f_Punto=0;c=TiempoAviso;DisplayM_SS(c*60+SegundosAviso);}else{DisplayHHMM(TiempoAviso);}}
//	#define DisplayAvisoHHMM() 	DisplayHHMM(TiempoAviso)
//	#define DisplayLEDaviso()	{uchar Estado;if(f_Avisando){Estado=RAPIDO;}else{if(f_Aviso){Estado=ON;}else{Estado=OFF;}}SetLEDfuncion(LED_AVISADOR,Estado);}
//	#define IncTiempoAviso()	{if(TiempoAviso<(24*60-1)){TiempoAviso++;}SegundosAviso=0;PausaAviso=PAUSA_AVISO;f_TiempoModificado=1;}
//	#define DecTiempoAviso()	{if (TiempoAviso){TiempoAviso--;}SegundosAviso=0;PausaAviso=PAUSA_AVISO;f_TiempoModificado=1;}
//	#define FinEdicionAviso()	{if (TiempoAviso>0){f_Aviso=1;IniBeepOK();}else{ResetAvisadorX();}}
//#endif
