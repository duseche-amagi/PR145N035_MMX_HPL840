///////////////////////////////////////////////////////////////////////////////
//                                                                            /
// IAR C/C++ Compiler V1.40.1.50106 for STM8            03/Apr/2014  09:53:33 /
// Copyright 2010-2013 IAR Systems AB.                                        /
//                                                                            /
//    Source file  =  d:\Proyecto\Teka\GamaHS\software\bootloader\AESKeys.c   /
//    Command line =  d:\Proyecto\Teka\GamaHS\software\bootloader\AESKeys.c   /
//                    -e -Ohz --debug --code_model large --data_model medium  /
//                    -o d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debu /
//                    g\Obj\ --dlib_config "C:\Archivos de programa\IAR       /
//                    Systems\Embedded Workbench STM8                         /
//                    1.40\stm8\LIB\dlstm8mmn.h" -D STM8S105 -lC              /
//                    d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\ -lA d:\Proyecto\Teka\GamaHS\software\bootloader\IA /
//                    R\Debug\List\ -I d:\Proyecto\Teka\GamaHS\software\bootl /
//                    oader\IAR\..\inc\ --vregs 16                            /
//    List file    =  d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\AESKeys.s                                           /
//                                                                            /
//                                                                            /
///////////////////////////////////////////////////////////////////////////////

        NAME AESKeys

        RTMODEL "__SystemLibrary", "DLib"
        RTMODEL "__code_model", "medium_or_large"
        RTMODEL "__core", "stm8"
        RTMODEL "__data_model", "medium"
        RTMODEL "__rt_version", "4"

        PUBLIC kTable
// d:\Proyecto\Teka\GamaHS\software\bootloader\AESKeys.c
//    1 // Fichero:          AESKeys.c
//    2 // Compilador:       Freescale Codewarrior
//    3 // Tamaño de salida: 32
//    4 // Creado:           Tue Mar 18 18:36:18 2014
//    5 
//    6 //
//    7 // Description:      Este fichero es creado con la herramienta 'create' y debe
//    8 //                   ser incluido en el proyecto del bootloader.
//    9 //                   Contiene una tabla de claves AES para descrifrar el fichero
//   10 //                   cifrado usando la misma configuracion.
//   11 //
//   12 // Claves usadas:    Clave 1 = 1B808F85D188D00FDBF0CA34C0855D34541A
//   13 //                   Clave 2 = B1915308C23506727C
//   14 //                   Clave 3 = 2BCCEB324F3A336F41
//   15 //==============================================================================
//   16 
//   17 

        SECTION `.near.rodata`:CONST:REORDER:NOROOT(0)
//   18 const unsigned char kTable[32] = 
kTable:
        DC8 27, 1, 62, 46, 24, 26, 3, 237, 240, 148, 211, 4, 85, 166, 21, 13
        DC8 177, 34, 76, 70, 35, 160, 156, 62, 43, 153, 172, 146, 243, 70, 219
        DC8 160

        SECTION VREGS:DATA:REORDER:NOROOT(0)

        END
//   19 {
//   20 	0x1b, 0x01, 0x3e, 0x2e, 0x18, 0x1a, 0x03, 0xed,
//   21 	0xf0, 0x94, 0xd3, 0x04, 0x55, 0xa6, 0x15, 0x0d,
//   22 
//   23 	0xb1, 0x22, 0x4c, 0x46, 0x23, 0xa0, 0x9c, 0x3e,
//   24 
//   25 	0x2b, 0x99, 0xac, 0x92, 0xf3, 0x46, 0xdb, 0xa0,
//   26 };
// 
// 32 bytes in section .near.rodata
// 
// 32 bytes of CONST memory
//
//Errors: none
//Warnings: none
