///////////////////////////////////////////////////////////////////////////////
//                                                                            /
// IAR C/C++ Compiler V1.40.1.50106 for STM8            03/Apr/2014  10:57:24 /
// Copyright 2010-2013 IAR Systems AB.                                        /
//                                                                            /
//    Source file  =  d:\Proyecto\Teka\GamaHS\software\bootloader\aes.c       /
//    Command line =  d:\Proyecto\Teka\GamaHS\software\bootloader\aes.c -e    /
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
//                    ist\aes.s                                               /
//                                                                            /
//                                                                            /
///////////////////////////////////////////////////////////////////////////////

        NAME aes

        RTMODEL "__SystemLibrary", "DLib"
        RTMODEL "__code_model", "medium_or_large"
        RTMODEL "__core", "stm8"
        RTMODEL "__data_model", "medium"
        RTMODEL "__rt_version", "4"

        EXTERN ?b0
        EXTERN ?b1
        EXTERN ?b10
        EXTERN ?b11
        EXTERN ?b12
        EXTERN ?b13
        EXTERN ?b2
        EXTERN ?b4
        EXTERN ?b6
        EXTERN ?b7
        EXTERN ?b8
        EXTERN ?b9
        EXTERN ?epilogue_l2
        EXTERN ?epilogue_l2_w6
        EXTERN ?epilogue_w4
        EXTERN ?push_l2
        EXTERN ?push_w4
        EXTERN ?push_w6
        EXTERN ?w0
        EXTERN ?w1
        EXTERN ?w2
        EXTERN ?w3
        EXTERN ?w4
        EXTERN ?w5
        EXTERN CopyBytes

        PUBLIC CalcPowLog
        PUBLIC CalcSBox
        PUBLIC CalcSBoxInv
        PUBLIC CycleLeft
        PUBLIC InvCipher
        PUBLIC InvMixColumn
        PUBLIC InvMixColumns
        PUBLIC InvShiftRows
        PUBLIC InvSubBytesAndXOR
        PUBLIC KeyExpansion
        PUBLIC SubBytes
        PUBLIC XORBytes
        PUBLIC aesDecrypt
        PUBLIC aesInit
        PUBLIC block1
        PUBLIC block2
        PUBLIC expandedKey
        PUBLIC kTable
        PUBLIC logTbl
        PUBLIC powTbl
        PUBLIC sBox
        PUBLIC sBoxInv
        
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
        
// d:\Proyecto\Teka\GamaHS\software\bootloader\aes.c
//    1 #include "compiler.h"
//    2 #include "micro.h"
//    3 #include "aes.h"
//    4 #include "loader.h"
//    5 
//    6 #if KEY_COUNT > 0
//    7 
//    8 #include "AESkeys.c"

        SECTION `.near.rodata`:CONST:REORDER:NOROOT(0)
// unsigned char const kTable[32]
kTable:
        DC8 27, 1, 62, 46, 24, 26, 3, 237, 240, 148, 211, 4, 85, 166, 21, 13
        DC8 177, 34, 76, 70, 35, 160, 156, 62, 43, 153, 172, 146, 243, 70, 219
        DC8 160
//    9 
//   10 #define BPOLY 0x1b //!< Lower 8 bits of (x^8+x^4+x^3+x+1), ie. (x^4+x^3+x+1).
//   11 #define BLOCKSIZE 16 //!< Block size in number of bytes.
//   12 
//   13 #if KEY_COUNT ==1
//   14 	#define KEYBITS 128 //!< Use AES128.
//   15 #elif KEY_COUNT ==2
//   16 	#define KEYBITS 192 //!< Use AES196.
//   17 #elif KEY_COUNT ==3
//   18 	#define KEYBITS 256 //!< Use AES256.
//   19 #else
//   20 	#error Use 1, 2 or 3 keys!
//   21 #endif
//   22 
//   23 #if KEYBITS ==128
//   24 	#define ROUNDS 10 //!< Number of rounds.
//   25 	#define KEYLENGTH 16 //!< Key length in number of bytes.
//   26 #elif KEYBITS ==192
//   27 	#define ROUNDS 12 //!< Number of rounds.
//   28 	#define KEYLENGTH 24 //!< // Key length in number of bytes.
//   29 #elif KEYBITS ==256
//   30 	#define ROUNDS 14 //!< Number of rounds.
//   31 	#define KEYLENGTH 32 //!< Key length in number of bytes.
//   32 #else
//   33 	#error Key must be 128, 192 or 256 bits!
//   34 #endif
//   35 
//   36 #define EXPANDED_KEY_SIZE (BLOCKSIZE * (ROUNDS+1)) //!< 176, 208 or 240 bytes.
//   37 
//   38 
//   39 

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//   40 uint8 block1[ 256 ]; //!< Workspace 1. Primero se usa para calcular powTbl, de él se calcula sBox y por último almacena expandedKey que se usa para descifrar
block1:
        DS8 256

        SECTION `.near.bss`:DATA:REORDER:NOROOT(0)
//   41 uint8 block2[ 256 ]; //!< Workspace 2. Primero se usa para calcular logTbl, de él se calcula sBox y por último almacena sBoxInv	   que se usa para descifrar
block2:
        DS8 256
//   42 

        SECTION MY_ZEROPAGE:DATA:REORDER:NOROOT(0)
//   43 uint8 * powTbl		@"MY_ZEROPAGE";//!< Final location of exponentiation lookup table.
powTbl:
        DS8 2

        SECTION MY_ZEROPAGE:DATA:REORDER:NOROOT(0)
//   44 uint8 * logTbl	 	@"MY_ZEROPAGE";//!< Final location of logarithm lookup table.
logTbl:
        DS8 2

        SECTION MY_ZEROPAGE:DATA:REORDER:NOROOT(0)
//   45 uint8 * sBox 		@"MY_ZEROPAGE";//!< Final location of s-box.
sBox:
        DS8 2

        SECTION MY_ZEROPAGE:DATA:REORDER:NOROOT(0)
//   46 uint8 * sBoxInv 	@"MY_ZEROPAGE";//!< Final location of inverse s-box.
sBoxInv:
        DS8 2

        SECTION MY_ZEROPAGE:DATA:REORDER:NOROOT(0)
//   47 uint8 * expandedKey	@"MY_ZEROPAGE";//!< Final location of expanded key.
expandedKey:
        DS8 2
//   48 
//   49 
//   50 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock0 Using cfiCommon0
          CFI Function CalcPowLog
        CODE
//   51 void CalcPowLog(uint8 *powTbl,uint8 *logTbl)
//   52 {
CalcPowLog:
        LDW       S:?w1, X
        LDW       S:?w2, Y
//   53 	uint8 i=0;
        CLR       S:?b0
//   54 	uint8 t=1;
        MOV       S:?b6, #0x1
