//Existen 2 funciones de cocinado, por duración y por hora de finalización
//Las dos funciones están unificadas en una sola que incluye Duración y retardo de inicio
//Si el retardo es mayor que 0 el relé se deja abierto
//Si retardo es 0 y duración >0 relé cerrado
#include "compiler.h"
#include "iodefine.h"
#include "main.h"
#include "hora.h"
#include "control.h"
#include "display.h"
#include "cocinado.h"
#include "beep.h"
#include "mat.h"

#ifdef COMPILAR_CHEF
#include "chef.h"
extern void GoToChef();
#endif

//Flags de función activa
_Bool f_ProgramacionDuracion;	
_Bool f_ProgramacionFin;
//Flags de función terminada
_Bool f_FinProgramacionFin;
_Bool f_FinProgramacionDuracion;
//bank1 _Bool f_FinProgramacionPincho;
//Flags para la visualización
_Bool f_EditandoProgramacion;
_Bool f_ProgramacionModificada;

_Bool f_ReleRefrigeracionON;//Estado del relé del ventilador según la programación del reloj.

_Bool f_ReleON;

//Tiempo que queda para llegar a la hora final de cocinado
uint8_t SegundosTotalCocinado;
uint16_t  MinutosTotalCocinado;	//Duración del cocinado en minutos

//Tiempo que queda para empezar el cocinado
uint8_t SegundosRetardoCocinado;
uint16_t  MinutosRetardoCocinado;

//Tiempo que va a estar el horno encendido
uint8_t SegundosDuracionCocinado;
uint16_t  MinutosDuracionCocinado;	//Duración del cocinado en minutos

void CalculaDuracionCocinado(void)
{//Duracion=Total-Retardo
	SegundosDuracionCocinado=SegundosTotalCocinado-SegundosRetardoCocinado;
	MinutosDuracionCocinado=MinutosTotalCocinado-MinutosRetardoCocinado;
	if (SegundosDuracionCocinado>=60)
	{
		SegundosDuracionCocinado+=60;
		MinutosDuracionCocinado--;
	}
}

void CalculaRetardoCocinado(void)
{//Retardo=Total-Duracion
	SegundosRetardoCocinado=SegundosTotalCocinado-SegundosDuracionCocinado;
	MinutosRetardoCocinado=MinutosTotalCocinado-MinutosDuracionCocinado;
	if (SegundosRetardoCocinado>=60)
	{
		SegundosRetardoCocinado+=60;
		MinutosRetardoCocinado--;
	}
}


//Tarea de control del cocinado, abre o cierra el relé_______________________________________
void ResetProgramacionX(void)
{
	f_ProgramacionDuracion=0;
	f_ProgramacionFin=0;
	f_FinProgramacionFin=0;
	f_FinProgramacionDuracion=0;
	f_EditandoProgramacion=0;
	SegundosTotalCocinado=0;
	MinutosTotalCocinado=0;
	SegundosRetardoCocinado=0;
	MinutosRetardoCocinado=0;
	SegundosDuracionCocinado=0;
	MinutosDuracionCocinado=0;
}

