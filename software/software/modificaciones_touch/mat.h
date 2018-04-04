extern uint8_t unidades	;
extern uint8_t decenas	;
extern uint8_t centenas	;
extern uint8_t miles	;
//extern uint8_t decenasmil;
//extern uint8_t centenasmil;
#define CRC_INICIAL 0xA5
extern uint8_t crc;
extern void char2BCD(uint8_t numero);
extern void int2BCD(uint16_t numero);
//extern void MultiplicaPor10(void);
//extern void int2cientifica4(uint16_t numero);
//extern void int2HHMM(uint16_t numero);
//extern void BorraCerosIzquierda(void);
//extern const uint8_t Bin2OneHot8[8];
//extern uint8_t Bin2OneHot(uint8_t NumeroBin);
//extern uint8_t OneHot2Bin(uint8_t NumeroOneHot);
//extern void SetBit(uint8_t *pVariable,uint8_t i);
//extern void ClrBit(uint8_t *pVariable,uint8_t i);
//extern uint8_t LeeBit(uint8_t *pVariable,uint8_t i);
//#define CalculaCRC8Ini(NuevoDato)	{crc=CRC_INICIAL;CalculaCRC8(NuevoDato);} 
extern void CalculaCRC8(uint8_t data);
extern uint8_t min8(uint8_t i1,uint8_t i2);
//#define CRC_INICIAL 0xA5
//extern void memclr(uint8_t * pBuffer, uint8_t size);
//extern void memset8(uint8_t * pBuffer, uint8_t size, uint8_t valor);
//extern void memcpy8(uint8_t * dest, uint8_t * source, uint8_t count);
//extern uint8_t  max8(uint8_t i1,uint8_t i2);
//extern uint8_t  min8(uint8_t i1,uint8_t i2);
//extern uint16_t max16(uint16_t i1,uint16_t i2);
//extern uint16_t min16(uint16_t i1,uint16_t i2);
//extern uint32_t max32(uint32_t i1,uint32_t i2);
//extern uint32_t min32(uint32_t i1,uint32_t i2);
//extern uint8_t  limitar8(uint8_t variable,uint8_t limite1,uint8_t limite2);
//extern void memcpy(uint8_t * destino, uint8_t * origen, uint8_t n);