//   55 	//perro=11;
//   56 	do
//   57 	{// Use 0x03 as root for exponentiation and logarithms.
//   58 		powTbl[i]=t;
??CalcPowLog_0:
        CLRW      X
        EXG       A, XL
        LD        A, S:?b0
        EXG       A, XL
        ADDW      X, S:?w1
        LD        A, S:?b6
        LD        (X), A
//   59 		logTbl[t]=i;
        CLRW      X
        EXG       A, XL
        ADDW      X, S:?w2
        LD        A, S:?b0
        LD        (X), A
//   60 		i++;
        INC       A
        LD        S:?b0, A
//   61 		// Muliply t by 3 in GF(2^8).
//   62 		t^=(t<<1)^(t & 0x80?BPOLY:0);
        LD        A, S:?b6
        BCP       A, #0x80
        JREQ      ??CalcPowLog_1
        LDW       X, #0x1b
        JRA       ??CalcPowLog_2
??CalcPowLog_1:
        CLRW      X
??CalcPowLog_2:
        LD        A, S:?b6
        SLL       A
        EXG       A, XL
        LD        S:?b1, A
        EXG       A, XL
        XOR       A, S:?b1
        XOR       A, S:?b6
        LD        S:?b6, A
//   63 	}while(t!=1); // Cyclic properties ensure that i < 255.
        CP        A, #0x1
        JRNE      ??CalcPowLog_0
//   64 	powTbl[255]=powTbl[0]; // 255='-0', 254=-1, etc.
        LDW       X, S:?w1
        ADDW      X, #0xff
        LD        A, [S:?w1.w]
        LD        (X), A
//   65 }
        RETF
          CFI EndBlock cfiBlock0
//   66 
//   67 
//   68 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock1 Using cfiCommon0
          CFI Function CalcSBox
        CODE
//   69 void CalcSBox(uint8 * sBox)
//   70 {
CalcSBox:
        LDW       S:?w3, X
//   71 	uint8 i,rot;
//   72 	uint8 temp;
//   73 	uint8 result;
//   74 
//   75 	//perro=12;
//   76 	// Fill all entries of sBox[].
//   77 	i=0;
        CLR       S:?b0
//   78 	do 
//   79 	{
//   80 		// Inverse in GF(2^8).
//   81 		if(i > 0) 	temp=powTbl[255-logTbl[i]];
//   82 		else 		temp=0;
        CLR       S:?b2
        JRA       ??CalcSBox_0
??CalcSBox_1:
        CLRW      X
        EXG       A, XL
        ADDW      X, L:logTbl
        LD        A, (X)
        CLRW      X
        LD        XL, A
        NEGW      X
        ADDW      X, L:powTbl
        ADDW      X, #0xff
        LD        A, (X)
        LD        S:?b2, A
//   83 
//   84 		// Affine transformation in GF(2).
//   85 		result=temp^0x63; // Start with adding a vector in GF(2).
??CalcSBox_0:
        LD        A, S:?b2
        XOR       A, #0x63
        LD        S:?b4, A
//   86 		for(rot=0; rot < 4; rot++) 
        MOV       S:?b1, #0x4
//   87 		{// Rotate left.
//   88 			temp=(temp<<1) | (temp>>7);
??CalcSBox_2:
        LD        A, S:?b2
        SLL       A
        CLR       A
        RLC       A
        PUSH      A
          CFI CFA SP+4
        LD        A, S:?b2
        SLL       A
        LD        S:?b2, A
        POP       A
          CFI CFA SP+3
        OR        A, S:?b2
        LD        S:?b2, A
//   89 			// Add rotated uint8 in GF(2).
//   90 			result^=temp;
        XOR       A, S:?b4
        LD        S:?b4, A
//   91 		}
        LD        A, S:?b1
        DEC       A
        LD        S:?b1, A
        JRNE      ??CalcSBox_2
//   92 		// Put result in table.
//   93         sBox[i]=result;
        CLRW      X
        EXG       A, XL
        LD        A, S:?b0
        EXG       A, XL
        ADDW      X, S:?w3
        LD        A, S:?b4
        LD        (X), A
//   94 	}while(++i!=0);
        LD        A, S:?b0
        INC       A
        LD        S:?b0, A
        JRNE      ??CalcSBox_1
//   95 }	
        RETF
          CFI EndBlock cfiBlock1
//   96 
//   97 
//   98 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock2 Using cfiCommon0
          CFI Function CalcSBoxInv
        CODE
//   99 void CalcSBoxInv(uint8 * sBox, uint8 * sBoxInv)
//  100 {
CalcSBoxInv:
        LDW       S:?w1, X
        LDW       S:?w2, Y
//  101 	uint8 i;
//  102 	uint8 j;
//  103 	i=j=0;
        CLR       S:?b0
        CLR       S:?b1
//  104 	//perro=13;
//  105 	// Iterate through all elements in sBoxInv using  i.
//  106 	do {
//  107 		WatchDog();
??CalcSBoxInv_0:
        MOV       L:0x50e0, #0xaa
//  108 		// Search through sBox using j.
//  109 		do {
//  110 			// Check if current j is the inverse of current i.
//  111 			if(sBox[j] ==i) {
??CalcSBoxInv_1:
        CLRW      X
        EXG       A, XL
        LD        A, S:?b0
        EXG       A, XL
        ADDW      X, S:?w1
        LD        A, S:?b1
        CP        A, (X)
        JRNE      ??CalcSBoxInv_2
//  112 				// If so, set sBoxInc and indicate search finished.
//  113 				sBoxInv[i]=j;
        CLRW      X
        EXG       A, XL
        ADDW      X, S:?w2
        LD        A, S:?b0
        LD        (X), A
//  114 				j=255;
        MOV       S:?b0, #0xff
//  115 			}
//  116 		}while(++j!=0);
??CalcSBoxInv_2:
        LD        A, S:?b0
        INC       A
        LD        S:?b0, A
        JRNE      ??CalcSBoxInv_1
//  117 	}while(++i!=0);
        LD        A, S:?b1
        INC       A
        LD        S:?b1, A
        JRNE      ??CalcSBoxInv_0
//  118 }
        RETF
          CFI EndBlock cfiBlock2
//  119 
//  120 
//  121 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock3 Using cfiCommon0
          CFI Function CycleLeft
        CODE
//  122 void CycleLeft(uint8 * row)
//  123 {	// Cycle 4 bytes in an array left once.
CycleLeft:
        LDW       S:?w0, X
//  124 	uint8 temp;
//  125 	//perro=14;
//  126 	temp=row[0];
        LD        A, [S:?w0.w]
        LD        S:?b2, A
//  127 	row[0]=row[1];
        LDW       Y, S:?w0
        INCW      Y
        LD        A, (Y)
        LD        [S:?w0.w], A
//  128 	row[1]=row[2];
        ADDW      X, #0x2
        LD        A, (X)
        LD        (Y), A
//  129 	row[2]=row[3];
        LDW       Y, S:?w0
        ADDW      Y, #0x3
        LD        A, (Y)
        LD        (X), A
