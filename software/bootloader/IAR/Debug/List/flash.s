///////////////////////////////////////////////////////////////////////////////
//                                                                            /
// IAR C/C++ Compiler V1.40.1.50106 for STM8            03/Apr/2014  15:13:17 /
// Copyright 2010-2013 IAR Systems AB.                                        /
//                                                                            /
//    Source file  =  d:\Proyecto\Teka\GamaHS\software\bootloader\flash.c     /
//    Command line =  d:\Proyecto\Teka\GamaHS\software\bootloader\flash.c -e  /
//                    -Ohz --debug --code_model large --data_model medium -o  /
//                    d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\O /
//                    bj\ --dlib_config "C:\Archivos de programa\IAR          /
//                    Systems\Embedded Workbench STM8                         /
//                    1.40\stm8\LIB\dlstm8mmn.h" -D STM8S105 -D               /
//                    RAM_EXECUTION -lC d:\Proyecto\Teka\GamaHS\software\boot /
//                    loader\IAR\Debug\List\ -lA                              /
//                    d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\ -I d:\Proyecto\Teka\GamaHS\software\bootloader\IAR /
//                    \..\inc\ --vregs 16                                     /
//    List file    =  d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\flash.s                                             /
//                                                                            /
//                                                                            /
///////////////////////////////////////////////////////////////////////////////

        NAME flash

        RTMODEL "__SystemLibrary", "DLib"
        RTMODEL "__code_model", "medium_or_large"
        RTMODEL "__core", "stm8"
        RTMODEL "__data_model", "medium"
        RTMODEL "__rt_version", "4"

        #define SHT_PROGBITS 0x1
        #define SHF_WRITE 0x1
        #define SHF_EXECINSTR 0x4

        EXTERN ?b0
        EXTERN ?b1
        EXTERN ?w0
        EXTERN ?w1
        EXTERN ?w2

        PUBLIC RAM_BorraPaginaFlash
        PUBLIC RAM_CopiaRAMaFlash
        PUBLIC ROM_VerificaPaginaBorrada
        PUBLIC VerificaFlash
        
          CFI Names cfiNames0
          CFI StackFrame CFA SP DATA
          CFI Resource A:8, XL:8, XH:8, YL:8, YH:8, SP:16, CC:8, PC:24, PCL:8
          CFI Resource PCH:8, PCE:8, ?b0:8, ?b1:8, ?b2:8, ?b3:8, ?b4:8, ?b5:8
          CFI Resource ?b6:8, ?b7:8, ?b8:8, ?b9:8, ?b10:8, ?b11:8, ?b12:8, ?b13:8
          CFI Resource ?b14:8, ?b15:8
          CFI ResourceParts PC PCE, PCH, PCL
          CFI EndNames cfiNames0
        
          CFI Common cfiCommon0 Using cfiNames0
          CFI CodeAlign 1
          CFI DataAlign 1
          CFI ReturnAddress PC CODE
          CFI CFA SP+3
          CFI A Undefined
          CFI XL Undefined
          CFI XH Undefined
          CFI YL Undefined
          CFI YH Undefined
          CFI CC Undefined
          CFI PC Frame(CFA, -2)
          CFI PCL Undefined
          CFI PCH Undefined
          CFI PCE Undefined
          CFI ?b0 Undefined
          CFI ?b1 Undefined
          CFI ?b2 Undefined
          CFI ?b3 Undefined
          CFI ?b4 Undefined
          CFI ?b5 Undefined
          CFI ?b6 Undefined
          CFI ?b7 Undefined
          CFI ?b8 SameValue
          CFI ?b9 SameValue
          CFI ?b10 SameValue
          CFI ?b11 SameValue
          CFI ?b12 SameValue
          CFI ?b13 SameValue
          CFI ?b14 SameValue
          CFI ?b15 SameValue
          CFI EndCommon cfiCommon0
        
// d:\Proyecto\Teka\GamaHS\software\bootloader\flash.c
//    1 #include "compiler.h"
//    2 #include "micro.h"
//    3 #include "loader.h"
//    4 #include "flash.h"
//    5 

        SECTION `.huge_func.textrw`:CODE:REORDER:NOROOT(0)
        SECTION_TYPE SHT_PROGBITS, SHF_WRITE | SHF_EXECINSTR
          CFI Block cfiBlock0 Using cfiCommon0
          CFI Function RAM_BorraPaginaFlash
        CODE
