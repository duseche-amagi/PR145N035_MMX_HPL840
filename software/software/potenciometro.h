#ifndef POTENCIOMETRO_H
#define POTENCIOMETRO_H
extern void PotenciometroX(void);
#ifdef COMPILAR_T300
extern uint16_t PotenciometroConsigna;
#else
extern __tiny uint8_t PotenciometroConsigna;
#endif
#endif//POTENCIOMETRO_H