//  130 	row[3]=temp;
        LD        A, S:?b2
        LD        (Y), A
//  131 }
        RETF
          CFI EndBlock cfiBlock3
//  132 
//  133 
//  134 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock4 Using cfiCommon0
          CFI Function InvMixColumn
        CODE
//  135 void InvMixColumn(uint8 * column)
//  136 {
InvMixColumn:
        CALLF     L:?push_l2
          CFI ?b11 Frame(CFA, -3)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b8 Frame(CFA, -6)
          CFI CFA SP+7
        CALLF     L:?push_w6
          CFI ?b13 Frame(CFA, -7)
          CFI ?b12 Frame(CFA, -8)
          CFI CFA SP+9
        LDW       Y, X
//  137 	uint8 r0, r1, r2, r3;
//  138 
//  139 	//perro=15;
//  140 	r0=column[1]^column[2]^column[3];
        ADDW      X, #0x3
        LDW       S:?w2, X
        LD        A, [S:?w2.w]
        LD        S:?b13, A
        LDW       X, Y
        ADDW      X, #0x2
        LDW       S:?w1, X
        LD        A, [S:?w1.w]
        LD        S:?b12, A
        LDW       X, Y
        INCW      X
        LDW       S:?w0, X
        LD        A, [S:?w0.w]
        LD        S:?b11, A
        LD        A, S:?b12
        XOR       A, S:?b11
        XOR       A, S:?b13
        LD        S:?b6, A
//  141 	r1=column[0]^column[2]^column[3];
        LD        A, (Y)
        LD        S:?b10, A
        LD        A, S:?b12
        XOR       A, S:?b10
        XOR       A, S:?b13
        LD        S:?b7, A
//  142 	r2=column[0]^column[1]^column[3];
        LD        A, S:?b11
        XOR       A, S:?b10
        LD        S:?b9, A
        LD        A, S:?b13
        XOR       A, S:?b9
        LD        S:?b8, A
//  143 	r3=column[0]^column[1]^column[2];
        LD        A, S:?b12
        CALLF     ?Subroutine5
//  144 
//  145  	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
??CrossCallReturnLabel_13:
        JREQ      ??InvMixColumn_0
        LDW       X, #0x1b
        JRA       ??InvMixColumn_1
??InvMixColumn_0:
        CLRW      X
??InvMixColumn_1:
        CALLF     ?Subroutine2
//  146  	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
??CrossCallReturnLabel_5:
        JREQ      ??InvMixColumn_2
        LDW       X, #0x1b
        JRA       ??InvMixColumn_3
??InvMixColumn_2:
        CLRW      X
??InvMixColumn_3:
        CALLF     ?Subroutine3
//  147    	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
??CrossCallReturnLabel_8:
        JREQ      ??InvMixColumn_4
        LDW       X, #0x1b
        JRA       ??InvMixColumn_5
??InvMixColumn_4:
        CLRW      X
??InvMixColumn_5:
        CALLF     ?Subroutine1
//  148    	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);
??CrossCallReturnLabel_2:
        JREQ      ??InvMixColumn_6
        LDW       X, #0x1b
        JRA       ??InvMixColumn_7
??InvMixColumn_6:
        CLRW      X
??InvMixColumn_7:
        CALLF     ?Subroutine6
//  149 
//  150 	r0^=column[0]^column[1];
??CrossCallReturnLabel_16:
        LD        A, S:?b11
        XOR       A, S:?b10
        XOR       A, S:?b6
        LD        S:?b6, A
//  151 	r1^=column[1]^column[2];
        LD        A, S:?b12
        XOR       A, S:?b11
        XOR       A, S:?b7
        LD        S:?b7, A
//  152 	r2^=column[2]^column[3];
        LD        A, S:?b13
        XOR       A, S:?b12
        XOR       A, S:?b8
        LD        S:?b8, A
//  153 	r3^=column[0]^column[3];
        LD        A, S:?b13
        XOR       A, S:?b10
        CALLF     ?Subroutine5
//  154 
//  155    	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
??CrossCallReturnLabel_14:
        JREQ      ??InvMixColumn_8
        LDW       X, #0x1b
        JRA       ??InvMixColumn_9
??InvMixColumn_8:
        CLRW      X
??InvMixColumn_9:
        CALLF     ?Subroutine2
//  156    	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
??CrossCallReturnLabel_6:
        JREQ      ??InvMixColumn_10
        LDW       X, #0x1b
        JRA       ??InvMixColumn_11
??InvMixColumn_10:
        CLRW      X
??InvMixColumn_11:
        CALLF     ?Subroutine3
//  157    	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
??CrossCallReturnLabel_9:
        JREQ      ??InvMixColumn_12
        LDW       X, #0x1b
        JRA       ??InvMixColumn_13
??InvMixColumn_12:
        CLRW      X
??InvMixColumn_13:
        CALLF     ?Subroutine1
//  158    	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);
??CrossCallReturnLabel_3:
        JREQ      ??InvMixColumn_14
        LDW       X, #0x1b
        JRA       ??InvMixColumn_15
??InvMixColumn_14:
        CLRW      X
??InvMixColumn_15:
        CALLF     ?Subroutine4
//  159 
//  160 	r0^=column[0]^column[2];
??CrossCallReturnLabel_11:
        XOR       A, S:?b10
        XOR       A, S:?b6
        LD        S:?b6, A
//  161 	r1^=column[1]^column[3];
        LD        A, S:?b13
        XOR       A, S:?b11
        XOR       A, S:?b7
        LD        S:?b7, A
//  162 	r2^=column[0]^column[2];
        LD        A, S:?b12
        XOR       A, S:?b10
        XOR       A, S:?b8
        LD        S:?b8, A
//  163 	r3^=column[1]^column[3];
        LD        A, S:?b13
        XOR       A, S:?b11
        CALLF     ?Subroutine5
//  164 
//  165    	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
??CrossCallReturnLabel_15:
        JREQ      ??InvMixColumn_16
        LDW       X, #0x1b
        JRA       ??InvMixColumn_17
??InvMixColumn_16:
        CLRW      X
??InvMixColumn_17:
        CALLF     ?Subroutine2
//  166    	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
??CrossCallReturnLabel_7:
        JREQ      ??InvMixColumn_18
        LDW       X, #0x1b
        JRA       ??InvMixColumn_19
??InvMixColumn_18:
        CLRW      X
??InvMixColumn_19:
        CALLF     ?Subroutine3
//  167    	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
??CrossCallReturnLabel_10:
        JREQ      ??InvMixColumn_20
        LDW       X, #0x1b
        JRA       ??InvMixColumn_21
??InvMixColumn_20:
        CLRW      X
??InvMixColumn_21:
        CALLF     ?Subroutine1
//  168    	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);
??CrossCallReturnLabel_4:
        JREQ      ??InvMixColumn_22
        LDW       X, #0x1b
        JRA       ??InvMixColumn_23
??InvMixColumn_22:
        CLRW      X
