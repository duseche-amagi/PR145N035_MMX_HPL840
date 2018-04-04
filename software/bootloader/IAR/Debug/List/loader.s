///////////////////////////////////////////////////////////////////////////////
//                                                                            /
// IAR C/C++ Compiler V1.40.1.50106 for STM8            03/Apr/2014  12:40:34 /
// Copyright 2010-2013 IAR Systems AB.                                        /
//                                                                            /
//    Source file  =  d:\Proyecto\Teka\GamaHS\software\bootloader\loader.c    /
//    Command line =  d:\Proyecto\Teka\GamaHS\software\bootloader\loader.c    /
//                    -e -Ohz --debug --code_model large --data_model medium  /
//                    -o d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debu /
//                    g\Obj\ --dlib_config "C:\Archivos de programa\IAR       /
//                    Systems\Embedded Workbench STM8                         /
//                    1.40\stm8\LIB\dlstm8mmn.h" -D STM8S105 -D               /
//                    RAM_EXECUTION -lC d:\Proyecto\Teka\GamaHS\software\boot /
//                    loader\IAR\Debug\List\ -lA                              /
//                    d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\ -I d:\Proyecto\Teka\GamaHS\software\bootloader\IAR /
//                    \..\inc\ --vregs 16                                     /
//    List file    =  d:\Proyecto\Teka\GamaHS\software\bootloader\IAR\Debug\L /
//                    ist\loader.s                                            /
//                                                                            /
//                                                                            /
///////////////////////////////////////////////////////////////////////////////

        NAME loader

        RTMODEL "__SystemLibrary", "DLib"
        RTMODEL "__code_model", "medium_or_large"
        RTMODEL "__core", "stm8"
        RTMODEL "__data_model", "medium"
        RTMODEL "__rt_version", "4"

        EXTERN ?and32_l0_l0_0x
        EXTERN ?b0
        EXTERN ?epilogue_w4
        EXTERN ?load32_0x_l0
        EXTERN ?load32_l0_0x
        EXTERN ?longfarg16_v_w0_a
        EXTERN ?or32_l0_l0_l1
        EXTERN ?push_w4
        EXTERN ?sll32_l0_l0_a
        EXTERN ?srl32_l0_l0_a
        EXTERN ?w0
        EXTERN ?w1
        EXTERN ?w2
        EXTERN ?w3
        EXTERN ?w4
        EXTERN ?xor32_l0_l0_0x
        EXTERN RAM_BorraPaginaFlash
        EXTERN RAM_CopiaRAMaFlash
        EXTERN ROM_VerificaPaginaBorrada
        EXTERN VerificaFlash
        EXTERN aesDecrypt
        EXTERN aesInit

        PUBLIC CalculaCRC
        PUBLIC CopyBytes
        PUBLIC EnviaByteErrorSCI
        PUBLIC EnviaByteSCI
        PUBLIC GoAddress
        PUBLIC GoToApp
        PUBLIC MainUserApplication
        PUBLIC RecibeByteSCI
        PUBLIC address
        PUBLIC c
        PUBLIC chainCipherBlock
        PUBLIC comando
        PUBLIC crc
        PUBLIC d
        PUBLIC errores
        PUBLIC frameSize
        PUBLIC initialVector
        PUBLIC m
        PUBLIC main
        PUBLIC n
        PUBLIC nBytes
        PUBLIC p
        PUBLIC rxBuffer
        PUBLIC tempbuf
        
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
        
        
          CFI Common cfiCommon1 Using cfiNames0
          CFI CodeAlign 1
          CFI DataAlign 1
          CFI ReturnAddress PC CODE
          CFI CFA SP+3
          CFI A SameValue
          CFI XL SameValue
          CFI XH SameValue
          CFI YL SameValue
          CFI YH SameValue
          CFI CC Undefined
          CFI PC Frame(CFA, -2)
          CFI PCL Undefined
          CFI PCH Undefined
          CFI PCE Undefined
          CFI ?b0 SameValue
          CFI ?b1 SameValue
          CFI ?b2 SameValue
          CFI ?b3 SameValue
          CFI ?b4 SameValue
          CFI ?b5 SameValue
          CFI ?b6 SameValue
          CFI ?b7 SameValue
          CFI ?b8 SameValue
          CFI ?b9 SameValue
          CFI ?b10 SameValue
          CFI ?b11 SameValue
          CFI ?b12 SameValue
          CFI ?b13 SameValue
          CFI ?b14 SameValue
          CFI ?b15 SameValue
          CFI EndCommon cfiCommon1
        
