#include "compiler.h"
//#include "conmutador.h"
#include "control.h"
#include "beep.h"
#include "temperat.h"
#include "BloqueoPuerta.h"
#include "iodefine.h"

#ifdef COMPILAR_PIROLISIS

uint16_t DelayConmutador= 500;//600;
//Después de reset esperar un tiempo para que se estabilice todo
//Esperar que el conmutador esté en un estado donde pueda leer el estado de la puerta (piro o 0).
//Bucle:
//	Si la puerta está desbloqueada saltar al ajuste de reloj
//	Si la temperatura es menor que 200ºC
//		Intentar desbloquear la puerta
//		Si la temperatura es menor que 90ºC contar los intentos de desbloqueo y al llegar a 3 avisar
//Ajuste de reloj
uint8_t TimerValidacion=0;
uint8_t EstadoFallo=0;

BloqueoPuerta_t BloqueoPuerta={
	.Orden                  =ORDEN_NADA			,
	.Intentos				=0					,
	.PausaPuerta			=1000/BASE_TIEMPOS	,//dar tiempo a leer la puerta correctamente después de reset
	.Pausa					=7000/BASE_TIEMPOS	,//dar tiempo a leer la temperatura correctamente después de reset
	.TiempoMotorActivo		=0					,
	.TiempoMotorAdicional	=0					,
	.Cerrado				=0					,
	.Error					=0					,
    .Fallo                  =0                  ,
};

uint8_t BloqueoPuertaLegible(void)
{//Según el circuito del horno el bloqueo solo se puede leer en las posiciones de piro y off, en el resto solo mide si la puerta está cerrada.
	switch(NuevoEstadoEntradas/*ConmutadorEstado*/){
	default:			
        return 0;
	case HORNO_OFF_HK:
	case HORNO_OFF_H600:
	case PIRO_HK:
	case PIRO_H600:        
        if(DelayConmutador && !TimerEntradaModoTest) {
            DelayConmutador--;
            return 0;
        }
        else
            return 1;
	}
}

void MotorBloqueoPuertaON(void)
{
	f_PausaTouchBloqueo=1;
    if (BloqueoPuertaLegible())    
        RELE_BLOQUEO_PUERTA_ON ;
	BloqueoPuerta.TiempoMotorActivo++;
}
void MotorBloqueoPuertaOFF(void)
{
	BloqueoPuerta.TiempoMotorAdicional=0;
	f_PausaTouchBloqueo=0;
    if (BloqueoPuertaLegible())
        RELE_BLOQUEO_PUERTA_OFF;
	BloqueoPuerta.TiempoMotorActivo=0;
}
void BloquearPuerta(void)
{
	if (BloqueoPuerta.Orden!=ORDEN_BLOQUEAR_PUERTA){
		BloqueoPuerta.Orden=ORDEN_BLOQUEAR_PUERTA;
		BloqueoPuerta.Intentos=3;
		BloqueoPuerta.Pausa=0;
		BloqueoPuerta.TiempoMotorAdicional=0;
        BloqueoPuerta.Fallo=0;
        EstadoFallo=0;
	}
}
void DesbloquearPuerta(void)
{
	if (BloqueoPuerta.Orden!=ORDEN_DESBLOQUEAR_PUERTA && (!BloqueoPuerta.Fallo)){
		BloqueoPuerta.Orden=ORDEN_DESBLOQUEAR_PUERTA;
		BloqueoPuerta.Intentos=3;
		BloqueoPuerta.Pausa=0;
		BloqueoPuerta.TiempoMotorAdicional=0;
	}
}
void BloqueoPuertaFin(uint8_t estado)
{//Llamar cuando la puerta se ha bloqueado=1 o desbloqueado=0
	BloqueoPuerta.Cerrado=estado;
	BloqueoPuerta.TiempoMotorAdicional=0;
	BloqueoPuerta.Orden=ORDEN_NADA;
}
void BloqueoPuertaError()
{
	BloqueoPuertaFin(0);
	BloqueoPuerta.Error=1;
	IniBeepAviso();
}
void BloqueoPuertaRetry(uint16_t t)
{
	BloqueoPuerta.TiempoMotorAdicional=0;
	BloqueoPuerta.Pausa=t;
}