??InvMixColumn_23:
        CALLF     ?Subroutine4
//  169 
//  170 	column[0]^=column[1]^column[2]^column[3];
??CrossCallReturnLabel_12:
        XOR       A, S:?b11
        XOR       A, S:?b13
        XOR       A, S:?b10
        LD        (Y), A
//  171 	r0^=column[0];
//  172 	r1^=column[0];
        LD        S:?b11, A
        XOR       A, S:?b7
        LD        S:?b7, A
//  173 	r2^=column[0];
        LD        A, S:?b11
        XOR       A, S:?b8
        LD        S:?b10, A
//  174 	r3^=column[0];
        LD        A, S:?b11
        XOR       A, S:?b9
        LD        S:?b8, A
//  175 
//  176 	column[0]=r0;
        LD        A, S:?b6
        XOR       A, S:?b11
        LD        (Y), A
//  177 	column[1]=r1;
        LD        A, S:?b7
        LD        [S:?w0.w], A
//  178 	column[2]=r2;
        LD        A, S:?b10
        LD        [S:?w1.w], A
//  179 	column[3]=r3;
        LD        A, S:?b8
        LD        [S:?w2.w], A
//  180 }
        JPF       L:?epilogue_l2_w6
          CFI EndBlock cfiBlock4

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine5:
          CFI Block cfiCond5 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_13
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond6 Using cfiCommon0
          CFI (cfiCond6) Function InvMixColumn
          CFI (cfiCond6) Conditional ??CrossCallReturnLabel_14
          CFI (cfiCond6) ?b12 Frame(CFA, -8)
          CFI (cfiCond6) ?b13 Frame(CFA, -7)
          CFI (cfiCond6) ?b8 Frame(CFA, -6)
          CFI (cfiCond6) ?b9 Frame(CFA, -5)
          CFI (cfiCond6) ?b10 Frame(CFA, -4)
          CFI (cfiCond6) ?b11 Frame(CFA, -3)
          CFI (cfiCond6) CFA SP+12
          CFI Block cfiCond7 Using cfiCommon0
          CFI (cfiCond7) Function InvMixColumn
          CFI (cfiCond7) Conditional ??CrossCallReturnLabel_15
          CFI (cfiCond7) ?b12 Frame(CFA, -8)
          CFI (cfiCond7) ?b13 Frame(CFA, -7)
          CFI (cfiCond7) ?b8 Frame(CFA, -6)
          CFI (cfiCond7) ?b9 Frame(CFA, -5)
          CFI (cfiCond7) ?b10 Frame(CFA, -4)
          CFI (cfiCond7) ?b11 Frame(CFA, -3)
          CFI (cfiCond7) CFA SP+12
          CFI Block cfiPicker8 Using cfiCommon1
          CFI (cfiPicker8) NoFunction
          CFI (cfiPicker8) Picker
        XOR       A, S:?b9
        LD        S:?b9, A
        LD        A, S:?b10
        BCP       A, #0x80
        RETF
          CFI EndBlock cfiCond5
          CFI EndBlock cfiCond6
          CFI EndBlock cfiCond7
          CFI EndBlock cfiPicker8

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine4:
          CFI Block cfiCond9 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_11
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond10 Using cfiCommon0
          CFI (cfiCond10) Function InvMixColumn
          CFI (cfiCond10) Conditional ??CrossCallReturnLabel_12
          CFI (cfiCond10) ?b12 Frame(CFA, -8)
          CFI (cfiCond10) ?b13 Frame(CFA, -7)
          CFI (cfiCond10) ?b8 Frame(CFA, -6)
          CFI (cfiCond10) ?b9 Frame(CFA, -5)
          CFI (cfiCond10) ?b10 Frame(CFA, -4)
          CFI (cfiCond10) ?b11 Frame(CFA, -3)
          CFI (cfiCond10) CFA SP+12
          CFI Block cfiPicker11 Using cfiCommon1
          CFI (cfiPicker11) NoFunction
          CFI (cfiPicker11) Picker
        CALLF     ?Subroutine6