// d:\Proyecto\Teka\GamaHS\software\bootloader\loader.c
//    1 #include "compiler.h"
//    2 #include "micro.h"
//    3 #include "loader.h"
//    4 #include "aes.h"
//    5 #include "flash.h"
//    6 
//    7 #define RESET_REMAPEADO	0x9000	//!!!!!!!!!!!IMPORTANTE: este número debe conincidir con la configuración del linker (archivo icf)
//    8 
//    9 #define COMPILAR_USART2
//   10 #define USART_LOADER	UART2
//   11 
//   12 #ifdef STM8S105
//   13 	#ifdef COMPILAR_USART2
//   14 		#define USART_SR_RXNE	UART2_SR_RXNE
//   15 		#define USART_SR_TXE	UART2_SR_TXE
//   16 	#endif
//   17 #endif
//   18 	
//   19 #if defined(COMPILAR_USART1)
//   20 	#ifdef CLK_PCKENR1_UART1
//   21 		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART1;//Habilitar reloj de la UART1
//   22 	#else
//   23 		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_USART1;//Habilitar reloj de la USART1 del STM8L151
//   24 	#endif
//   25 	#define USART_CR1_R8		UART1_CR1_R8
//   26 	#define USART_CR1_T8      	UART1_CR1_T8
//   27 	#define USART_CR1_USARTD  	UART1_CR1_UARTD
//   28 	#define USART_CR1_M       	UART1_CR1_M
//   29 	#define USART_CR1_WAKE    	UART1_CR1_WAKE
//   30 	#define USART_CR1_PCEN    	UART1_CR1_PCEN
//   31 	#define USART_CR1_PS      	UART1_CR1_PS
//   32 	#define USART_CR1_PIEN    	UART1_CR1_PIEN
//   33 	#define USART_CR2_TIEN    	UART1_CR2_TIEN 
//   34 	#define USART_CR2_TCIEN   	UART1_CR2_TCIEN
//   35 	#define USART_CR2_RIEN    	UART1_CR2_RIEN 
//   36 	#define USART_CR2_ILIEN   	UART1_CR2_ILIEN
//   37 	#define USART_CR2_TEN     	UART1_CR2_TEN  
//   38 	#define USART_CR2_REN     	UART1_CR2_REN  
//   39 	#define USART_CR2_RWU     	UART1_CR2_RWU  
//   40 	#define USART_CR2_SBK     	UART1_CR2_SBK  
//   41 	#ifdef UART1_SR_TC
//   42 		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART1_SR_TC)==0)
//   43 	#else
//   44 		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
//   45 	#endif
//   46 #elif defined(COMPILAR_USART2)
//   47 	#ifdef CLK_PCKENR1_UART2
//   48 		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART2;//Habilitar reloj de la UART2
//   49 	#else
//   50 		#define UART_CLK_ENABLE()	CLK->PCKENR3|=CLK_PCKENR3_USART2;//Habilitar reloj de la USART2	del STM8L151
//   51 	#endif
//   52 	#define USART_CR1_R8		UART2_CR1_R8
//   53 	#define USART_CR1_T8      	UART2_CR1_T8
//   54 	#define USART_CR1_USARTD  	UART2_CR1_UARTD
//   55 	#define USART_CR1_M       	UART2_CR1_M
//   56 	#define USART_CR1_WAKE    	UART2_CR1_WAKE
//   57 	#define USART_CR1_PCEN    	UART2_CR1_PCEN
//   58 	#define USART_CR1_PS      	UART2_CR1_PS
//   59 	#define USART_CR1_PIEN    	UART2_CR1_PIEN
//   60 	#define USART_CR2_TIEN    	UART2_CR2_TIEN 
//   61 	#define USART_CR2_TCIEN   	UART2_CR2_TCIEN
//   62 	#define USART_CR2_RIEN    	UART2_CR2_RIEN 
//   63 	#define USART_CR2_ILIEN   	UART2_CR2_ILIEN
//   64 	#define USART_CR2_TEN     	UART2_CR2_TEN  
//   65 	#define USART_CR2_REN     	UART2_CR2_REN  
//   66 	#define USART_CR2_RWU     	UART2_CR2_RWU  
//   67 	#define USART_CR2_SBK     	UART2_CR2_SBK  
//   68 	#ifdef UART2_SR_TC
//   69 		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART2_SR_TC)==0)
//   70 	#else
//   71 		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
//   72 	#endif
//   73 #elif defined(COMPILAR_USART3)
//   74 	#ifdef CLK_PCKENR1_UART3
//   75 		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART3;//Habilitar reloj de la UART3
//   76 	#else
//   77 		#define UART_CLK_ENABLE()	CLK->PCKENR3|=CLK_PCKENR3_USART3;//Habilitar reloj de la USART3 del STM8L151
//   78 	#endif
//   79 	#define USART_CR1_R8		UART3_CR1_R8
//   80 	#define USART_CR1_T8      	UART3_CR1_T8
//   81 	#define USART_CR1_USARTD  	UART3_CR1_UARTD
//   82 	#define USART_CR1_M       	UART3_CR1_M
//   83 	#define USART_CR1_WAKE    	UART3_CR1_WAKE
//   84 	#define USART_CR1_PCEN    	UART3_CR1_PCEN
//   85 	#define USART_CR1_PS      	UART3_CR1_PS
//   86 	#define USART_CR1_PIEN    	UART3_CR1_PIEN
//   87 	#define USART_CR2_TIEN    	UART3_CR2_TIEN 
//   88 	#define USART_CR2_TCIEN   	UART3_CR2_TCIEN
//   89 	#define USART_CR2_RIEN    	UART3_CR2_RIEN 
//   90 	#define USART_CR2_ILIEN   	UART3_CR2_ILIEN
//   91 	#define USART_CR2_TEN     	UART3_CR2_TEN  
//   92 	#define USART_CR2_REN     	UART3_CR2_REN  
//   93 	#define USART_CR2_RWU     	UART3_CR2_RWU  
//   94 	#define USART_CR2_SBK     	UART3_CR2_SBK  
//   95 	#ifdef UART3_SR_TC
//   96 		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART3_SR_TC)==0)
//   97 	#else
//   98 		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
//   99 	#endif
//  100 #endif
//  101 
//  102 
//  103 
//  104 
//  105 //typedef FAR void (*)(void) TFunction;
//  106 typedef  void (*TFunction)(void);
//  107 
//  108 //main application code (user reset) - init user code start - to interrupt table reset jump

        SECTION `.near.rodata`:CONST:REORDER:NOROOT(0)
//  109 const TFunction MainUserApplication = (TFunction)RESET_REMAPEADO;
MainUserApplication:
        DC24 9000H
//  110 //address for GO command

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  111 TFunction GoAddress;
GoAddress:
        DS8 3