void ProgramacionX(void)
{
	//el horno puede tener seleccionada una función de cocinado pero no tiene que calentar en las siguientes
	//casos
	//-Programación total .
	//-Hora no ajustada justo después de encender el horno.
	//-En el periodo de la función Hydroclean que no está dando calor.
	//-Cuando ha terminado la función Hydroclean.
	//-En el tramo de la función eco donde no calienta.
	//-Cuando ha terminado una pirólisis y el horno se está enfriando.
	//-Cuando ha terminado una temporización.

	f_ReleON=1;	//Estado por defecto del relé ON
#ifdef COMPILAR_PIROLISIS 				
	if(f_FinProgramacionDuracion||f_FinProgramacionFin||f_HoraNoValida||f_AbrirReleBloqueoTeclado||f_ECO_OFF||f_Hydro_OFF||
	f_FinHydroClean||f_FinPirolisis
    #ifdef COMPILAR_CHEF
        || (f_ReleOFFChef)
    #endif
    )
#else
	if(f_FinProgramacionDuracion||f_FinProgramacionFin||f_HoraNoValida||f_AbrirReleBloqueoTeclado||f_Hydro_OFF||f_FinHydroClean
    #ifdef COMPILAR_CHEF
        || (f_ReleOFFChef)
    #endif   
    )
#endif
		
		f_ReleON=0;//Si ha terminado de cocinar o no ha sido puesto en hora o está en modo showroom 
	
	if (f_ProgramacionDuracion||f_ProgramacionFin)
   	{	//Si está programado con hora final y/o duración
	   	 f_ReleON=0;
		if (SegundosRetardoCocinado)	//Pausa antes de empezar a cocinar, se usa cuando
		{								//se programa con hora final y duración
			SegundosRetardoCocinado--;
			if((MinutosRetardoCocinado==0) && (SegundosRetardoCocinado==0))
				f_ProgramacionFin=0;
		}
		else if (MinutosRetardoCocinado)
		{
			MinutosRetardoCocinado--;
			SegundosRetardoCocinado=59;
		}
		else
			f_ReleON=1;

		if (SegundosTotalCocinado)
			SegundosTotalCocinado--;
		else if (MinutosTotalCocinado)
		{
			MinutosTotalCocinado--;
			SegundosTotalCocinado=59;
		}
		else
		{	//Fin del cocinado
			if (!f_EditandoProgramacion)//No generar aviso cuando se está editanto una función
			{
				IniBeepAviso();
				if (f_ProgramacionDuracion)
					f_FinProgramacionDuracion=1;
				if (f_ProgramacionFin)
					f_FinProgramacionFin=1;
				f_ProgramacionDuracion=0;
				f_ProgramacionFin=0;
            #ifdef COMPILAR_CHEF
                if(f_chef){
                    EstadoChef = CHEF_FIN;
                    GoToChef();
                }
            #endif
			}	
		}
        #ifdef COMPILAR_CHEF
        if (f_chef && PorcentajeTurn)
        {
            if ( (MinutosTotalCocinado*60+SegundosTotalCocinado) < PorcentajeTurn)
            {
                PorcentajeTurn = 0;
                TimerReloj = (300000/BASE_TIEMPOS);
                EstadoChef = CHEF_VOLTEAR;
                IniBeepAviso();
                GoToChef();
            }
        }
        #endif
	}
	CalculaDuracionCocinado();		
}
	
void DisplayDuracion(void)
{
	uint16_t m;//minutos retado
	uint8_t h;//horas retardo

	m=MinutosDuracionCocinado;//obtenemos los minutos totales
	h=m/60;//obtenemos las horas
	m%=60;//obtenemos los minutos
	//h+=HoraActual;
	char2BCD(h);
	DisplayDigito7Segmentos(DISPLAY_MILES,decenas);
	DisplayDigito7Segmentos(DISPLAY_CENTENAS,unidades); 	
	char2BCD(m);
	DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
	DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
	SetLED(DISPLAY_HORAS_DP1);
	SetLED(DISPLAY_HORAS_DP2);
}

void DisplayProgramacionFin(void)
{
	uint16_t m;//minutos retado
	uint8_t h;//horas retardo

	m=MinutosTotalCocinado+HoraActual;//obtenemos los minutos totales
	h=m/60;//obtenemos las horas
	m%=60;//obtenemos los minutos
	//h+=HoraActual;
	if(h>23)char2BCD(h-24);
	else char2BCD(h);
	DisplayDigito7Segmentos(DISPLAY_MILES,decenas);
	DisplayDigito7Segmentos(DISPLAY_CENTENAS,unidades); 	
	char2BCD(m);
	DisplayDigito7Segmentos(DISPLAY_DECENAS,decenas);
	DisplayDigito7Segmentos(DISPLAY_UNIDADES,unidades);
	SetLED(DISPLAY_HORAS_DP1);
	SetLED(DISPLAY_HORAS_DP2);

}

