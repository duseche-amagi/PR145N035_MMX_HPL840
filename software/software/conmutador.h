#ifndef CONMUTADOR_H
#define CONMUTADOR_H

#ifdef COMPILAR_SIN_SENAL_CONMUTADOR
/*
|   | J9               | PIN5 | PIN4 | PIN3 | PIN2 | PIN1|
|---|------------------|------|------|------|------|-----|
|   | J9               | 5    | 4    | 3    | 2    | 1   |
|   | Micro            | PC15 | PC14 | PC13 | PF8  | GND |
|   | FUNCIÓN          | Sel0 | Sel1 | Sel2 | Sel3 | GND |
|---|------------------|------|------|------|------|-----|
| 0 | OFF              | 0    | 0    | 0    | 0    | GND |
| 1 | ON               | 0    | 0    | 0    | 1    | GND |
| 2 | CHEF H600        | 1    | 0    | 0    | 1    | GND |
| 3 | HYDROCLEAN H600  | 0    | 1    | 0    | 1    | GND |
| 4 | ECO H600         | 1    | 1    | 0    | 1    | GND |
| 5 | CHEF HK          | 1    | 0    | 1    | 1    | GND |
| 6 | HYDROCLEAN HK    | 0    | 1    | 1    | 1    | GND |
| 7 | ECO HK           | 1    | 1    | 1    | 1    | GND |
*/
typedef enum{
	SelNone			= 0,					//0000 0
	Sel0			= 0x01,					//0001 1
	Sel1			= 0x02,					//0010 2
	Sel2			= 0x04,					//0100 4
	Sel3			= 0x08,					//1000 8
	Sel0Sel1		= 0x01|0x02,			//0011 3
	Sel0Sel2		= 0x01|0x04,			//0101 5
	Sel0Sel3		= 0x01|0x08,			//1001 9
	Sel1Sel2		= 0x02|0x04,			//0110 6
	Sel1Sel3		= 0x02|0x08,			//1010 10
	Sel2Sel3		= 0x04|0x08,			//1100 12
	Sel0Sel1Sel2	= 0x01|0x02|0x04,		//0111 7
	Sel0Sel1Sel3	= 0x01|0x02|0x08,		//1011 11
	Sel0Sel2Sel3	= 0x01|0x04|0x08,		//1101 13
	Sel1Sel2Sel3	= 0x02|0x04|0x08,		//1110 14
	Sel0Sel1Sel2Sel3= 0x01|0x02|0x04|0x08,	//1111 15

    // Se usa nuevo conmutador y se elimina la señal de alta de f_ConmutadorON
    SEL_60CM_FUNCION_CHEF       =(1*Sel0 | 0*Sel1 | 0*Sel2 | 1*Sel3),
    SEL_60CM_FUNCION_HYDROCLEAN	=(0*Sel0 | 1*Sel1 | 0*Sel2 | 1*Sel3),
    SEL_60CM_FUNCION_ECO		=(1*Sel0 | 1*Sel1 | 0*Sel2 | 1*Sel3),
    SEL_45CM_FUNCION_CHEF       =(1*Sel0 | 0*Sel1 | 1*Sel2 | 1*Sel3),
    SEL_45CM_FUNCION_HYDROCLEAN	=(0*Sel0 | 1*Sel1 | 1*Sel2 | 1*Sel3),
    SEL_45CM_FUNCION_ECO		=(1*Sel0 | 1*Sel1 | 1*Sel2 | 1*Sel3),


    
    
    ECO_H600                    =SEL_60CM_FUNCION_ECO           ,
    ECO_HK                      =SEL_45CM_FUNCION_ECO           ,

    HORNO_OFF                   = SelNone,
    HORNO_OFF_HK	            = HORNO_OFF,
    HORNO_OFF_H600              = HORNO_OFF,


    HYDROCLEAN_HK               = SEL_45CM_FUNCION_HYDROCLEAN   ,
    ECO1_HK			            = SEL_45CM_FUNCION_ECO,
    CHEF_HK                     = SEL_45CM_FUNCION_CHEF         ,

    HYDROCLEAN_H600             = SEL_60CM_FUNCION_HYDROCLEAN   ,
    ECO1_H600		            = SEL_60CM_FUNCION_ECO          ,

    CHEF_H600                   = SEL_60CM_FUNCION_CHEF         ,


    ESTATICO_H600               = Sel3,


}Conmutador_t;

Conmutador_t ConmutadorX(void);
#endif

#endif//CONMUTADOR_H
