#ifndef LOADER_H
#define LOADER_H

#include "aes.h"

#if BUFFER_SIZE < 256
	typedef unsigned char frameindex_t;
#else
	typedef unsigned int frameindex_t;
#endif

//#if SIZE_FLASH_INTERNA <= 65536
	#define BOOTFLASH const //__flash
	#define APPFLASH  const //__flash
//#else
//	#define BOOTFLASH __far const //__farflash
//	#define APPFLASH  __far const //__hugeflash
//#endif
extern void CopyBytes(uint8 *to,uint8* from,uint16 count);
extern void Bootloader(void);
extern uint8 perro				@"MY_ZEROPAGE";

	   							//TEÓRICO	REAL		Error
#define BAUDIOS_110 	(3156)	//110		110			+0,00%
#define BAUDIOS_300		(1157)	//300		300			+0,00%
#define BAUDIOS_600		(579 )	//600		599,6		+0,07%
#define BAUDIOS_1200	(289 )	//1200		1201,2		-0,10%
#define BAUDIOS_2400	(145 )	//2400		2394,1		+0,25%
#define BAUDIOS_4800	(72  )	//4800		4821,4		-0,45%
#define BAUDIOS_9600	(36  )	//9600		9642,9		-0,45%
#define BAUDIOS_14400	(24  )	//14400		14464,3		-0,45%
#define BAUDIOS_19200	(18  )	//19200		19285,7		-0,45%
#define BAUDIOS_38400	(9   )	//38400		38571,4		-0,45%
#define BAUDIOS_56000	(6   )	//56000		57857,1		-3,32%	<--NO USAR NUNCA PORQUE TIENE MUCHO ERROR
#define BAUDIOS_57600	(6   )	//57600		57857,1		-0,45%
#define BAUDIOS_115200	(3   )	//115200	115714,3	-0,45%

#endif // LOADER_H