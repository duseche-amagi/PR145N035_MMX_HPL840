#ifdef COMPILAR_CHEF

#include "compiler.h"

typedef struct {
    uint8_t temperatura;
    uint8_t tiempo;
}TablaDatos_t;

typedef struct
{
    uint8_t const * Peso;
    TablaDatos_t const * TablaH600;
    TablaDatos_t const * TablaHK;
    uint8_t PresetIndex;
    uint8_t MaxIndex;
    uint8_t TurnPercent;
    uint8_t Preheat     :1;
}TablaRecetas_t;



typedef enum
{
    CHEF_OFF = 0,       //0
    CHEF_INI,           //1
    CHEF_RECETA,        //2
    CHEF_PESO,          //3
    CHEF_TEMPERATURA,   //4
    CHEF_PRECALENTANDO, //5
    CHEF_VOLTEAR,       //6
    CHEF_COCINANDO,     //7
    CHEF_FIN,           //8
    CHEF_STANDBY,       
}
Chef_t;

extern Chef_t EstadoChef;
extern uint16_t TemperaturaChef;
extern uint8_t ProgramaChef;
extern uint16_t PorcentajeTurn;
//extern uint16_t PuntoTemperaturaChef[10];

extern void ResetControlChef(void);
extern void NotificacionVolteo(void);
extern void SeleccionarProgramaChef(uint8_t tecla);
extern void SeleccionarTemperaturaChef(uint8_t tecla);
extern void SeleccionarPesoChef(uint8_t tecla);
extern void PrecalentamientoChef(void);
extern void FinCocinadoChef(void);
extern void StandbyChef(void);
extern void ValidacionesChef(uint8_t *teclado);
extern void DisplayChef(void);
extern void IniChef(uint8_t cavidad);


#define f_chef          (EstadoChef!=0)
#define f_ReleOFFChef   (f_chef && ((EstadoChef<CHEF_PRECALENTANDO)||(EstadoChef>CHEF_COCINANDO)))

#define f_RefrigOFFChef (f_chef && (EstadoChef<CHEF_PRECALENTANDO))

#endif  