//    6 IN_RAM(void RAM_BorraPaginaFlash(uint_PointerAttr address))
//    7 //IN_RAM(void RAM_BorraPaginaFlash(PointerAttr uint8_t *pFlash))
//    8 {//Esta función no se puede ejecutar desde flash, debe estar en RAM
RAM_BorraPaginaFlash:
        LDW       Y, X
//    9 //	#define pFlash ((PointerAttr uint8_t *)(address.UINT32))
//   10 	//perro=6;
//   11 	WatchDog();
        MOV       L:0x50e0, #0xaa
//   12 	FLASH->CR2|=FLASH_CR2_ERASE;
        BSET      L:0x505b, #0x5
//   13 	FLASH->NCR2&=(uint8_t)(~FLASH_NCR2_NERASE);//Esto solo hace falta para STM8S, STM8L151 no
        BRES      L:0x505c, #0x5
//   14 #if defined(COMPILAR_MENOR_64K)
//   15     ((PointerAttr uint32_t *)(address))[0]=(uint32_t)0;
        CLRW      X
        LDW       S:?w0, X
        LDW       X, Y
        LD        A, S:?b0
        LD        (X), A
        LD        (L:0x1,X), A
        LD        (L:0x2,X), A
        LD        (L:0x3,X), A
//   16 #else
//   17     ((PointerAttr uint8_t *)(address))[0]=(uint8_t)0;
//   18 	((PointerAttr uint8_t *)(address))[1]=(uint8_t)0;
//   19 	((PointerAttr uint8_t *)(address))[2]=(uint8_t)0;
//   20 	((PointerAttr uint8_t *)(address))[3]=(uint8_t)0;
//   21 #endif
//   22 	while(((FLASH->IAPSR) & FLASH_IAPSR_HVOFF)==0);
??RAM_BorraPaginaFlash_0:
        BTJF      L:0x505f, #0x6, ??RAM_BorraPaginaFlash_0
//   23 }
        RETF
          CFI EndBlock cfiBlock0
//   24 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock1 Using cfiCommon0
          CFI Function ROM_VerificaPaginaBorrada
        CODE
//   25 uint8_t ROM_VerificaPaginaBorrada(uint_PointerAttr address)
//   26 {
//   27 	uint8_t size=FLASH_BLOCK_SIZE;
ROM_VerificaPaginaBorrada:
        LD        A, #0x80
//   28 	//perro=10;
//   29 	WatchDog();
        MOV       L:0x50e0, #0xaa
//   30   	while(size)
//   31   	{
//   32 		size--;
??ROM_VerificaPaginaBorrada_0:
        DEC       A
//   33   		if(0x00!=((PointerAttr uint8_t *)address)[size])return 1;//Error, algún byte no está borrado (0x00)
        CLRW      Y
        LD        YL, A
        LDW       S:?w0, X
        ADDW      Y, S:?w0
        TNZ       (Y)
        JRNE      ??ROM_VerificaPaginaBorrada_1
        TNZ       A
        JRNE      ??ROM_VerificaPaginaBorrada_0
//   34 	}
//   35 	return 0;//OK
        CLR       A
        RETF
??ROM_VerificaPaginaBorrada_1:
        LD        A, #0x1
        RETF
          CFI EndBlock cfiBlock1
//   36 }
//   37 

        SECTION `.huge_func.textrw`:CODE:REORDER:NOROOT(0)
        SECTION_TYPE SHT_PROGBITS, SHF_WRITE | SHF_EXECINSTR
          CFI Block cfiBlock2 Using cfiCommon0
          CFI Function RAM_CopiaRAMaFlash
        CODE
//   38 IN_RAM(void RAM_CopiaRAMaFlash(uint_PointerAttr address,uint8_t *pRAM,uint8_t size))
//   39 {//Esta función no se puede ejecutar desde flash, debe estar en RAM
RAM_CopiaRAMaFlash:
        LDW       S:?w2, X
        LDW       S:?w1, Y
        LD        S:?b1, A