//Modificación de los tiempos de cocinado____________________________________________________
void IncProgramacionDuracion(void)
{
//Programación total: hay que mantener invariable el tiempo total, se disminuye el retardo para aumentar la duración
//Si los segundos de duración no son 0, se resta al retardo los segundos, y si no se resta 1 minuto, comprobando
//siempre desbordamientos
//Programación duración: se suma al total 1 minuto poniendo los segundos a 0
	f_EditandoProgramacion=1;
	f_ProgramacionModificada=1;
	if (f_ProgramacionFin)
	{
		
		if (MinutosDuracionCocinado<MinutosTotalCocinado)//Aumentar la duración 1 minuto si no supera la hora final
		{
			MinutosDuracionCocinado++;
			if (SegundosDuracionCocinado!=0)			//Si había un minuto empezado se suma 1 minuto más
			{
				if (MinutosDuracionCocinado<MinutosTotalCocinado)
				{
					MinutosDuracionCocinado++;
					SegundosDuracionCocinado=0;
				}
				else
					SegundosDuracionCocinado=SegundosTotalCocinado;
			}

		}
		else
		{
			SegundosDuracionCocinado=SegundosTotalCocinado;
		}
		CalculaRetardoCocinado();
	}
	else if (MinutosTotalCocinado<(24*60-1))
	{										//<--------->
		MinutosTotalCocinado++;				//<---------->
		SegundosTotalCocinado=0;
		f_ProgramacionDuracion=0;//para que deje de contar tiempo, si no se para pasará al minuto anterior en 1s
		CalculaDuracionCocinado();
	}
	else
		f_ProgramacionModificada=0;
}

void DecProgramacionDuracion(void)
{
//Programación total: si los segundos de duración no son 0, se reduce la duración en los segundos.
//Si los segundos son 0 se baja 1 minuto
	f_EditandoProgramacion=1;
	f_ProgramacionModificada=1;
	if (f_ProgramacionFin)
	{
		if (SegundosDuracionCocinado>0)
			SegundosDuracionCocinado=0;
		else if (MinutosDuracionCocinado>0)
			MinutosDuracionCocinado--;
		else
			f_ProgramacionModificada=0;
		CalculaRetardoCocinado();
	}
	else
	{
		SegundosTotalCocinado=0;
		if (MinutosTotalCocinado>0)
			MinutosTotalCocinado--;
		f_ProgramacionDuracion=0;//para que deje de contar tiempo, si no se para pasará al minuto anterior en 1s
		CalculaDuracionCocinado();
	}
}

void IncProgramacionFin(void)
{
	f_EditandoProgramacion=1;
	f_ProgramacionModificada=1;
	if (f_ProgramacionDuracion)
	{
		if (MinutosTotalCocinado<(24*60-1))
		{
			MinutosTotalCocinado++;
			MinutosRetardoCocinado++;
		}
	}
	else
	{
		if (SegundosTotalCocinado+SegundosActual!=60)
		{
			SegundosTotalCocinado=60-SegundosActual;
			f_ProgramacionFin=1;//Necesario para que se descuente SegundosTotalCocinado a la vez que SegundosActual
		}
		else if (MinutosTotalCocinado<(24*60-2))
		{										//<--------->
			MinutosTotalCocinado++;				//<---------->
		}
	}
	CalculaDuracionCocinado();
}

void DecProgramacionFin(void)
{
	f_EditandoProgramacion=1;
	f_ProgramacionModificada=1;
	if (f_ProgramacionDuracion)
	{
		if (MinutosRetardoCocinado>0)
		{
			MinutosRetardoCocinado--;
			MinutosTotalCocinado--;
		}
		else if (SegundosRetardoCocinado>0)
		{
			SegundosTotalCocinado-=SegundosRetardoCocinado;
			SegundosRetardoCocinado=0;		
			if (SegundosTotalCocinado>59)
			{
				SegundosTotalCocinado+=60;
				MinutosTotalCocinado--;
			}
		}
	}
	else
	{
		if (MinutosTotalCocinado>0)
			MinutosTotalCocinado--;
		else 
			SegundosTotalCocinado=0;
	}
	CalculaDuracionCocinado();
}

//Funciones de comprobación después de editar un tiempo______________________________________
void FinEdicionProgramacionDuracion(void)
{
	f_ProgramacionDuracion=1;
	if ((MinutosDuracionCocinado>0)||(SegundosDuracionCocinado>0))
	{
		IniBeepOK();
	}
	else	//Si la duración se deja a 0 se cancela todo
	{
		IniBeepCorto();
		ResetProgramacionX();
	}
	f_EditandoProgramacion=0;
	f_ProgramacionModificada=0;
}

void FinEdicionProgramacionFin(void)
{
	f_ProgramacionFin=1;
	if((MinutosTotalCocinado==MinutosDuracionCocinado) && f_ProgramacionDuracion)
		f_ProgramacionFin=0;
	if ((MinutosDuracionCocinado>0)||(SegundosDuracionCocinado>0))
		IniBeepOK();
	else	//Si la duración se deja a 0 se cancela todo
		ResetProgramacionX();
	f_EditandoProgramacion=0;
	f_ProgramacionModificada=0;
}