//  112 
//  113 //-------------------------------------------------------Comunicaciones------------------------------------------------------------
//  114 //El micro empieza la comunicación enviando START al ordenador, que debe estar esperando y responder rápidamente.
//  115 //El ordenador envía frames al micro. Cada frame tiene:
//  116 //Tamaño - Firma - comando - CRC
//  117 //El tamaño es de firma+comando+CRC
//  118 //La firma y el comando están encriptados con la misma clave que tiene guardada el micro.
//  119 //Formato de los comandos que el ordenador envía al micro:
//  120 //Bytes		Descripción
//  121 //1			Tipo de frame (Borrar, escribir, ...), también indica el tipo de memoria (flash interna, flash externa...)
//  122 //3			Dirección (HH.H.L.LL) del primer byte de la memoria
//  123 //2			Tamaño (H.L) de los datos que vienen a continuación
//  124 //n			Datos
//  125 //2			crc
//  126 //El micro contesta ACK si el CRC es correcto, la firma es correcta, el comando se ejecuta correctamente. En otro caso un error
//  127 
//  128 //Protocolo de comunicaciones
//  129 #define COMANDO_EOF 					0
//  130 #define COMANDO_BORRAR_FLASH_INTERNA 	1
//  131 #define COMANDO_ESCRIBIR_FLASH_INTERNA 	2
//  132 #define COMANDO_LEER_FLASH_INTERNA	 	3
//  133 #define COMANDO_BORRAR_FLASH_EXTERNA	4
//  134 #define COMANDO_ESCRIBIR_FLASH_EXTERNA	5
//  135 #define COMANDO_LEER_FLASH_EXTERNA		6
//  136 #define COMANDO_RESET 					7
//  137 
//  138 #define START							(0xFC)
//  139 #define ACK								(0x03)
//  140 #define ERROR_MEMORIA					(0x13)
//  141 #define ERROR_FIRMA						(0x23)
//  142 #define ERROR_CRC						(0x33)
//  143 #define ERROR_FORMATO					(0x43)
//  144 
//  145 //FREESCALE#ifdef COMPILAR_BOOTLOADER_SCI1
//  146 //FREESCALE	#define SCIS1_RDRF	SCI1S1_RDRF
//  147 //FREESCALE	#define SCID		SCI1D
//  148 //FREESCALE	#define SCIS1_TDRE	SCI1S1_TDRE
//  149 //FREESCALE#endif
//  150 //FREESCALE#ifdef COMPILAR_BOOTLOADER_SCI2
//  151 //FREESCALE	#define SCIS1_RDRF	SCI2S1_RDRF
//  152 //FREESCALE	#define SCID		SCI2D
//  153 //FREESCALE	#define SCIS1_TDRE	SCI2S1_TDRE
//  154 //FREESCALE#endif
//  155 
//  156 //struct
//  157 //{
//  158 //	uint8 Firma		;
//  159 //	uint8 Crc		;
//  160 //	uint8 Borrar	;
//  161 //	uint8 Escribir	;
//  162 //}error 				;//!!!!!!!!para depurar
//  163 //uint8 perro			;//!!!!!!!!para depurar

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  164 uint8 errores			;//cuenta el número de errores detectados para salir del bootloader y no quedarse bloqueado con la placa de relés
errores:
        DS8 1

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  165 frameindex_t frameSize	;//tamaño del frame
frameSize:
        DS8 2

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  166 frameindex_t n			;//cuenta el número de bytes recibidos en el frame
n:
        DS8 2

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  167 uint8 *p				;//Puntero al buffer de recepción
p:
        DS8 2

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  168 uint16 crc				;//para calcular crc en micros S08
crc:
        DS8 2

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  169 uint8  c				;//para bucles del los micros S08 porque es más rápido en MY_ZEROPAGE que en la pila
c:
        DS8 1

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  170 uint8  d				;//para calcular el CRC en S08 más rápido en MY_ZEROPAGE
d:
        DS8 1

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  171 uint32 m				;//para calcular el CRC en S08 más rápido en MY_ZEROPAGE
m:
        DS8 4

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  172 uint8 comando			;//comando recibido en el frame
comando:
        DS8 1

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  173 word4bytes address		;//dirección de memoria recibida en el comando
address:
        DS8 4

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  174 word2bytes nBytes		;//tamaño recibido en el comando
nBytes:
        DS8 2

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  175 unsigned char chainCipherBlock[16];		// Buffer for Cipher Block Unchaining
chainCipherBlock:
        DS8 16
//  176 #if KEY_COUNT > 0

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  177 uint8 tempbuf[256]; //Buffer temporal para aesInit, estático porque en la pila da problemas
tempbuf:
        DS8 256
//  178 #endif

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//  179 uint8 rxBuffer[BUFFER_SIZE];		//Buffer de recepción del frame
rxBuffer:
        DS8 276
//  180 
//  181 void GoToApp(void)
//  182 {
//  183 	//reset stack pointer (lower byte - because compiler decreases SP with some bytes)			
//  184 	asm("LDW X,  SP ");
//  185 	asm("LD  A,  $FF");
//  186 	asm("LD  XL, A  ");
//  187 	asm("LDW SP, X  ");
//  188 	asm("JPF $9000");
//  189 	ILOP_RESET();	//Reset por código de instrucción ilegal (0x75) 
//  190 }
//  191 
//  192 #define CRC_SIZE 2
//  193 #define CRC_SEED 0xAA55
//  194 void CalculaCRC(uint8 *pOrigen,uint16 size)
//  195 {
//  196 	#define crcPoly 0x1021
//  197 	//perro=100;
//  198 
//  199 	crc=CRC_SEED;
//  200 	while(size)
//  201 	{
//  202 		if (size>=128)d=64;
//  203 		else		  d=(uint8)size;
//  204 		size-=d;
//  205 		WatchDog();
//  206 		do{
//  207 			m=(((unsigned long)crc<<8)|*pOrigen++)&0x00FFFFFF;
//  208 			for (c=0;c<8;c++)
//  209 				if ((m<<=1) & 0x1000000)
//  210 					m^=((unsigned long)crcPoly << 8);
//  211 			crc=(uint16)(m>>8);
//  212 		}while(--d);
//  213 	}
//  214 	//perro=101;
//  215 }
//  216 
//  217 //uint8 testCRC[18];
//  218 //uint16 i;
//  219 //uint16 VerificaCRC(void)
//  220 //{
//  221 //	for(i=0;i<16;i++)testCRC[i]=i;
//  222 //	testCRC[16]=0;
//  223 //	testCRC[17]=0;
//  224 //	i=CalculaCRC(testCRC,18);
//  225 //	testCRC[16]=i>>8;
//  226 //	testCRC[17]=i;
//  227 //	i=CalculaCRC(testCRC,18);
//  228 //	if (i)
//  229 //	return 1;
//  230 //	return 0;
//  231 //}
//  232 
//  233 
//  234 #if KEY_COUNT > 0

        SECTION `.near.rodata`:CONST:REORDER:NOROOT(0)
//  235 BOOTFLASH unsigned char initialVector[16] =
initialVector:
        DC8 119, 159, 141, 4, 135, 56, 166, 73, 74, 122, 132, 9, 66, 43, 224
        DC8 230

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock0 Using cfiCommon0
          CFI Function EnviaByteErrorSCI
        CODE
EnviaByteErrorSCI:
        LD        S:?b0, A
        LD        A, L:errores
        INC       A
        LD        L:errores, A
        CP        A, #0x40
        JRC       ??EnviaByteErrorSCI_0
        JPF       GoToApp
??EnviaByteErrorSCI_0:
        LD        A, S:?b0
          CFI EndBlock cfiBlock0
        REQUIRE EnviaByteSCI
        ;               // Fall through to label EnviaByteSCI

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock1 Using cfiCommon0
          CFI Function EnviaByteSCI
        CODE
EnviaByteSCI:
??EnviaByteSCI_0:
        BTJF      L:0x5240, #0x7, ??EnviaByteSCI_0
        LD        L:0x5241, A
        MOV       L:0x50e0, #0xaa
        RETF
          CFI EndBlock cfiBlock1

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock2 Using cfiCommon0
          CFI Function RecibeByteSCI
        CODE
RecibeByteSCI:
        LD        A, #0x80
??RecibeByteSCI_0:
        MOV       L:0x50e0, #0xaa
        LDW       Y, #0x400
??RecibeByteSCI_1:
        DECW      Y
        JREQ      ??RecibeByteSCI_2
        BTJF      L:0x5240, #0x5, ??RecibeByteSCI_1
        LD        A, L:0x5241
        LD        (X), A
        CLR       A
        RETF
??RecibeByteSCI_2:
        DEC       A
        JRNE      ??RecibeByteSCI_0
        LD        A, #0x1
        RETF
          CFI EndBlock cfiBlock2

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock3 Using cfiCommon0
          CFI Function CopyBytes
        CODE
