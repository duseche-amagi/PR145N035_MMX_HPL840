//==============================================================================
// Fichero:          AESkeys_GamaHS.h
// Compilador:       Freescale Codewarrior
// Output Size:	  -
// Creado:           Tue Mar 18 08:40:48 2014

//
// Description:      Este fichero es creado con la herramienta 'create' y debe
//                   ser incluido en el proyecto del bootloader.
//                   Contiene la información necesaria para configurar el 
//                   bootloader con las características del micro, la memoria
//                   externa y las claves .
//==============================================================================


#ifndef AESkeys_GamaHS_h
#define AESkeys_GamaHS_h


#define ORIGEN_FLASH_INTERNA       0x08000000
#define DESTINO_FLASH_INTERNA      0x08000000
#define SIZE_FLASH_INTERNA         65536
#define SIZE_PAGE_FLASH_INTERNA    1024
#define SIZE_SECTOR_FLASH_INTERNA  1024
#define ORIGEN_FLASH_EXTERNA       0x08010000
#define DESTINO_FLASH_EXTERNA      0x00000000
#define SIZE_FLASH_EXTERNA         131072
#define SIZE_PAGE_FLASH_EXTERNA    256
#define SIZE_SECTOR_FLASH_EXTERNA  32768
#define BUFFER_SIZE                1044
#define SIGNATURE                  0x16ADA8E9
#define INITIALVECTOR_3            0x779F8D04
#define INITIALVECTOR_2            0x8738A649
#define INITIALVECTOR_1            0x4A7A8409
#define INITIALVECTOR_0            0x422BE0E6
#define KEY_COUNT                  3


#endif // AESkeys_GamaHS_h
