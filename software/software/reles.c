#include "compiler.h"
//#include "K181218.h"
#include "iodefine.h"
#include "control.h"
#ifdef COMPILAR_PIROLISIS
//#define RELE1_ON()		RELE1_1()
//#define RELE1_OFF()		RELE1_0()
//#define RELE2_ON()		RELE2_0()
//#define RELE2_OFF()		RELE2_1()
//#define RELE3_ON()		RELE3_1()
//#define RELE3_OFF()		RELE3_0()
#define RELE4_ON()		RELE4_1()
#define RELE4_OFF()		RELE4_0()
#include "BloqueoPuerta.h"
#include "reles.h"
__tiny EstadoReles_t EstadoReles;//bit a 1 indica relé activo, el pin lo activará con 0 o 1 según el hardware

inline Rele_t ReleIsOn(Rele_t reles)
{
	return (Rele_t)(EstadoReles.Reles & reles);
}

inline void ReleOn(Rele_t reles)
{
	if (!ReleIsOn(reles))
		EstadoReles.Reles|=reles;
}

inline void ReleOff(Rele_t reles)
{
	if (ReleIsOn(reles))
		EstadoReles.Reles&=~reles;
}

uint8_t AlgunReleEnergizado(void)
{
//	#if defined(COMPILAR_3340617)
//	if ((EstadoReles.Rele1==0)||//Si hay que energizar la bobina de RL1 normalmente cerrado
//		(EstadoReles.Rele3!=0)) //o RL3 normalmente abierto hay que activar los 24v al menos 100ms antes.
//		return -1;
//	return 0;
//    #endif   
//    #if defined(COMPILAR_3340618)
//    if ((EstadoReles.Rele1!=0)||//Si hay que energizar la bobina de RL1 normalmente abierto
//        (EstadoReles.Rele2==0)||//o RL2 normalmente cerrado
//        (EstadoReles.Rele3!=0)||//o RL3 normalmente abierto,
        if (EstadoReles.Rele4!=0) //o RL4 normalmente abierto hay que activar los 24v al menos 100ms antes.
        return -1;
    return 0;
//    #endif
}

void DesenergizarReles(void)
{
//    RELE1_OFF();//normalmente abierto
//    RELE2_ON();	//normalente cerrado
//    RELE3_OFF();//normalmente abierto
    RELE4_OFF();//normalmente abierto
}
void EnergizarReles(void)
{
//		if (EstadoReles.Rele1)RELE1_ON();else RELE1_OFF();
//		if (EstadoReles.Rele2)RELE2_ON();else RELE2_OFF();
//		if (EstadoReles.Rele3)RELE3_ON();else RELE3_OFF();
		if (EstadoReles.Rele4)RELE4_ON();else RELE4_OFF();
}
void CreaConsumo24v(void)
{
//	#if defined(COMPILAR_3340617)
//		RELE1_OFF();//Normalmente cerrado
//		RELE3_ON(); //Normalmente abierto
//	#endif
//	#if defined(COMPILAR_3340618)
//		RELE1_ON();//Normalmente abierto
//		RELE3_ON();//Normalmente abierto
//	#endif
}

uint8_t LeyendoPuerta(void)
{//Dice si el horno está en un estado en el que necesita leer la puerta, para activar la tensión de 24v que es nece4saria para leer la puerta
	static uint8_t t=5000/BASE_TIEMPOS;
	if (t)if (--t)			return -1;	//Primeros 5s después de reset
if (BloqueoPuerta.Orden)return -1;	//hay que bloquear o desbloquear la puerta
	if (f_PuertaCerrada){				//si se lee puerta cerrada/bloqueada, en los estados de off y piro implica puerta bloqueada y hay que desbloquearla
		if (NuevoEstadoEntradas==PIRO_HK  )return -1;
		if (NuevoEstadoEntradas==PIRO_H600)return -1;
		if (NuevoEstadoEntradas==HORNO_OFF_HK  )return -1;
		if (NuevoEstadoEntradas==HORNO_OFF_H600)return -1;
	}
	return 0;
}

void ReleX(void)
{//llamar no sincronizado con la red eléctrica para conmutar siempre en diferente punto y evitar que se acumule material siempre en el mismo contacto
//	#define COMPILAR_ACTIVAR_PRIMERO_PWR24		1	//0 primero se activan los relés, pasado un tiempo se activa PWR24, la tensión sube en condensador y relés simultáneamente y más despacio
//                                            		//1 primero se activa PWR24 y cuando el condensador de 24v ya está cargado
//	#define COMPILAR_DESACTIVAR_PRIMERO_PWR24	1	//0 primero se apagan los relés y después se apaga PWR24, el condensador de 24v se mantiene cargado porque no tiene consumo
//	                                            	//1 primero se apaga PWR24 y después se apagan los relés, el condensador de 24v puede quedar descargado
//	//COMPILAR_ACTIVAR_PRIMERO_PWR24 lo paso de 0 a 1 porque con 0 al activar un relé se activa unos milisegundos mientrs dura la tensión residual, después se desactiva el relé y se vuelve a activar cuando se activa PWR24
	if ((AlgunReleEnergizado())||LeyendoPuerta()){//Si hay que energizar la bobina de algún relé
//		if (EstadoReles.TimerPWR24<15)//ciclos de red, al menos 100ms
//			EstadoReles.TimerPWR24++;
//		else
//#if COMPILAR_ACTIVAR_PRIMERO_PWR24 //PWR24 se activa antes que los relés
			EnergizarReles();
//		PWR24_ON();
//#else
//			PWR24_ON();
//		EnergizarReles();
//#endif
	}else{//No hay que energizar ninguna bobina de relé, cerrar RL1 normalmente cerrado y abrir RL3 normalmente abierto
//		if (EstadoReles.TimerPWR24>0){
//			EstadoReles.TimerPWR24--;
//			if (EstadoReles.TimerPWR24<11)CreaConsumo24v();//Activar relés cuando PWR24 está apagado para descargar el condensador de 24v, No se compila porque es irrelevante que un condensador se quede cargado
//		}else
//#if COMPILAR_DESACTIVAR_PRIMERO_PWR24
			DesenergizarReles();
//		PWR24_OFF();
//#else
//			PWR24_OFF();
//		DesenergizarReles();
//#endif
	}
}

#endif