CopyBytes:
        LDW       S:?w1, X
        LDW       X, Y
        MOV       L:0x50e0, #0xaa
??CopyBytes_0:
        LD        A, (X)
        LD        [S:?w1.w], A
        LDW       Y, S:?w1
        INCW      Y
        LDW       S:?w1, Y
        INCW      X
        LDW       Y, S:?w0
        DECW      Y
        LDW       S:?w0, Y
        JRNE      ??CopyBytes_0
        RETF
          CFI EndBlock cfiBlock3

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock4 Using cfiCommon0
          CFI Function CalculaCRC
        CODE
CalculaCRC:
        CALLF     L:?push_w4
          CFI ?b9 Frame(CFA, -3)
          CFI ?b8 Frame(CFA, -4)
          CFI CFA SP+5
        LDW       S:?w4, X
        LDW       X, #0xaa55
        LDW       L:crc, X
??CalculaCRC_0:
        TNZW      Y
        JRNE      ??lb_2
        JPF       ??CalculaCRC_1
??lb_2:
        CPW       Y, #0x80
        JRC       ??CalculaCRC_2
        MOV       L:d, #0x40
        JRA       ??CalculaCRC_3
??CalculaCRC_2:
        LD        A, YL
        LD        L:d, A
??CalculaCRC_3:
        LD        A, L:d
        CLRW      X
        LD        XL, A
        LDW       S:?w0, X
        LDW       X, Y
        SUBW      X, S:?w0
        LDW       Y, X
        MOV       L:0x50e0, #0xaa
??CalculaCRC_4:
        LD        A, [S:?w4.w]
        CLRW      X
        LD        XL, A
        LDW       S:?w3, X
        CLRW      X
        LDW       S:?w2, X
        LDW       X, L:crc
        LDW       S:?w1, X
        CLRW      X
        LDW       S:?w0, X
        LD        A, #0x8
        CALLF     L:?sll32_l0_l0_a
        CALLF     L:?or32_l0_l0_l1
        LDW       X, #m
        CALLF     L:?load32_0x_l0
        LDW       X, S:?w4
        INCW      X
        LDW       S:?w4, X
        CLR       L:c
??CalculaCRC_5:
        LDW       X, #m
        CALLF     L:?load32_l0_0x
        LD        A, #0x1
        CALLF     L:?sll32_l0_l0_a
        LDW       X, #m
        CALLF     L:?load32_0x_l0
        LDW       S:?w2, X
        CLRW      X
        LDW       S:?w1, X
        INCW      X
        SWAPW     X
        LDW       S:?w0, X
        LDW       X, S:?w2
        CALLF     L:?and32_l0_l0_0x
        LDW       X, S:?w0
        JRNE      ??CalculaCRC_6
        LDW       X, S:?w1
??CalculaCRC_6:
        JREQ      ??CalculaCRC_7
        LDW       X, #0x2100
        LDW       S:?w1, X
        SWAPW     X
        SRLW      X
        LDW       S:?w0, X
        LDW       X, S:?w2
        CALLF     L:?xor32_l0_l0_0x
        CALLF     L:?load32_0x_l0
??CalculaCRC_7:
        LD        A, L:c
        INC       A
        LD        L:c, A
        CP        A, #0x8
        JRC       ??CalculaCRC_5
        LDW       X, #m
        CALLF     L:?load32_l0_0x
        LD        A, #0x8
        CALLF     L:?srl32_l0_l0_a
        LDW       X, S:?w1
        LDW       L:crc, X
        LD        A, L:d
        DEC       A
        LD        L:d, A
        JREQ      ??lb_3
        JPF       ??CalculaCRC_4
??lb_3:
        JPF       ??CalculaCRC_0
??CalculaCRC_1:
        JPF       L:?epilogue_w4
          CFI EndBlock cfiBlock4

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock5 Using cfiCommon0
          CFI Function GoToApp
        CODE
GoToApp:
        LDW X,  SP 
        LD  A,  $FF
        LD  XL, A  
        LDW SP, X  
        JPF $9000
        DC8 0x75
        RETF
          CFI EndBlock cfiBlock5
//  236 {
//  237 	(unsigned char)((INITIALVECTOR_3 & 0xFF000000) >> 24),
//  238 	(unsigned char)((INITIALVECTOR_3 & 0x00FF0000) >> 16),
//  239 	(unsigned char)((INITIALVECTOR_3 & 0x0000FF00) >> 8	),
//  240 	(unsigned char)((INITIALVECTOR_3 & 0x000000FF) >> 0	),
//  241 	(unsigned char)((INITIALVECTOR_2 & 0xFF000000) >> 24),
//  242 	(unsigned char)((INITIALVECTOR_2 & 0x00FF0000) >> 16),
//  243 	(unsigned char)((INITIALVECTOR_2 & 0x0000FF00) >> 8	),
//  244 	(unsigned char)((INITIALVECTOR_2 & 0x000000FF) >> 0	),
//  245 	(unsigned char)((INITIALVECTOR_1 & 0xFF000000) >> 24),
//  246 	(unsigned char)((INITIALVECTOR_1 & 0x00FF0000) >> 16),
//  247 	(unsigned char)((INITIALVECTOR_1 & 0x0000FF00) >> 8	),
//  248 	(unsigned char)((INITIALVECTOR_1 & 0x000000FF) >> 0	),
//  249 	(unsigned char)((INITIALVECTOR_0 & 0xFF000000) >> 24),
//  250 	(unsigned char)((INITIALVECTOR_0 & 0x00FF0000) >> 16),
//  251 	(unsigned char)((INITIALVECTOR_0 & 0x0000FF00) >> 8	),
//  252 	(unsigned char)((INITIALVECTOR_0 & 0x000000FF) >> 0	)
//  253 };
//  254 #endif // KEY_COUNT > 0
//  255 
//  256 void CopyBytes(uint8 *to,uint8* from,uint16 count)
//  257 {
//  258 	//perro=1;
//  259 	WatchDog();
//  260 	do
//  261 	{
//  262 		*to=*from;
//  263 		to++;
//  264 		from++;
//  265 	}while(--count);
//  266 }
//  267 
//  268 unsigned char RecibeByteSCI(uint8_t *pRAM)
//  269 {
//  270 //	uint8 c=64;//Cambiar este valor para cambiar el tiempo que está esperando datos del ordenador
//  271 	uint8 c=128;//Cambiar este valor para cambiar el tiempo que está esperando datos del ordenador
//  272 	uint16 t;
//  273 	//perro=2;
//  274 	do
//  275 	{
//  276 		WatchDog();
//  277 		t=1024;
//  278 		while(--t)if((USART_LOADER->SR) & USART_SR_RXNE){*pRAM=USART_LOADER->DR;return 0;}
//  279 //		while(--t)if((USART_LOADER->SR) & USART_SR_RXNE)return USART_LOADER->DR;
//  280 	}while(--c);
//  281 //	ILOP_RESET();//Si no recibe nada en un tiempo se resetea para salir del bootloader
//  282 	return 1;
//  283 }
//  284 void EnviaByteSCI(unsigned char d)
//  285 {
//  286 	//perro=3;
//  287 
//  288 	//wait for Tx empty
//  289 	while(((USART_LOADER->SR) & USART_SR_TXE)==0);//esperar registro de transmisión vacío
//  290 	USART_LOADER->DR=d;//enviar byte
//  291 	//wait for transmission complete
//  292 //	while(((USART_LOADER->SR) & USART_SR_TC)==0);//esperar fin de transmisión
//  293 	WatchDog();
//  294 }
//  295 
//  296 void EnviaByteErrorSCI(uint8 d)
//  297 {
//  298 	/*error.Borrar++;*/
//  299 	/*error.Firma++;*/
//  300 	/*error.Crc++;*/
//  301 	if (++errores>=64)	{GoToApp();}//Reset después de muchos errores porque puede que no esté conectado al ordenador sino a otra placa
//  302 	else				EnviaByteSCI(d);
//  303 }
//  304 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock6 Using cfiCommon0
          CFI Function main
        CODE