??CrossCallReturnLabel_17:
        LD        A, S:?b12
        RETF
          CFI EndBlock cfiCond9
          CFI EndBlock cfiCond10
          CFI EndBlock cfiPicker11

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine6:
          CFI Block cfiCond12 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_16
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond13 Using cfiCommon0
          CFI (cfiCond13) Function InvMixColumn
          CFI (cfiCond13) Conditional ??CrossCallReturnLabel_17, ??CrossCallReturnLabel_11
          CFI (cfiCond13) ?b12 Frame(CFA, -8)
          CFI (cfiCond13) ?b13 Frame(CFA, -7)
          CFI (cfiCond13) ?b8 Frame(CFA, -6)
          CFI (cfiCond13) ?b9 Frame(CFA, -5)
          CFI (cfiCond13) ?b10 Frame(CFA, -4)
          CFI (cfiCond13) ?b11 Frame(CFA, -3)
          CFI (cfiCond13) CFA SP+15
          CFI Block cfiCond14 Using cfiCommon0
          CFI (cfiCond14) Function InvMixColumn
          CFI (cfiCond14) Conditional ??CrossCallReturnLabel_17, ??CrossCallReturnLabel_12
          CFI (cfiCond14) ?b12 Frame(CFA, -8)
          CFI (cfiCond14) ?b13 Frame(CFA, -7)
          CFI (cfiCond14) ?b8 Frame(CFA, -6)
          CFI (cfiCond14) ?b9 Frame(CFA, -5)
          CFI (cfiCond14) ?b10 Frame(CFA, -4)
          CFI (cfiCond14) ?b11 Frame(CFA, -3)
          CFI (cfiCond14) CFA SP+15
          CFI Block cfiPicker15 Using cfiCommon1
          CFI (cfiPicker15) NoFunction
          CFI (cfiPicker15) Picker
        LD        A, S:?b13
        SLL       A
        EXG       A, XL
        LD        S:?b13, A
        EXG       A, XL
        XOR       A, S:?b13
        LD        S:?b13, A
        LD        [S:?w2.w], A
        RETF
          CFI EndBlock cfiCond12
          CFI EndBlock cfiCond13
          CFI EndBlock cfiCond14
          CFI EndBlock cfiPicker15

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine3:
          CFI Block cfiCond16 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_8
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond17 Using cfiCommon0
          CFI (cfiCond17) Function InvMixColumn
          CFI (cfiCond17) Conditional ??CrossCallReturnLabel_9
          CFI (cfiCond17) ?b12 Frame(CFA, -8)
          CFI (cfiCond17) ?b13 Frame(CFA, -7)
          CFI (cfiCond17) ?b8 Frame(CFA, -6)
          CFI (cfiCond17) ?b9 Frame(CFA, -5)
          CFI (cfiCond17) ?b10 Frame(CFA, -4)
          CFI (cfiCond17) ?b11 Frame(CFA, -3)
          CFI (cfiCond17) CFA SP+12
          CFI Block cfiCond18 Using cfiCommon0
          CFI (cfiCond18) Function InvMixColumn
          CFI (cfiCond18) Conditional ??CrossCallReturnLabel_10
          CFI (cfiCond18) ?b12 Frame(CFA, -8)
          CFI (cfiCond18) ?b13 Frame(CFA, -7)
          CFI (cfiCond18) ?b8 Frame(CFA, -6)
          CFI (cfiCond18) ?b9 Frame(CFA, -5)
          CFI (cfiCond18) ?b10 Frame(CFA, -4)
          CFI (cfiCond18) ?b11 Frame(CFA, -3)
          CFI (cfiCond18) CFA SP+12
          CFI Block cfiPicker19 Using cfiCommon1
          CFI (cfiPicker19) NoFunction
          CFI (cfiPicker19) Picker
        LD        A, S:?b11
        SLL       A
        EXG       A, XL
        LD        S:?b11, A
        EXG       A, XL
        XOR       A, S:?b11
        LD        S:?b11, A
        LD        [S:?w0.w], A
        LD        A, S:?b12
        BCP       A, #0x80
        RETF
          CFI EndBlock cfiCond16
          CFI EndBlock cfiCond17
          CFI EndBlock cfiCond18
          CFI EndBlock cfiPicker19

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine2:
          CFI Block cfiCond20 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_5
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond21 Using cfiCommon0
          CFI (cfiCond21) Function InvMixColumn
          CFI (cfiCond21) Conditional ??CrossCallReturnLabel_6
          CFI (cfiCond21) ?b12 Frame(CFA, -8)
          CFI (cfiCond21) ?b13 Frame(CFA, -7)
          CFI (cfiCond21) ?b8 Frame(CFA, -6)
          CFI (cfiCond21) ?b9 Frame(CFA, -5)
          CFI (cfiCond21) ?b10 Frame(CFA, -4)
          CFI (cfiCond21) ?b11 Frame(CFA, -3)
          CFI (cfiCond21) CFA SP+12
          CFI Block cfiCond22 Using cfiCommon0
          CFI (cfiCond22) Function InvMixColumn
          CFI (cfiCond22) Conditional ??CrossCallReturnLabel_7
          CFI (cfiCond22) ?b12 Frame(CFA, -8)
          CFI (cfiCond22) ?b13 Frame(CFA, -7)
          CFI (cfiCond22) ?b8 Frame(CFA, -6)
          CFI (cfiCond22) ?b9 Frame(CFA, -5)
          CFI (cfiCond22) ?b10 Frame(CFA, -4)
          CFI (cfiCond22) ?b11 Frame(CFA, -3)
          CFI (cfiCond22) CFA SP+12
          CFI Block cfiPicker23 Using cfiCommon1
          CFI (cfiPicker23) NoFunction
          CFI (cfiPicker23) Picker
        LD        A, S:?b10
        SLL       A
        EXG       A, XL
        LD        S:?b10, A
        EXG       A, XL
        XOR       A, S:?b10
        LD        S:?b10, A
        LD        (Y), A
        LD        A, S:?b11
        BCP       A, #0x80
        RETF
          CFI EndBlock cfiCond20
          CFI EndBlock cfiCond21
          CFI EndBlock cfiCond22
          CFI EndBlock cfiPicker23

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
?Subroutine1:
          CFI Block cfiCond24 Using cfiCommon0
          CFI Function InvMixColumn
          CFI Conditional ??CrossCallReturnLabel_2
          CFI ?b12 Frame(CFA, -8)
          CFI ?b13 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+12
          CFI Block cfiCond25 Using cfiCommon0
          CFI (cfiCond25) Function InvMixColumn
          CFI (cfiCond25) Conditional ??CrossCallReturnLabel_3
          CFI (cfiCond25) ?b12 Frame(CFA, -8)
          CFI (cfiCond25) ?b13 Frame(CFA, -7)
          CFI (cfiCond25) ?b8 Frame(CFA, -6)
          CFI (cfiCond25) ?b9 Frame(CFA, -5)
          CFI (cfiCond25) ?b10 Frame(CFA, -4)
          CFI (cfiCond25) ?b11 Frame(CFA, -3)
          CFI (cfiCond25) CFA SP+12
          CFI Block cfiCond26 Using cfiCommon0
          CFI (cfiCond26) Function InvMixColumn
          CFI (cfiCond26) Conditional ??CrossCallReturnLabel_4
          CFI (cfiCond26) ?b12 Frame(CFA, -8)
          CFI (cfiCond26) ?b13 Frame(CFA, -7)
          CFI (cfiCond26) ?b8 Frame(CFA, -6)
          CFI (cfiCond26) ?b9 Frame(CFA, -5)
          CFI (cfiCond26) ?b10 Frame(CFA, -4)
          CFI (cfiCond26) ?b11 Frame(CFA, -3)
          CFI (cfiCond26) CFA SP+12
          CFI Block cfiPicker27 Using cfiCommon1
          CFI (cfiPicker27) NoFunction
          CFI (cfiPicker27) Picker
        LD        A, S:?b12
        SLL       A
        EXG       A, XL
        LD        S:?b12, A
        EXG       A, XL
        XOR       A, S:?b12
        LD        S:?b12, A
        LD        [S:?w1.w], A
        LD        A, S:?b13
        BCP       A, #0x80
        RETF
          CFI EndBlock cfiCond24
          CFI EndBlock cfiCond25
          CFI EndBlock cfiCond26
          CFI EndBlock cfiPicker27
//  181 
//  182 
//  183 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock28 Using cfiCommon0
          CFI Function SubBytes
        CODE
//  184 void SubBytes(uint8 * bytes, uint8 count)
//  185 {
SubBytes:
        LD        S:?b0, A
//  186 	//perro=16;
//  187 	do {
//  188 		*bytes=sBox[*bytes]; // Substitute every byte in state.
??SubBytes_0:
        LD        A, (X)
        CLRW      Y
        LD        YL, A
        ADDW      Y, L:sBox
        LD        A, (Y)
        LD        (X), A
//  189 		bytes++;
        INCW      X
//  190 	}while(--count);
        LD        A, S:?b0
        DEC       A
        LD        S:?b0, A
        JRNE      ??SubBytes_0
//  191 }
        RETF
          CFI EndBlock cfiBlock28

        SECTION `.huge_func.text`:CODE:NOROOT(0)