//   40 	//perro=7;
//   41 	uint8_t c;
//   42 	WatchDog();
        MOV       L:0x50e0, #0xaa
//   43 	FLASH->CR2 |= FLASH_CR2_PRG;//Standard programming mode, borra automáticamente antes de escribir
        BSET      L:0x505b, #0x0
//   44 	FLASH->NCR2 &= (uint8_t)(~FLASH_NCR2_NPRG);//Esto solo hace falta en STM8S
        BRES      L:0x505c, #0x0
//   45 //	FLASH->CR2 |= FLASH_CR2_FPRG;//Fast programming mode, hay que borrar manualmente antes de escribir
//   46 //	FLASH->NCR2 &= (uint8_t)(~FLASH_NCR2_NFPRG);//Esto solo hace falta en STM8S
//   47 	for(c=0   ;c<size            ;c++)	((PointerAttr uint8_t *)address)[c]=pRAM[c];//copiar los datos
        CLR       S:?b0
        JRA       ??RAM_CopiaRAMaFlash_0
??RAM_CopiaRAMaFlash_1:
        CLRW      X
        EXG       A, XL
        LDW       Y, X
        ADDW      Y, S:?w1
        LD        A, (Y)
        ADDW      X, S:?w2
        LD        (X), A
        LD        A, S:?b0
        INC       A
        LD        S:?b0, A
??RAM_CopiaRAMaFlash_0:
        LD        A, S:?b0
        CP        A, S:?b1
        JRC       ??RAM_CopiaRAMaFlash_1
//   48 	for(c=size;c<FLASH_BLOCK_SIZE;c++)	((PointerAttr uint8_t *)address)[c]=0;//completar la página
        JRA       ??RAM_CopiaRAMaFlash_2
??RAM_CopiaRAMaFlash_3:
        CLRW      X
        EXG       A, XL
        ADDW      X, S:?w2
        LD        (X), A
        LD        A, S:?b1
        INC       A
        LD        S:?b1, A
??RAM_CopiaRAMaFlash_2:
        LD        A, S:?b1
        CP        A, #0x80
        JRC       ??RAM_CopiaRAMaFlash_3
//   49 	while(((FLASH->IAPSR) & FLASH_IAPSR_HVOFF)==0);
??RAM_CopiaRAMaFlash_4:
        BTJF      L:0x505f, #0x6, ??RAM_CopiaRAMaFlash_4
//   50 }
        RETF
          CFI EndBlock cfiBlock2
//   51 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock3 Using cfiCommon0
          CFI Function VerificaFlash
        CODE
//   52 uint8_t VerificaFlash(word4bytes address,uint8_t *pRAM,uint8_t size)
//   53 {
VerificaFlash:
        LDW       S:?w2, X
        LD        S:?b1, A
//   54 	#define pFlash ((PointerAttr uint8_t *)((uint_PointerAttr)(address.UINT32)))
//   55 	uint8_t c;
//   56 	//perro=9;
//   57 	WatchDog();
        MOV       L:0x50e0, #0xaa
//   58 	for(c=0;c<size;c++)	if(pFlash[c]!=pRAM[c])return 1;
        CLR       S:?b0
        JRA       ??VerificaFlash_0
??VerificaFlash_1:
        LD        A, S:?b0
        INC       A
        LD        S:?b0, A
??VerificaFlash_0:
        LD        A, S:?b0
        CP        A, S:?b1
        JRNC      ??VerificaFlash_2
        CLRW      X
        EXG       A, XL
        LDW       S:?w1, X
        LDW       X, (0x6,SP)
        ADDW      X, S:?w1
        LDW       Y, S:?w1
        ADDW      Y, S:?w2
        LD        A, (Y)
        CP        A, (X)
        JREQ      ??VerificaFlash_1
        LD        A, #0x1
        RETF
//   59 	return 0;//OK
??VerificaFlash_2:
        CLR       A
        RETF
          CFI EndBlock cfiBlock3
//   60 }

        SECTION VREGS:DATA:REORDER:NOROOT(0)

        END
//   61 
// 
//  79 bytes in section .huge_func.text
// 111 bytes in section .huge_func.textrw
// 
// 190 bytes of CODE memory
//
//Errors: none
//Warnings: none