//  305 void main(void)
//  306 {//Después de reset siempre ejecuta el bootloader porque la placa normalmente nunca se resetea porque tiene pila
//  307 //Si después de un tiempo no recibe nada por USART_LOADER salta a la aplicación.
//  308 	disableInterrupts();	//deshabilitar interrupciones
main:
        SIM
//  309 	CLK->CKDIVR=0x00;//System clock source/1 --> 16MHz
        CLR       L:0x50c6
//  310 
//  311 	UART_CLK_ENABLE();
        BSET      L:0x50c7, #0x3
//  312 
//  313 //Configurar pines RX2/TX2
//  314 //	ODR	putput
//  315 //	IDR	input
//  316 //	DDR	1=salida, 0=entrada
//  317 //	CR1	1=salida push-pull o entrada con pull-up, 0=salida open drain o entrada sin pull-up
//  318 //	CR2	1=salida rápida o entrada con interrupción, 0=salida lenta o entrada sin interrupción	//slow=2MHz, fast=10MHz
//  319 	#define PULL_SI	1	//CR1
//  320 	#define PULL_NO	0	//CR1
//  321 	#define IRQ_SI	1	//CR2
//  322 	#define IRQ_NO	0	//CR2
//  323 	#define FAST_SI	1	//CR2
//  324 	#define FAST_NO	0	//CR2
//  325 	#define SALIDA	1	//DDR
//  326 	#define ENTRADA	0	//DDR
//  327 //	GPIO_Mode	In_PU_No_IT	In_PU_IT	In_FL_No_IT	In_FL_IT	Out_PP_Low_Slow	Out_PP_High_Slow
//  328 //				PULL_SI	+	PULL_SI	+	PULL_NO	+	PULL_NO	+	PULL_SI	+		PULL_SI	+		
//  329 //				IRQ_NO	+	IRQ_SI	+	FAST_NO	+	FAST_NO	+	FAST_NO	+		FAST_NO	+		
//  330 //				0		+	0		+	0		+	0		+	0		+		1		+		
//  331 //				ENTRADA	+	ENTRADA	+	ENTRADA	+	ENTRADA	+	SALIDA	+		SALIDA	+		
//  332 
//  333 //				HYDRO_SEL0		SWIM			HYDRO_SEL1		HYDRO_SEL2		ZUM				TX				RX				SYNC50HZ
//  334 //				In_PU_No_IT  	Out_PP_Low_Slow	In_PU_No_IT  	In_PU_No_IT  	Out_PP_High_SlowIn_PU_No_IT  	In_PU_No_IT  	In_PU_No_IT
//  335 	GPIOD->CR1=	0x01*PULL_SI	+0x02*PULL_SI	+0x04*PULL_SI	+0x08*PULL_SI	+0x10*PULL_SI	+0x20*PULL_SI	+0x40*PULL_SI	+0x80*PULL_SI	;//PULL_SI, PULL_NO
        MOV       L:0x5012, #0xff
//  336 	GPIOD->CR2=	0x01*FAST_NO	+0x02*IRQ_NO	+0x04*IRQ_NO	+0x08*IRQ_NO	+0x10*IRQ_NO	+0x20*FAST_NO	+0x40*IRQ_NO	+0x80*IRQ_NO	;//IRQ_SI, IRQ_NO, FAST_SI, FAST_NO
        CLR       L:0x5013
//  337 	GPIOD->ODR=	0x01*0			+0x02*0			+0x04*0			+0x08*0			+0x10*0			+0x20*1			+0x40*1			+0x80*0			;//Valor como salida
        MOV       L:0x500f, #0x60
//  338 	GPIOD->DDR=	0x01*ENTRADA	+0x02*ENTRADA	+0x04*ENTRADA	+0x08*ENTRADA	+0x10*ENTRADA	+0x20*SALIDA	+0x40*ENTRADA	+0x80*ENTRADA	;//ENTRADA, SALIDA
        MOV       L:0x5011, #0x20
//  339 
//  340 	USART_LOADER->CR1=	0*USART_CR1_R8		+//Receive Data bit 8
//  341 						0*USART_CR1_T8      +//Transmit data bit 8
//  342 						0*USART_CR1_USARTD  +//USART Disable (for low power consumption)
//  343 						0*USART_CR1_M       +//Word length mask
//  344 						0*USART_CR1_WAKE    +//Wake-up method mask
//  345 						0*USART_CR1_PCEN    +//Parity Control Enable mask
//  346 						0*USART_CR1_PS      +//USART Parity Selection
//  347 						0*USART_CR1_PIEN    ;//USART Parity Interrupt Enable mask
        CLR       L:0x5244
//  348 	USART_LOADER->CR2=	0*USART_CR2_TIEN    +//Transmitter Interrupt Enable mask
//  349 						0*USART_CR2_TCIEN   +//TransmissionComplete Interrupt Enable mask
//  350 						0*USART_CR2_RIEN    +//Receiver Interrupt Enable mask
//  351 						0*USART_CR2_ILIEN   +//IDLE Line Interrupt Enable mask
//  352 						1*USART_CR2_TEN     +//Transmitter Enable mask
//  353 						1*USART_CR2_REN     +//Receiver Enable mask
//  354 						0*USART_CR2_RWU     +//Receiver Wake-Up mask
//  355 						0*USART_CR2_SBK     ;//Send Break mask
        MOV       L:0x5245, #0xc
