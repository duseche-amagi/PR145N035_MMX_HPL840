//Avisador.C
//Cuenta un tiempo hacia atrás y cuando llega a 0 emite un sonido y pone intermitente el LED
//durante 2 minutos
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "hora.h"
#include "beep.h"
#include "display.h"
#include "avisador.h"


_Bool f_Aviso;		//Indica que la función de aviso está activa y pitará al terminar
_Bool f_Avisando;	//Indica que el tiempo de aviso ha terminado y está avisando
_Bool f_EditandoAviso;//Flag para saber cuando se ha modificado el tiempo de aviso
uint16_t TiempoAviso;//Minutos que hay que esperar para avisar
uint8_t SegundosAviso;//Segundos que hay que esperar para avisar
//uchar SegundosAvisando;	//Segundos que hay que avisar con el LED intermitente

//Tarea de control del aviso_________________________________________________________________
void ResetAvisadorX(void)//Para llamar después de RESET, inicializa la tarea
{
	f_Aviso=0;
	f_Avisando=0;
	f_EditandoAviso=0;
	TiempoAviso=0;
	SegundosAviso=0;
}

void CancelarEdicionAvisador(void)
{
	f_EditandoAviso=0;
	TiempoAviso=0;
}
void AvisadorX(void)
//LLamar cada 1 segundo
{
	if ((f_EditandoAviso==0)&&(f_Aviso))
	{
		if (SegundosAviso)
			SegundosAviso--;
		else
		{
			SegundosAviso=59;
			TiempoAviso--;
		}
			
		if(SegundosAviso==0)
		{
			if (TiempoAviso==0)
			{
				f_Aviso=0;
				f_Avisando=1;
				IniBeepAviso();
			}
		}
	}	
}


