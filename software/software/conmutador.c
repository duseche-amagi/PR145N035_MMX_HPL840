#include "compiler.h"
#include "iodefine.h"
#include "conmutador.h"

#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
#ifndef NDEBUG
//#define CONMUTADOR_VIRTUAL
#endif

#ifdef CONMUTADOR_VIRTUAL
Conmutador_t ConmutadorVirtual;//solo para depurar, el pin SWIM es una de las entradas de conmutador y no se puede usar el conmutador.
#endif
Conmutador_t ConmutadorEstado;
static Conmutador_t ConmutadorAnterior;
static uint8_t ConmutadorTimer;
static uint8_t Lectura=0;


Conmutador_t ConmutadorX(void)
{
#ifndef CONMUTADOR_VIRTUAL
#pragma diag_suppress=Pa082
// Your code with volatile accesses causing the warning goes here
	Conmutador_t estado=(Conmutador_t )SEL0_SEL1_SEL2_SEL3;//Warning si SEL* no están en el mismo puerto, ignorar
#pragma diag_default=Pa082
#else
	Conmutador_t estado=ConmutadorVirtual;
#endif
    if(Lectura==0)
    {
        ConmutadorAnterior=estado; Lectura++;
    }
	if (estado!=ConmutadorAnterior)
    {
        ConmutadorTimer=500/BASE_TIEMPOS;
    }
    else
    {
        if (ConmutadorTimer)ConmutadorTimer--;else
            ConmutadorEstado=estado;
    }
	ConmutadorAnterior=estado;
    return ConmutadorEstado;
}

#endif