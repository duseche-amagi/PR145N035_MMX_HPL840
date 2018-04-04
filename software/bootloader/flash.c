#include "compiler.h"
#include "micro.h"
#include "loader.h"
#include "flash.h"

IN_RAM(void RAM_BorraPaginaFlash(uint_PointerAttr address))
//IN_RAM(void RAM_BorraPaginaFlash(PointerAttr uint8_t *pFlash))
{//Esta función no se puede ejecutar desde flash, debe estar en RAM
//	#define pFlash ((PointerAttr uint8_t *)(address.UINT32))
	//perro=6;
	WatchDog();
	FLASH->CR2 |=  FLASH_CR2_ERASE;
	FLASH->NCR2&=(~FLASH_NCR2_NERASE);//Esto solo hace falta para STM8S, STM8L151 no
#if defined(COMPILAR_MENOR_64K)
    ((PointerAttr uint32_t *)(address))[0]=(uint32_t)0;
#else
    ((PointerAttr uint8_t *)(address))[0]=(uint8_t)0;
	((PointerAttr uint8_t *)(address))[1]=(uint8_t)0;
	((PointerAttr uint8_t *)(address))[2]=(uint8_t)0;
	((PointerAttr uint8_t *)(address))[3]=(uint8_t)0;
#endif
	while(((FLASH->IAPSR) & FLASH_IAPSR_HVOFF)==0);
}

uint8_t ROM_VerificaPaginaBorrada(uint_PointerAttr address)
{
	uint8_t size=FLASH_BLOCK_SIZE;
	//perro=10;
	WatchDog();
  	while(size)
  	{
		size--;
  		if(0x00!=((PointerAttr uint8_t *)address)[size])return 1;//Error, algún byte no está borrado (0x00)
	}
	return 0;//OK
}

IN_RAM(void RAM_CopiaRAMaFlash(uint_PointerAttr address,uint8_t *pRAM,uint8_t size))
{//Esta función no se puede ejecutar desde flash, debe estar en RAM
	//perro=7;
	uint8_t c;
	WatchDog();
	FLASH->CR2 |= FLASH_CR2_PRG;//Standard programming mode, borra automáticamente antes de escribir
	FLASH->NCR2 &= (uint8_t)(~FLASH_NCR2_NPRG);//Esto solo hace falta en STM8S
//	FLASH->CR2 |= FLASH_CR2_FPRG;//Fast programming mode, hay que borrar manualmente antes de escribir
//	FLASH->NCR2 &= (uint8_t)(~FLASH_NCR2_NFPRG);//Esto solo hace falta en STM8S
	for(c=0   ;c<size            ;c++)	((PointerAttr uint8_t *)address)[c]=pRAM[c];//copiar los datos
	for(c=size;c<FLASH_BLOCK_SIZE;c++)	((PointerAttr uint8_t *)address)[c]=0;//completar la página
	while(((FLASH->IAPSR) & FLASH_IAPSR_HVOFF)==0);
}

uint8_t VerificaFlash(word4bytes address,uint8_t *pRAM,uint8_t size)
{
	#define pFlash ((PointerAttr uint8_t *)((uint_PointerAttr)(address.UINT32)))
	uint8_t c;
	//perro=9;
	WatchDog();
	for(c=0;c<size;c++)	if(pFlash[c]!=pRAM[c])return 1;
	return 0;//OK
}