?Subroutine0:
          CFI Block cfiCond29 Using cfiCommon0
          CFI Function InvCipher
          CFI Conditional ??CrossCallReturnLabel_1
          CFI ?b12 Frame(CFA, -7)
          CFI ?b8 Frame(CFA, -6)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b11 Frame(CFA, -3)
          CFI CFA SP+11
          CFI Block cfiCond30 Using cfiCommon0
          CFI (cfiCond30) Function InvCipher
          CFI (cfiCond30) Conditional ??CrossCallReturnLabel_0
          CFI (cfiCond30) ?b12 Frame(CFA, -7)
          CFI (cfiCond30) ?b8 Frame(CFA, -6)
          CFI (cfiCond30) ?b9 Frame(CFA, -5)
          CFI (cfiCond30) ?b10 Frame(CFA, -4)
          CFI (cfiCond30) ?b11 Frame(CFA, -3)
          CFI (cfiCond30) CFA SP+11
          CFI Block cfiPicker31 Using cfiCommon1
          CFI (cfiPicker31) NoFunction
          CFI (cfiPicker31) Picker
        LDW       X, S:?w5
        CALLF     InvShiftRows
        LD        A, #0x10
        LDW       Y, S:?w4
        LDW       X, S:?w5
        JPF       InvSubBytesAndXOR
          CFI EndBlock cfiCond29
          CFI EndBlock cfiCond30
          CFI EndBlock cfiPicker31

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock32 Using cfiCommon0
          CFI Function KeyExpansion
        CODE
KeyExpansion:
        CALLF     L:?push_w4
          CFI ?b9 Frame(CFA, -3)
          CFI ?b8 Frame(CFA, -4)
          CFI CFA SP+5
        PUSH      S:?b10
          CFI ?b10 Frame(CFA, -5)
          CFI CFA SP+6
        SUB       SP, #0x8
          CFI CFA SP+14
        LD        A, #0x1
        LD        (0x5,SP), A
        CLR       A
        LD        (0x6,SP), A
        LD        (0x7,SP), A
        LD        (0x8,SP), A
        LDW       Y, #kTable
        MOV       S:?b0, #0x20
??KeyExpansion_0:
        LD        A, (Y)
        LD        (X), A
        INCW      X
        INCW      Y
        LD        A, S:?b0
        DEC       A
        LD        S:?b0, A
        JRNE      ??KeyExpansion_0
        ADDW      X, #0xfffffffffffffffc
        LD        A, (X)
        LD        (0x1,SP), A
        INCW      X
        LD        A, (X)
        LD        (0x2,SP), A
        INCW      X
        LD        A, (X)
        LD        (0x3,SP), A
        INCW      X
        LD        A, (X)
        LD        (0x4,SP), A
        INCW      X
        LDW       S:?w4, X
        MOV       S:?b10, #0x20
??KeyExpansion_1:
        LD        A, S:?b10
        AND       A, #0x1f
        JRNE      ??KeyExpansion_2
        LDW       X, SP
        INCW      X
        CALLF     CycleLeft
        LD        A, #0x4
        LDW       X, SP
        INCW      X
        CALLF     SubBytes
        LD        A, #0x4
        LDW       Y, SP
        ADDW      Y, #0x5
        LDW       X, SP
        INCW      X
        CALLF     XORBytes
        LD        A, (0x5,SP)
        BCP       A, #0x80
        JREQ      ??KeyExpansion_3
        LDW       X, #0x1b
        JRA       ??KeyExpansion_4
??KeyExpansion_3:
        CLRW      X
??KeyExpansion_4:
        LD        A, (0x5,SP)
        SLL       A
        EXG       A, XL
        LD        S:?b0, A
        EXG       A, XL
        XOR       A, S:?b0
        LD        (0x5,SP), A
        JRA       ??KeyExpansion_5
??KeyExpansion_2:
        CP        A, #0x10
        JRNE      ??KeyExpansion_5
        LD        A, #0x4
        LDW       X, SP
        INCW      X
        CALLF     SubBytes
??KeyExpansion_5:
        LD        A, #0x4
        LDW       Y, S:?w4
        ADDW      Y, #0xffffffffffffffe0
        LDW       X, SP
        INCW      X
        CALLF     XORBytes
        LD        A, (0x1,SP)
        LD        [S:?w4.w], A
        LDW       X, S:?w4
        INCW      X
        LD        A, (0x2,SP)
        LD        (X), A
        INCW      X
        LD        A, (0x3,SP)
        LD        (X), A
        INCW      X
        LD        A, (0x4,SP)
        LD        (X), A
        INCW      X
        LDW       S:?w4, X
        LD        A, S:?b10
        ADD       A, #0x4
        LD        S:?b10, A
        CP        A, #0xf0
        JRC       ??KeyExpansion_1
        ADD       SP, #0x8
          CFI CFA SP+6
        POP       S:?b10
          CFI ?b10 SameValue
          CFI CFA SP+5
        JPF       L:?epilogue_w4
          CFI EndBlock cfiBlock32

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock33 Using cfiCommon0
          CFI Function XORBytes
        CODE
XORBytes:
        LD        S:?b0, A
??XORBytes_0:
        LD        A, (Y)
        XOR       A, (X)
        LD        (X), A
        INCW      X
        INCW      Y
        LD        A, S:?b0
        DEC       A
        LD        S:?b0, A
        JRNE      ??XORBytes_0
        RETF
          CFI EndBlock cfiBlock33

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock34 Using cfiCommon0
          CFI Function InvMixColumns
        CODE
InvMixColumns:
        CALLF     L:?push_w4
          CFI ?b9 Frame(CFA, -3)
          CFI ?b8 Frame(CFA, -4)
          CFI CFA SP+5
        LDW       S:?w4, X
        CALLF     InvMixColumn
        LDW       X, S:?w4
        ADDW      X, #0x4
        CALLF     InvMixColumn
        LDW       X, S:?w4
        ADDW      X, #0x8
        CALLF     InvMixColumn
        LDW       X, S:?w4
        ADDW      X, #0xc
        CALLF     InvMixColumn
        JPF       L:?epilogue_w4
          CFI EndBlock cfiBlock34

        SECTION `.huge_func.text`:CODE:NOROOT(0)
          CFI Block cfiBlock35 Using cfiCommon0
          CFI Function InvShiftRows
        CODE
InvShiftRows:
        LDW       S:?w0, X
        ADDW      X, #0xd
        LDW       Y, X
        LD        A, (Y)
        LD        S:?b4, A
        LDW       X, S:?w0
        ADDW      X, #0x9
        LDW       S:?w1, X
        LD        A, [S:?w1.w]
        LD        (Y), A
        LDW       X, S:?w0
        ADDW      X, #0x5
        LDW       Y, X
        LD        A, (Y)
        LD        [S:?w1.w], A
        LDW       X, S:?w0
        INCW      X
        LD        A, (X)
        LD        (Y), A
        LD        A, S:?b4
        LD        (X), A
        LDW       X, S:?w0
        ADDW      X, #0x2
        LDW       Y, X
        LD        A, (Y)
        LD        S:?b2, A
        LDW       X, S:?w0
        ADDW      X, #0xa
        LD        A, (X)
        LD        (Y), A
        LD        A, S:?b2
        LD        (X), A
        LDW       X, S:?w0
        ADDW      X, #0x6
        LDW       Y, X
        LD        A, (Y)
        LD        S:?b2, A
        LDW       X, S:?w0
        ADDW      X, #0xe
        LD        A, (X)
        LD        (Y), A
        LD        A, S:?b2
        LD        (X), A
        LDW       X, S:?w0
        ADDW      X, #0x3
        LD        A, (X)
        LD        S:?b2, A
        LDW       Y, S:?w0
        ADDW      Y, #0x7
        LD        A, (Y)
        LD        (X), A
        LDW       X, S:?w0
        ADDW      X, #0xb
        LD        A, (X)
        LD        (Y), A
        LDW       Y, S:?w0
        ADDW      Y, #0xf
        LD        A, (Y)
        LD        (X), A
        LD        A, S:?b2
        LD        (Y), A
        RETF
          CFI EndBlock cfiBlock35