void BloqueoPuertaX(void)
{
	uint8_t motor=0;
	if (!BloqueoPuerta.Init){						//Después de reset no se sabe el estado del bloqueo de puerta ni de la puerta, tarda unos 700ms en estabilizarse
		if (BloqueoPuerta.PausaPuerta)				//Esperar 1s sin hacer nada
			BloqueoPuerta.PausaPuerta--;			//Después de este tiempo hay que esperar que pongan el conmutador en 0 o piro,
		else if (BloqueoPuertaLegible()){			//que son las únicas posiciones donde se mide el bloqueo de puerta
			BloqueoPuerta.Init=1;					//Cuando ya está en 0 o piro lee la puerta y
			BloqueoPuertaFin(f_PuertaCerrada);		//la guarda como bloqueo de puerta. Ya puede indicar en display si la puerta está bloqueada
            //RecuperarFallo(); // Si antes hubo fallo, el estado se recupera de eeprom
		}
	}
	if(BloqueoPuerta.Pausa)
		BloqueoPuerta.Pausa--;
	if(BloqueoPuerta.Pausa||(!BloqueoPuerta.Init)||(!BloqueoPuertaLegible())||((BloqueoPuerta.Orden==ORDEN_NADA) && (BloqueoPuerta.Cerrado==0))||( (TemperaturaHorno>250)&& (TimerForzarDesbloqueoPuerta!=0) ))
		;//No mueve el motor si la medida de temperatura no es buena (7s desde reset), o si no conoce el estado del bloqueo o si está en una posición
		//donde no se puede medir el bloqueo o si el horno está muy caliente y el klixon puede estar abierto
    else if((BloqueoPuerta.Orden==ORDEN_NADA) && (BloqueoPuerta.Cerrado) )
    {
        if( (EstadoFallo==0) && f_PuertaCerrada) if(++TimerValidacion>(2000/BASE_TIEMPOS)) { EstadoFallo=1; TimerValidacion=0;}
        if( (EstadoFallo==1) && (f_PuertaCerrada==0)){//Si se supone que el bloqueo está cerrado y se detecta puerta abierta hay una falla.
           if(++TimerValidacion>(2000/BASE_TIEMPOS)) { EstadoFallo=2; BloqueoPuerta.Fallo=1;}
        }
    }
	else if(BloqueoPuerta.Orden==ORDEN_BLOQUEAR_PUERTA){//bloquear la puerta
		if(f_PuertaCerrada){//Interruptor de puerta y de bloqueo están en serie con conmutador en 0 o piro, si se mide puerta cerrada también está bloqueada
			if(++BloqueoPuerta.TiempoMotorAdicional>=600/BASE_TIEMPOS)
				BloqueoPuertaFin(1);
		}else if(++BloqueoPuerta.TiempoMotorActivo>(10000/BASE_TIEMPOS))
			if (--BloqueoPuerta.Intentos)
				BloqueoPuertaRetry(10*(1000/BASE_TIEMPOS));
			else
				BloqueoPuertaError();
		motor=1;
	}else if((BloqueoPuerta.Orden==ORDEN_DESBLOQUEAR_PUERTA)){//desbloquear la puerta
		if(!f_PuertaCerrada){//Interruptor de puerta y de bloqueo están en serie con conmutador en 0 o piro, si se mide puerta abierta realmente está desbloqueada
			if(++BloqueoPuerta.TiempoMotorAdicional>=1500/BASE_TIEMPOS)
				BloqueoPuertaFin(0);
		}else if(++BloqueoPuerta.TiempoMotorActivo>(10000/BASE_TIEMPOS))
//			if (TemperaturaHorno>90)
				BloqueoPuertaRetry(5*60*(1000/BASE_TIEMPOS));
//			else if (--BloqueoPuerta.Intentos)
//				BloqueoPuertaRetry(5*60*(1000/BASE_TIEMPOS));
//			else
//				BloqueoPuertaError();
		motor=1;
	}
	if (motor)	MotorBloqueoPuertaON();
	else		MotorBloqueoPuertaOFF();

}

uint8_t EstadoDesbloqueoInicial(void)
{//devuelve -1 cuando termina, 0 cuando tiene cosas que hacer
	if (BloqueoPuertaLegible() && BloqueoPuerta.Init)
	{
        if (!BloqueoPuerta.Cerrado)
        {
            TimerForzarDesbloqueoPuerta = 0;
			return -1;
        }
		else if((TemperaturaHorno<200)||!TimerForzarDesbloqueoPuerta)
			DesbloquearPuerta();
    }
	return 0;
}

//#include "TestOculto.h"
//void GuardarFallo()
//{
//    word2bytes dato = { .UINT16=1 };
//    GrabarDatoEEPROM(FLAG_FALLO_BLOQUEO,dato);
//}
//
//void RecuperarFallo()
//{
//    if(LeerDatoEEPROM(FLAG_FALLO_BLOQUEO))
//    {
//        if(!BloqueoPuerta.Cerrado)
//        {
//            EstadoFallo=2;
//            BloqueoPuerta.Cerrado=1;
//            BloqueoPuerta.Fallo=1;
//        }
//        else
//        BorraDatoEEPROM(FLAG_FALLO_BLOQUEO);
//    }
//}

#endif
