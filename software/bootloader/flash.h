#define Entero2Puntero(entero) ((__far uint8_t *)entero)	//PointerAttr

#if defined (STM8S105) || defined (STM8S005) || defined (STM8S103) || defined (STM8S003) || defined (STM8S903) || defined (STM8AF626x)
	#define COMPILAR_MENOR_64K
 	#define uint_PointerAttr uint16_t	//Used with memory Models for code smaller than 64K
	#define wordXbytes word2bytes
#else /* STM8S208 or STM8S207 or STM8AF62Ax or STM8AF52Ax */
	#define COMPILAR_MAYOR_64K
	#define uint_PointerAttr uint32_t	//Used with memory Models for code higher than 64K
	#define wordXbytes word4bytes
#endif /* STM8S105 or STM8S103 or STM8S003 or STM8S903 or STM8AF626x */

extern IN_RAM(void RAM_BorraPaginaFlash(uint_PointerAttr address));
#define BorraPaginaFlash(address) RAM_BorraPaginaFlash(address.UINT32)

extern uint8_t ROM_VerificaPaginaBorrada(uint_PointerAttr address);
#define VerificaPaginaBorrada(address)	ROM_VerificaPaginaBorrada((uint_PointerAttr)address.UINT32)

extern IN_RAM(void RAM_CopiaRAMaFlash(uint_PointerAttr address,uint8_t *pRAM,uint8_t size));
#define CopiaRAMaFlash(address,pRAM,size)	RAM_CopiaRAMaFlash((uint_PointerAttr)address.UINT32,pRAM,size)

extern uint8_t VerificaFlash(word4bytes address,uint8_t *pRAM,uint8_t size);

extern void CalculaPaginaFlash(unsigned int DireccionFlash);
//extern void Escribe1ByteFlash(unsigned int i,unsigned char c);
//extern unsigned char Lee1ByteFlash(unsigned int i);

