//==============================================================================
// Fichero:          AESkeys.h
// Compilador:       Freescale Codewarrior
// Output Size:	  -
// Creado:           Thu Oct 22 16:54:19 2015

//
// Description:      Este fichero es creado con la herramienta 'create' y debe
//                   ser incluido en el proyecto del bootloader.
//                   Contiene la información necesaria para configurar el 
//                   bootloader con las características del micro, la memoria
//                   externa y las claves .
//==============================================================================


#ifndef AESkeys_h
#define AESkeys_h


#define ORIGEN_FLASH_INTERNA       0x00000000
#define DESTINO_FLASH_INTERNA      0x00000000
#define SIZE_FLASH_INTERNA         65536
#define SIZE_PAGE_FLASH_INTERNA    128
#define SIZE_SECTOR_FLASH_INTERNA  128
#define ORIGEN_FLASH_EXTERNA       0x00020000
#define DESTINO_FLASH_EXTERNA      0x00000000
#define SIZE_FLASH_EXTERNA         131072
#define SIZE_PAGE_FLASH_EXTERNA    256
#define SIZE_SECTOR_FLASH_EXTERNA  32768
#define BUFFER_SIZE                276
#define SIGNATURE                  0xED151561
#define INITIALVECTOR_3            0x4FBBC088
#define INITIALVECTOR_2            0x98628644
#define INITIALVECTOR_1            0x7ABAC105
#define INITIALVECTOR_0            0x1C606C6D
#define KEY_COUNT                  3


#endif // AESkeys_h