//  356 	//16MHz/1Mbaudios=16=0x0010		0xABCD-->BRR2=0xAD	BRR1=0xBC
//  357 //	USART_LOADER->BRR2 = 0x00;//ESCRIBIR ANTES QUE BRR1
//  358 //	USART_LOADER->BRR1 = 0x01;
//  359 
//  360 	//16MHz/500000baudios=32=0x0020		0xABCD-->BRR2=0xAD	BRR1=0xBC
//  361 	USART_LOADER->BRR2 = 0x00;//ESCRIBIR ANTES QUE BRR1
        CLR       L:0x5243
//  362 	USART_LOADER->BRR1 = 0x02;
        MOV       L:0x5242, #0x2
//  363 
//  364 	//16MHz/115200baudios=138,8=0x008B		0xABCD-->BRR2=0xAD	BRR1=0xBC
//  365 //	USART_LOADER->BRR2 = 0x0B;//ESCRIBIR ANTES QUE BRR1
//  366 //	USART_LOADER->BRR1 = 0x08;
//  367 	
//  368 	//Habilitar escritura en flash de programa
//  369 	FLASH->PUKR = 0x56;
        MOV       L:0x5062, #0x56
//  370 	FLASH->PUKR = 0xAE;
        MOV       L:0x5062, #0xae
//  371 
//  372 	//Habilitar escritura en flash de datos
//  373 	FLASH->DUKR = 0xAE; /* Warning: keys are reversed on data memory !!! */
        MOV       L:0x5064, #0xae
//  374 	FLASH->DUKR = 0x56;
        MOV       L:0x5064, #0x56
//  375 
//  376 	//Loader
//  377 #if KEY_COUNT > 0
//  378 	CopyBytes(chainCipherBlock,(uint8 *)initialVector,sizeof(initialVector));//Copiar initialVector de flash a RAM
        LDW       X, #0x10
        LDW       S:?w0, X
        LDW       Y, #initialVector
        LDW       X, #chainCipherBlock
        CALLF     CopyBytes
//  379 	aesInit(tempbuf);//Inicializar algoritmo AES
        LDW       X, #tempbuf
        CALLF     aesInit
//  380 	//ESTO CUESTA 34ms en un STM8L151C8 @16MHz
//  381 #endif
//  382 	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
        CLRW      X
        LDW       L:n, X
??main_0:
        CALLF     ?Subroutine0
??CrossCallReturnLabel_0:
        JRNE      ??main_0
//  383 	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
        CLRW      X
        LDW       L:n, X
??main_1:
        CALLF     ?Subroutine0
??CrossCallReturnLabel_1:
        JRNE      ??main_1
//  384 	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
        CLRW      X
        LDW       L:n, X
??main_2:
        CALLF     ?Subroutine0
??CrossCallReturnLabel_2:
        JRNE      ??main_2
//  385 	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
        CLRW      X
        LDW       L:n, X
??main_3:
        CALLF     ?Subroutine0
??CrossCallReturnLabel_3:
        JRNE      ??main_3
//  386 //	for(n=0;n<8;n++)
//  387 //	{//Enviar varios caracteres antes de start para medir el baudrate y dar tiempo a que suba la alimentación
//  388 //		EnviaByteSCI(0x55);//Avisar al ordenador que ya puede enviar el programa
//  389 //		EnviaByteSCI(0);
//  390 //		EnviaByteSCI(START);
//  391 //		WatchDog();
//  392 //	}
//  393 //	for(n=0;n<100;n++){WatchDog();}
//  394 
//  395 	EnviaByteSCI(START);//Avisar al ordenador que ya puede enviar el programa
        LD        A, #0xfc
        CALLF     EnviaByteSCI
        JRA       ??main_4