//  192 
//  193 
//  194 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock36 Using cfiCommon0
          CFI Function InvSubBytesAndXOR
        CODE
//  195 void InvSubBytesAndXOR(uint8 * bytes, uint8 * key, uint8 count)
//  196 {
InvSubBytesAndXOR:
        LDW       S:?w0, X
        LDW       X, Y
        LD        S:?b2, A
//  197 	//perro=17;
//  198 	do {
//  199 //		*bytes=sBoxInv[*bytes]^*key; // Inverse substitute every byte in state and add key.
//  200 		*bytes=block2[*bytes]^*key; // Use block2 directly. Increases speed.
??InvSubBytesAndXOR_0:
        LD        A, [S:?w0.w]
        CLRW      Y
        LD        YL, A
        LD        A, (L:block2,Y)
        XOR       A, (X)
        LD        [S:?w0.w], A
//  201 		bytes++;
        LDW       Y, S:?w0
        INCW      Y
        LDW       S:?w0, Y
//  202 		key++;
        INCW      X
//  203 	}while(--count);
        LD        A, S:?b2
        DEC       A
        LD        S:?b2, A
        JRNE      ??InvSubBytesAndXOR_0
//  204 }
        RETF
          CFI EndBlock cfiBlock36
//  205 
//  206 
//  207 
//  208 void InvShiftRows(uint8 * state)
//  209 {
//  210 	uint8 temp;
//  211 
//  212 	// Note: State is arranged column by column.
//  213 	//perro=18;
//  214 
//  215 	// Cycle second row right one time.
//  216 	temp=state[1+3*4];
//  217 	state[1+3*4]=state[1+2*4];
//  218 	state[1+2*4]=state[1+1*4];
//  219 	state[1+1*4]=state[1+0*4];
//  220 	state[1+0*4]=temp;
//  221 
//  222 	// Cycle third row right two times.
//  223 	temp=state[2+0*4];
//  224 	state[2+0*4]=state[2+2*4];
//  225 	state[2+2*4]=temp;
//  226 	temp=state[2+1*4];
//  227 	state[2+1*4]=state[2+3*4];
//  228 	state[2+3*4]=temp;
//  229 
//  230 	// Cycle fourth row right three times, ie. left once.
//  231 	temp=state[3+0*4];
//  232 	state[3+0*4]=state[3+1*4];
//  233 	state[3+1*4]=state[3+2*4];
//  234 	state[3+2*4]=state[3+3*4];
//  235 	state[3+3*4]=temp;
//  236 }
//  237 
//  238 
//  239 
//  240 void InvMixColumns(uint8 * state)
//  241 {
//  242 	//perro=19;
//  243 	InvMixColumn(state+0*4);
//  244 	InvMixColumn(state+1*4);
//  245 	InvMixColumn(state+2*4);
//  246 	InvMixColumn(state+3*4);
//  247 }
//  248 
//  249 
//  250 
//  251 void XORBytes(uint8 * bytes1, uint8 * bytes2, uint8 count)
//  252 {
//  253 	//perro=20;
//  254 	do {
//  255 		*bytes1^=*bytes2; // Add in GF(2), ie. XOR.
//  256 		bytes1++;
//  257 		bytes2++;
//  258 	}while(--count);
//  259 }
//  260 
//  261 
//  262 
//  263 //void CopyBytes(uint8 * to, uint8 * from, uint8 count)
//  264 //{
//  265 //	do {
//  266 //		*to=*from;
//  267 //		to++;
//  268 //		from++;
//  269 //	}while(--count);
//  270 //}
//  271 
//  272 
//  273 
//  274 void KeyExpansion(uint8 * expandedKey)
//  275 {
//  276 	uint8 temp[4];
//  277 	uint8 i;
//  278 	uint8 Rcon[4];
//  279 	unsigned char BOOTFLASH * key;
//  280 	//perro=21;
//  281 	Rcon[0]=0x01;
//  282 	Rcon[1]=0x00;
//  283 	Rcon[2]=0x00;
//  284 	Rcon[3]=0x00; // Round constant.
//  285 	key=kTable;
//  286 
//  287 	// Copy key to start of expanded key.
//  288 	i=KEYLENGTH;
//  289 	do {
//  290 		*expandedKey=*key;
//  291 		expandedKey++;
//  292 		key++;
//  293 	}while(--i);
//  294 
//  295 	//Prepare last 4 bytes of key in temp.
//  296 	expandedKey -=4;
//  297 	temp[0]=*(expandedKey++);
//  298 	temp[1]=*(expandedKey++);
//  299 	temp[2]=*(expandedKey++);
//  300 	temp[3]=*(expandedKey++);
//  301 
//  302 	// Expand key.
//  303 	i=KEYLENGTH;
//  304 	while(i < BLOCKSIZE*(ROUNDS+1)) {
//  305 		// Are we at the start of a multiple of the key size?
//  306 		if((i % KEYLENGTH) ==0) {
//  307 			CycleLeft(temp); // Cycle left once.
//  308 			SubBytes(temp, 4); // Substitute each byte.
//  309 			XORBytes(temp, Rcon, 4); // Add constant in GF(2).
//  310 			*Rcon=(*Rcon<<1)^(*Rcon & 0x80?BPOLY:0);
//  311 		}
//  312 
//  313 		// Keysize larger than 24 bytes, ie. larger that 192 bits?
//  314 		#if KEYLENGTH > 24
//  315 		// Are we right past a block size?
//  316 		else if((i % KEYLENGTH) ==BLOCKSIZE) {
//  317 			SubBytes(temp, 4); // Substitute each byte.
//  318 		}
//  319 		#endif
//  320 
//  321 		// Add bytes in GF(2) one KEYLENGTH away.
//  322 		XORBytes(temp, expandedKey-KEYLENGTH, 4);
//  323 
//  324 		// Copy result to current 4 bytes.
//  325 		*(expandedKey++)=temp[0];
//  326 		*(expandedKey++)=temp[1];
//  327 		*(expandedKey++)=temp[2];
//  328 		*(expandedKey++)=temp[3];
//  329 
//  330 		i +=4; // Next 4 bytes.
//  331 	}	
//  332 }
//  333 
//  334 
//  335 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock37 Using cfiCommon0
          CFI Function InvCipher
        CODE
