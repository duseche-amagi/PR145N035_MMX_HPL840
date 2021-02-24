#ifndef BLOQUEOPUERTA_H
#define BLOQUEOPUERTA_H
#ifdef COMPILAR_PIROLISIS
typedef enum{
	ORDEN_NADA				=0,
	ORDEN_BLOQUEAR_PUERTA	=1,
	ORDEN_DESBLOQUEAR_PUERTA=2,
}OrdenBloqueoPuerta_t;
typedef struct
{
	uint8_t 				PausaPuerta;
	OrdenBloqueoPuerta_t 	Orden;
	uint8_t 				Intentos;
	uint16_t 				Pausa;
	uint16_t				TiempoMotorActivo;
	uint8_t					TiempoMotorAdicional;
	uint8_t					Init		:1;
	uint8_t					Cerrado		:1;
	uint8_t 				Error		:1;
    uint8_t                 Fallo       :1; // Si cuando debe estar bloqueado se abre
}BloqueoPuerta_t;
extern BloqueoPuerta_t BloqueoPuerta;

extern void BloquearPuerta(void);
extern void DesbloquearPuerta(void);
extern void BloqueoPuertaX(void);
extern uint8_t EstadoDesbloqueoInicial(void);
extern void GuardarFallo();
extern void RecuperarFallo();
#endif
#endif//BLOQUEOPUERTA_H