//  396 		
//  397 	for (;;)
//  398 	{
//  399 		//Recibir tamaño de frame (que incluye datos + crc)
//  400 //		n=frameSize=((frameindex_t)RecibeByteSCI()<<8)|RecibeByteSCI();
//  401 		if (RecibeByteSCI(&nBytes.UINT8.H)){EnviaByteErrorSCI(ERROR_FORMATO);continue;}
//  402 		if (RecibeByteSCI(&nBytes.UINT8.L)){EnviaByteErrorSCI(ERROR_FORMATO);continue;}
//  403 		n=frameSize=nBytes.UINT16;
//  404 		//Si el tamaño es 0 o mayor que el buffer, salir del bootloader porque puede ser una placa en lugar del ordenador
//  405 		if ((n>0)&&(n<=BUFFER_SIZE))
//  406 		{
//  407 			//Recibir frame en rxBuffer
//  408 			p=rxBuffer;
//  409 //			do{*p++=RecibeByteSCI(p);}while(--n);
//  410 			do{if (RecibeByteSCI(p++))break;}while(--n);
//  411 			//calcular el CRC de rxBuffer
//  412 			if (n)crc=0xEEEE;else CalculaCRC(rxBuffer,frameSize);
//  413 			if (crc==0x0000)
//  414 			{//Si el CRC del frame es correcto, analiza su contenido
//  415 				#if KEY_COUNT>0
//  416 				//Descifrar el frame recibido, de 16 en 16 bytes. Los frames SIEMPRE tienen tamaño múltiplo de 16 porque se añade basura para rellenar
//  417 				p=rxBuffer;			
//  418 				frameSize-=CRC_SIZE;//el CRC se ignora
//  419 				do
//  420 				{
//  421 					aesDecrypt(p,chainCipherBlock);
//  422 					p+=16;
//  423 				}while(frameSize-=16);
//  424 				#endif //KEY_COUNT>0
//  425 
//  426 				p=rxBuffer;
//  427 				if ((*p++==(unsigned char)((SIGNATURE & 0xFF000000)>>24))&&
//  428 					(*p++==(unsigned char)((SIGNATURE & 0x00FF0000)>>16))&&
//  429 					(*p++==(unsigned char)((SIGNATURE & 0x0000FF00)>> 8))&&
//  430 					(*p++==(unsigned char)((SIGNATURE & 0x000000FF)>> 0)))
//  431 				{//Si la firma es correcta se ejecutan los comandos que hay a continuación
//  432 					//Decodificar comandos hasta encontrar EOF
//  433 					while (COMANDO_EOF!=(comando=*p++))//Ignorar Waning del compilador (Assignment in condition)
//  434 					{
//  435 						//Dirección de memoria (4 bytes)
//  436 						address.UINT16.H.UINT8.H=*p++;
//  437 						address.UINT16.H.UINT8.L=*p++;
//  438 						address.UINT16.L.UINT8.H=*p++;
//  439 						address.UINT16.L.UINT8.L=*p++;
//  440 						//Número de bytes
//  441 						nBytes.UINT8.H=*p++;
//  442 						nBytes.UINT8.L=*p++;
//  443 						WatchDog();
//  444 						switch (comando)
//  445 						{
//  446 							case COMANDO_BORRAR_FLASH_INTERNA://Borrar página de flash
//  447 								BorraPaginaFlash(address);
//  448 								if (VerificaPaginaBorrada(address))				EnviaByteErrorSCI(ERROR_MEMORIA);//verificar desde la dirección inicial hasta el final de la página
//  449 								else											EnviaByteSCI(ACK);
//  450 								break;
//  451 							case COMANDO_ESCRIBIR_FLASH_INTERNA:
//  452 								CopiaRAMaFlash(   address,p,nBytes.UINT16);
//  453 								if (VerificaFlash(address,p,nBytes.UINT16))		EnviaByteErrorSCI(ERROR_MEMORIA);
//  454 								else											EnviaByteSCI(ACK);
//  455 								p+=nBytes.UINT16;
//  456 								break;
//  457 #ifdef COMPILAR_MEMORIA_EXTERNA
//  458 							case COMANDO_BORRAR_FLASH_EXTERNA:
//  459 //										if (M25P10_VerifyFF(address.UINT32,M25P10_SIZE_SECTOR))	//Si no está borrado el sector
//  460 									M25P10_SectorErase(address.UINT32);					//borrarlo. Si está borrado no se borra por velocidad.
//  461 								WatchDog();
//  462 								if (M25P10_VerifyFF(address.UINT32,M25P10_SIZE_SECTOR))			EnviaByteErrorSCI(ERROR_MEMORIA);
//  463 								else															EnviaByteSCI(ACK);
//  464 								break;
//  465 							case COMANDO_ESCRIBIR_FLASH_EXTERNA:
//  466 								M25P10_PageProgram(p,address.UINT32,nBytes.UINT8.L);				
//  467 								if (M25P10_Verify(p,address.UINT32,nBytes.UINT8.L))				EnviaByteErrorSCI(ERROR_MEMORIA); 
//  468 								else 															EnviaByteSCI(ACK);
//  469 								p+=nBytes.UINT16;
//  470 								break;
//  471 #endif
//  472 							case COMANDO_RESET:													EnviaByteSCI(ACK);
//  473 								WaitTxSCI();
//  474 								GoToApp();
//  475 							default://Basura de 1 byte, no se responde nada porque este comando solo puede ir delante de un comando, nunca detrás.
//  476 								p-=6;//quitar dirección y tamaño porque este comando no los tiene
//  477 								break;
//  478 						}
//  479 						WatchDog();
//  480 					}
//  481 				}
//  482 				else
//  483 	    			{EnviaByteErrorSCI(ERROR_FIRMA);}
//  484 					
//  485 			}
//  486 	    	else
//  487 	    		{EnviaByteErrorSCI(ERROR_CRC);}
//  488 		}
//  489 		else
//  490     		{EnviaByteErrorSCI(ERROR_FORMATO);}
??main_5:
        LD        A, #0x43
??main_6:
        CALLF     EnviaByteErrorSCI
??main_4:
        LDW       X, #nBytes
        CALLF     RecibeByteSCI
        CP        A, #0x0
        JRNE      ??main_5
        LDW       X, #nBytes + 1
        CALLF     RecibeByteSCI
        CP        A, #0x0
        JRNE      ??main_5
        LDW       X, L:nBytes
        LDW       L:frameSize, X
        LDW       L:n, X
        JREQ      ??main_5
        CPW       X, #0x115
        JRNC      ??main_5
        LDW       X, #rxBuffer
        LDW       L:p, X
??main_7:
        LDW       Y, L:p
        LDW       X, Y
        INCW      X
        LDW       L:p, X
        LDW       X, Y
        CALLF     RecibeByteSCI
        CP        A, #0x0
        JREQ      ??lb_0
        JPF       ??main_8
??lb_0:
        LDW       X, L:n
        DECW      X
        LDW       L:n, X
        JRNE      ??main_7
??main_9:
        LDW       Y, L:frameSize
        LDW       X, #rxBuffer
        CALLF     CalculaCRC
        LDW       X, L:crc
        JRNE      ??main_10
        LDW       X, #rxBuffer
        LDW       L:p, X
        LDW       X, L:frameSize
        DECW      X
        DECW      X
        LDW       L:frameSize, X
??main_11:
        LDW       Y, #chainCipherBlock
        LDW       X, L:p
        CALLF     aesDecrypt
        LDW       X, L:p
        ADDW      X, #0x10
        LDW       L:p, X
        LDW       X, L:frameSize
        ADDW      X, #0xfff0
        LDW       L:frameSize, X
        JRNE      ??main_11
        LDW       X, #rxBuffer + 1
        LDW       L:p, X
        LD        A, L:rxBuffer
        CP        A, #0x16
        JRNE      ??main_12
        LDW       X, #rxBuffer + 2
        LDW       L:p, X
        LD        A, L:rxBuffer + 1
        CP        A, #0xad
        JRNE      ??main_12
        LDW       X, #rxBuffer + 3
        LDW       L:p, X
        LD        A, L:rxBuffer + 2
        CP        A, #0xa8
        JRNE      ??main_12
        LDW       X, #rxBuffer + 4
        LDW       L:p, X
        LD        A, L:rxBuffer + 3
        CP        A, #0xe9
        JREQ      ??main_13
??main_12:
        LD        A, #0x23
        JPF       ??main_6
??main_8:
        LDW       X, L:n
        JREQ      ??main_9
        LDW       X, #0xeeee
        LDW       L:crc, X
??main_10:
        LD        A, #0x33
        JPF       ??main_6
??main_14:
        LD        A, #0x3
        CALLF     EnviaByteSCI
??main_15:
        BTJF      L:0x5240, #0x6, ??main_15
        CALLF     GoToApp
??main_16:
        LDW       X, L:p
        ADDW      X, #0xfffffffffffffffa
??main_17:
        LDW       L:p, X
??main_18:
        MOV       L:0x50e0, #0xaa
??main_13:
        LD        A, [L:p.w]
        LDW       X, L:p
        INCW      X
        LDW       L:p, X
        LD        L:comando, A
        JRNE      ??lb_1
        JPF       ??main_4
??lb_1:
        LD        A, [L:p.w]
        LD        L:address, A
        CALLF     ?Subroutine1
??CrossCallReturnLabel_4:
        LD        L:address + 1, A
        CALLF     ?Subroutine1
??CrossCallReturnLabel_5:
        LD        L:address + 2, A
        CALLF     ?Subroutine1