//  336 void InvCipher(uint8 * block, uint8 * expandedKey)
//  337 {
InvCipher:
        CALLF     L:?push_l2
          CFI ?b11 Frame(CFA, -3)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b8 Frame(CFA, -6)
          CFI CFA SP+7
        PUSH      S:?b12
          CFI ?b12 Frame(CFA, -7)
          CFI CFA SP+8
        LDW       S:?w5, X
//  338 	uint8 round=ROUNDS-1;
//  339 	//perro=22;
//  340 	expandedKey +=BLOCKSIZE * ROUNDS;
        ADDW      Y, #0xe0
        LDW       S:?w4, Y
//  341 
//  342 	XORBytes(block, expandedKey, 16);
        LD        A, #0x10
        CALLF     XORBytes
//  343 	expandedKey -=BLOCKSIZE;
        LDW       X, S:?w4
        ADDW      X, #0xfffffffffffffff0
        LDW       S:?w4, X
        MOV       S:?b12, #0xd
//  344 
//  345 	do {
//  346 		InvShiftRows(block);
??InvCipher_0:
        CALLF     ?Subroutine0
//  347 		InvSubBytesAndXOR(block, expandedKey, 16);
//  348 		expandedKey -=BLOCKSIZE;
??CrossCallReturnLabel_1:
        LDW       X, S:?w4
        ADDW      X, #0xfffffffffffffff0
        LDW       S:?w4, X
//  349 		InvMixColumns(block);
        LDW       X, S:?w5
        CALLF     InvMixColumns
//  350 	}while(--round);
        LD        A, S:?b12
        DEC       A
        LD        S:?b12, A
        JRNE      ??InvCipher_0
//  351 
//  352 	InvShiftRows(block);
        CALLF     ?Subroutine0
//  353 	InvSubBytesAndXOR(block, expandedKey, 16);
//  354 }
??CrossCallReturnLabel_0:
        POP       S:?b12
          CFI ?b12 SameValue
          CFI CFA SP+7
        JPF       L:?epilogue_l2
          CFI EndBlock cfiBlock37
//  355 
//  356 
//  357 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock38 Using cfiCommon0
          CFI Function aesInit
        CODE
//  358 void aesInit(unsigned char * tempbuf)
//  359 {
aesInit:
        CALLF     L:?push_w4
          CFI ?b9 Frame(CFA, -3)
          CFI ?b8 Frame(CFA, -4)
          CFI CFA SP+5
        LDW       S:?w4, X
//  360 	//perro=23;
//  361 WatchDog();
        MOV       L:0x50e0, #0xaa
//  362 	powTbl=block1;
        LDW       X, #block1
        LDW       L:powTbl, X
//  363 	logTbl=block2;
        LDW       X, #block2
        LDW       L:logTbl, X
//  364 	CalcPowLog(powTbl,logTbl);
        LDW       Y, #block2
        LDW       X, #block1
        CALLF     CalcPowLog
//  365 WatchDog();
        MOV       L:0x50e0, #0xaa
//  366 	sBox=tempbuf;
        LDW       X, S:?w4
        LDW       L:sBox, X
//  367 	CalcSBox(sBox);
        CALLF     CalcSBox
//  368 WatchDog();
        MOV       L:0x50e0, #0xaa
//  369 	expandedKey=block1;
        LDW       X, #block1
        LDW       L:expandedKey, X
//  370 	KeyExpansion(expandedKey);
        CALLF     KeyExpansion
//  371 WatchDog();	
        MOV       L:0x50e0, #0xaa
//  372 	sBoxInv=block2; // Must be block2.
        LDW       X, #block2
        LDW       L:sBoxInv, X
//  373 	CalcSBoxInv(sBox, sBoxInv);
        LDW       Y, #block2
        LDW       X, L:sBox
        CALLF     CalcSBoxInv
//  374 WatchDog();
        MOV       L:0x50e0, #0xaa
//  375 }	
        JPF       L:?epilogue_w4
          CFI EndBlock cfiBlock38
//  376 
//  377 
//  378 

        SECTION `.huge_func.text`:CODE:REORDER:NOROOT(0)
          CFI Block cfiBlock39 Using cfiCommon0
          CFI Function aesDecrypt
        CODE
//  379 void aesDecrypt(unsigned char * buffer,unsigned char * chainBlock)
//  380 {
aesDecrypt:
        CALLF     L:?push_l2
          CFI ?b11 Frame(CFA, -3)
          CFI ?b10 Frame(CFA, -4)
          CFI ?b9 Frame(CFA, -5)
          CFI ?b8 Frame(CFA, -6)
          CFI CFA SP+7
        SUB       SP, #0x10
          CFI CFA SP+23
        LDW       S:?w4, X
        LDW       S:?w5, Y
//  381 #ifdef COMPILAR_AES
//  382 	uint8 temp[BLOCKSIZE];
//  383 
//  384 	//perro=24;
//  385 WatchDog();
        MOV       L:0x50e0, #0xaa
//  386 	CopyBytes(temp,buffer,BLOCKSIZE);
        LDW       X, #0x10
        LDW       S:?w0, X
        LDW       Y, S:?w4
        LDW       X, SP
        INCW      X
        CALLF     CopyBytes
//  387 WatchDog();
        MOV       L:0x50e0, #0xaa
//  388 	InvCipher(buffer,expandedKey);
        LDW       Y, L:expandedKey
        LDW       X, S:?w4
        CALLF     InvCipher
//  389 WatchDog();
        MOV       L:0x50e0, #0xaa
//  390 	XORBytes(buffer,chainBlock,BLOCKSIZE);
        LD        A, #0x10
        LDW       Y, S:?w5
        LDW       X, S:?w4
        CALLF     XORBytes
//  391 WatchDog();
        MOV       L:0x50e0, #0xaa
//  392 	CopyBytes(chainBlock,temp,BLOCKSIZE);
        LDW       X, #0x10
        LDW       S:?w0, X
        LDW       Y, SP
        INCW      Y
        LDW       X, S:?w5
        CALLF     CopyBytes
//  393 WatchDog();
        MOV       L:0x50e0, #0xaa
//  394 #else
//  395 	uint8 c;
//  396 	for(c=0;c<16;c++)
//  397 		buffer[c]-=c;
//  398 #endif
//  399 }
        ADD       SP, #0x10
          CFI CFA SP+7
        JPF       L:?epilogue_l2
          CFI EndBlock cfiBlock39

        SECTION VREGS:DATA:REORDER:NOROOT(0)

        END
//  400 #endif
// 
// 1 375 bytes in section .huge_func.text
//   512 bytes in section .near.bss
//    32 bytes in section .near.rodata
//    10 bytes in section MY_ZEROPAGE
// 
// 1 375 bytes of CODE  memory
//    32 bytes of CONST memory
//   522 bytes of DATA  memory
//
//Errors: none
//Warnings: none