??CrossCallReturnLabel_6:
        LD        L:address + 3, A
        CALLF     ?Subroutine1
??CrossCallReturnLabel_7:
        LD        L:nBytes, A
        CALLF     ?Subroutine1
??CrossCallReturnLabel_8:
        LD        L:nBytes + 1, A
        INCW      X
        LDW       L:p, X
        MOV       L:0x50e0, #0xaa
        LD        A, L:comando
        DEC       A
        JREQ      ??main_19
        DEC       A
        JREQ      ??main_20
        SUB       A, #0x5
        JREQ      ??main_14
        JRA       ??main_16
??main_19:
        CALLF     ?Subroutine2
??CrossCallReturnLabel_9:
        CALLF     RAM_BorraPaginaFlash
        CALLF     ?Subroutine2
??CrossCallReturnLabel_10:
        CALLF     ROM_VerificaPaginaBorrada
        CP        A, #0x0
        JREQ      ??main_21
        LD        A, #0x13
        CALLF     EnviaByteErrorSCI
        JRA       ??main_18
??main_21:
        LD        A, #0x3
        CALLF     EnviaByteSCI
        JRA       ??main_18
??main_20:
        LDW       X, L:nBytes
        LD        A, XL
        LDW       Y, L:p
        CALLF     ?Subroutine2
??CrossCallReturnLabel_11:
        CALLF     RAM_CopiaRAMaFlash
        LDW       X, #address
        LDW       S:?w0, X
        LD        A, #0x4
        CALLF     L:?longfarg16_v_w0_a
          CFI CFA SP+7
        LDW       X, L:nBytes
        LD        A, XL
        LDW       X, L:p
        CALLF     VerificaFlash
        ADD       SP, #0x4
          CFI CFA SP+3
        CP        A, #0x0
        JREQ      ??main_22
        LD        A, #0x13
        CALLF     EnviaByteErrorSCI
        JRA       ??main_23
??main_22:
        LD        A, #0x3
        CALLF     EnviaByteSCI
??main_23:
        LDW       X, L:nBytes
        ADDW      X, L:p
        JPF       ??main_17
          CFI EndBlock cfiBlock6
//  491   	}
//  492 }

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine2:
          CFI Block cfiCond7 Using cfiCommon0
          CFI Function main
          CFI Conditional ??CrossCallReturnLabel_9
          CFI CFA SP+6
          CFI Block cfiCond8 Using cfiCommon0
          CFI (cfiCond8) Function main
          CFI (cfiCond8) Conditional ??CrossCallReturnLabel_10
          CFI (cfiCond8) CFA SP+6
          CFI Block cfiCond9 Using cfiCommon0
          CFI (cfiCond9) Function main
          CFI (cfiCond9) Conditional ??CrossCallReturnLabel_11
          CFI (cfiCond9) CFA SP+6
          CFI Block cfiPicker10 Using cfiCommon1
          CFI (cfiPicker10) NoFunction
          CFI (cfiPicker10) Picker
        LDW       X, #address
        CALLF     L:?load32_l0_0x
        LDW       X, S:?w1
        RETF
          CFI EndBlock cfiCond7
          CFI EndBlock cfiCond8
          CFI EndBlock cfiCond9
          CFI EndBlock cfiPicker10

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine1:
          CFI Block cfiCond11 Using cfiCommon0
          CFI Function main
          CFI Conditional ??CrossCallReturnLabel_4
          CFI CFA SP+6
          CFI Block cfiCond12 Using cfiCommon0
          CFI (cfiCond12) Function main
          CFI (cfiCond12) Conditional ??CrossCallReturnLabel_5
          CFI (cfiCond12) CFA SP+6
          CFI Block cfiCond13 Using cfiCommon0
          CFI (cfiCond13) Function main
          CFI (cfiCond13) Conditional ??CrossCallReturnLabel_6
          CFI (cfiCond13) CFA SP+6
          CFI Block cfiCond14 Using cfiCommon0
          CFI (cfiCond14) Function main
          CFI (cfiCond14) Conditional ??CrossCallReturnLabel_7
          CFI (cfiCond14) CFA SP+6
          CFI Block cfiCond15 Using cfiCommon0
          CFI (cfiCond15) Function main
          CFI (cfiCond15) Conditional ??CrossCallReturnLabel_8
          CFI (cfiCond15) CFA SP+6
          CFI Block cfiPicker16 Using cfiCommon1
          CFI (cfiPicker16) NoFunction
          CFI (cfiPicker16) Picker
        INCW      X
        LDW       L:p, X
        LD        A, [L:p.w]
        RETF
          CFI EndBlock cfiCond11
          CFI EndBlock cfiCond12
          CFI EndBlock cfiCond13
          CFI EndBlock cfiCond14
          CFI EndBlock cfiCond15
          CFI EndBlock cfiPicker16

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine0:
          CFI Block cfiCond17 Using cfiCommon0
          CFI Function main
          CFI Conditional ??CrossCallReturnLabel_0
          CFI CFA SP+6
          CFI Block cfiCond18 Using cfiCommon0
          CFI (cfiCond18) Function main
          CFI (cfiCond18) Conditional ??CrossCallReturnLabel_1
          CFI (cfiCond18) CFA SP+6
          CFI Block cfiCond19 Using cfiCommon0
          CFI (cfiCond19) Function main
          CFI (cfiCond19) Conditional ??CrossCallReturnLabel_2
          CFI (cfiCond19) CFA SP+6
          CFI Block cfiCond20 Using cfiCommon0
          CFI (cfiCond20) Function main
          CFI (cfiCond20) Conditional ??CrossCallReturnLabel_3
          CFI (cfiCond20) CFA SP+6
          CFI Block cfiPicker21 Using cfiCommon1
          CFI (cfiPicker21) NoFunction
          CFI (cfiPicker21) Picker
        MOV       L:0x50e0, #0xaa
        MOV       L:0x50e0, #0xaa
        MOV       L:0x50e0, #0xaa
        MOV       L:0x50e0, #0xaa
        MOV       L:0x50e0, #0xaa
        LDW       X, L:n
        INCW      X
        LDW       L:n, X
        CPW       X, #0xffff
        RETF
          CFI EndBlock cfiCond17
          CFI EndBlock cfiCond18
          CFI EndBlock cfiCond19
          CFI EndBlock cfiCond20
          CFI EndBlock cfiPicker21

        SECTION VREGS:DATA:REORDER:NOROOT(0)

        END
//  493 
// 
// 929 bytes in section .huge_func.text
// 573 bytes in section .near.bss
//  19 bytes in section .near.rodata
// 
// 929 bytes of CODE  memory
//  19 bytes of CONST memory
// 573 bytes of DATA  memory
//
//Errors: none
//Warnings: none
