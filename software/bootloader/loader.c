#include "compiler.h"
#include "micro.h"
#include "loader.h"
#include "aes.h"
#include "flash.h"

#define RESET_REMAPEADO	0x9000	//!!!!!!!!!!!IMPORTANTE: este número debe conincidir con la configuración del linker (archivo icf)

#define COMPILAR_USART2
#define USART_LOADER	UART2

#ifdef STM8S105
	#ifdef COMPILAR_USART2
		#define USART_SR_RXNE	UART2_SR_RXNE
		#define USART_SR_TXE	UART2_SR_TXE
	#endif
#endif
	
#if defined(COMPILAR_USART1)
	#ifdef CLK_PCKENR1_UART1
		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART1;//Habilitar reloj de la UART1
	#else
		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_USART1;//Habilitar reloj de la USART1 del STM8L151
	#endif
	#define USART_CR1_R8		UART1_CR1_R8
	#define USART_CR1_T8      	UART1_CR1_T8
	#define USART_CR1_USARTD  	UART1_CR1_UARTD
	#define USART_CR1_M       	UART1_CR1_M
	#define USART_CR1_WAKE    	UART1_CR1_WAKE
	#define USART_CR1_PCEN    	UART1_CR1_PCEN
	#define USART_CR1_PS      	UART1_CR1_PS
	#define USART_CR1_PIEN    	UART1_CR1_PIEN
	#define USART_CR2_TIEN    	UART1_CR2_TIEN 
	#define USART_CR2_TCIEN   	UART1_CR2_TCIEN
	#define USART_CR2_RIEN    	UART1_CR2_RIEN 
	#define USART_CR2_ILIEN   	UART1_CR2_ILIEN
	#define USART_CR2_TEN     	UART1_CR2_TEN  
	#define USART_CR2_REN     	UART1_CR2_REN  
	#define USART_CR2_RWU     	UART1_CR2_RWU  
	#define USART_CR2_SBK     	UART1_CR2_SBK  
	#ifdef UART1_SR_TC
		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART1_SR_TC)==0)
	#else
		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
	#endif
#elif defined(COMPILAR_USART2)
	#ifdef CLK_PCKENR1_UART2
		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART2;//Habilitar reloj de la UART2
	#else
		#define UART_CLK_ENABLE()	CLK->PCKENR3|=CLK_PCKENR3_USART2;//Habilitar reloj de la USART2	del STM8L151
	#endif
	#define USART_CR1_R8		UART2_CR1_R8
	#define USART_CR1_T8      	UART2_CR1_T8
	#define USART_CR1_USARTD  	UART2_CR1_UARTD
	#define USART_CR1_M       	UART2_CR1_M
	#define USART_CR1_WAKE    	UART2_CR1_WAKE
	#define USART_CR1_PCEN    	UART2_CR1_PCEN
	#define USART_CR1_PS      	UART2_CR1_PS
	#define USART_CR1_PIEN    	UART2_CR1_PIEN
	#define USART_CR2_TIEN    	UART2_CR2_TIEN 
	#define USART_CR2_TCIEN   	UART2_CR2_TCIEN
	#define USART_CR2_RIEN    	UART2_CR2_RIEN 
	#define USART_CR2_ILIEN   	UART2_CR2_ILIEN
	#define USART_CR2_TEN     	UART2_CR2_TEN  
	#define USART_CR2_REN     	UART2_CR2_REN  
	#define USART_CR2_RWU     	UART2_CR2_RWU  
	#define USART_CR2_SBK     	UART2_CR2_SBK  
	#ifdef UART2_SR_TC
		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART2_SR_TC)==0)
	#else
		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
	#endif
#elif defined(COMPILAR_USART3)
	#ifdef CLK_PCKENR1_UART3
		#define UART_CLK_ENABLE()	CLK->PCKENR1|=CLK_PCKENR1_UART3;//Habilitar reloj de la UART3
	#else
		#define UART_CLK_ENABLE()	CLK->PCKENR3|=CLK_PCKENR3_USART3;//Habilitar reloj de la USART3 del STM8L151
	#endif
	#define USART_CR1_R8		UART3_CR1_R8
	#define USART_CR1_T8      	UART3_CR1_T8
	#define USART_CR1_USARTD  	UART3_CR1_UARTD
	#define USART_CR1_M       	UART3_CR1_M
	#define USART_CR1_WAKE    	UART3_CR1_WAKE
	#define USART_CR1_PCEN    	UART3_CR1_PCEN
	#define USART_CR1_PS      	UART3_CR1_PS
	#define USART_CR1_PIEN    	UART3_CR1_PIEN
	#define USART_CR2_TIEN    	UART3_CR2_TIEN 
	#define USART_CR2_TCIEN   	UART3_CR2_TCIEN
	#define USART_CR2_RIEN    	UART3_CR2_RIEN 
	#define USART_CR2_ILIEN   	UART3_CR2_ILIEN
	#define USART_CR2_TEN     	UART3_CR2_TEN  
	#define USART_CR2_REN     	UART3_CR2_REN  
	#define USART_CR2_RWU     	UART3_CR2_RWU  
	#define USART_CR2_SBK     	UART3_CR2_SBK  
	#ifdef UART3_SR_TC
		#define WaitTxSCI()	while(((USART_LOADER->SR) & UART3_SR_TC)==0)
	#else
		#define WaitTxSCI()	while(((USART_LOADER->SR) & USART_SR_TC)==0)
	#endif
#endif




//typedef FAR void (*)(void) TFunction;
typedef  void (*TFunction)(void);

//main application code (user reset) - init user code start - to interrupt table reset jump
const TFunction MainUserApplication = (TFunction)RESET_REMAPEADO;
//address for GO command
TFunction GoAddress;

//-------------------------------------------------------Comunicaciones------------------------------------------------------------
//El micro empieza la comunicación enviando START al ordenador, que debe estar esperando y responder rápidamente.
//El ordenador envía frames al micro. Cada frame tiene:
//Tamaño - Firma - comando - CRC
//El tamaño es de firma+comando+CRC
//La firma y el comando están encriptados con la misma clave que tiene guardada el micro.
//Formato de los comandos que el ordenador envía al micro:
//Bytes		Descripción
//1			Tipo de frame (Borrar, escribir, ...), también indica el tipo de memoria (flash interna, flash externa...)
//3			Dirección (HH.H.L.LL) del primer byte de la memoria
//2			Tamaño (H.L) de los datos que vienen a continuación
//n			Datos
//2			crc
//El micro contesta ACK si el CRC es correcto, la firma es correcta, el comando se ejecuta correctamente. En otro caso un error

//Protocolo de comunicaciones
#define COMANDO_EOF 					0
#define COMANDO_BORRAR_FLASH_INTERNA 	1
#define COMANDO_ESCRIBIR_FLASH_INTERNA 	2
#define COMANDO_LEER_FLASH_INTERNA	 	3
#define COMANDO_BORRAR_FLASH_EXTERNA	4
#define COMANDO_ESCRIBIR_FLASH_EXTERNA	5
#define COMANDO_LEER_FLASH_EXTERNA		6
#define COMANDO_RESET 					7

#define START							(0xFC)
#define ACK								(0x03)
#define ERROR_MEMORIA					(0x13)
#define ERROR_FIRMA						(0x23)
#define ERROR_CRC						(0x33)
#define ERROR_FORMATO					(0x43)

//FREESCALE#ifdef COMPILAR_BOOTLOADER_SCI1
//FREESCALE	#define SCIS1_RDRF	SCI1S1_RDRF
//FREESCALE	#define SCID		SCI1D
//FREESCALE	#define SCIS1_TDRE	SCI1S1_TDRE
//FREESCALE#endif
//FREESCALE#ifdef COMPILAR_BOOTLOADER_SCI2
//FREESCALE	#define SCIS1_RDRF	SCI2S1_RDRF
//FREESCALE	#define SCID		SCI2D
//FREESCALE	#define SCIS1_TDRE	SCI2S1_TDRE
//FREESCALE#endif

//struct
//{
//	uint8 Firma		;
//	uint8 Crc		;
//	uint8 Borrar	;
//	uint8 Escribir	;
//}error 				;//!!!!!!!!para depurar
//uint8 perro			;//!!!!!!!!para depurar
uint8 errores			;//cuenta el número de errores detectados para salir del bootloader y no quedarse bloqueado con la placa de relés
frameindex_t frameSize	;//tamaño del frame
frameindex_t n			;//cuenta el número de bytes recibidos en el frame
uint8 *p				;//Puntero al buffer de recepción
uint16 crc				;//para calcular crc en micros S08
uint8  c				;//para bucles del los micros S08 porque es más rápido en MY_ZEROPAGE que en la pila
uint8  d				;//para calcular el CRC en S08 más rápido en MY_ZEROPAGE
uint32 m				;//para calcular el CRC en S08 más rápido en MY_ZEROPAGE
uint8 comando			;//comando recibido en el frame
word4bytes address		;//dirección de memoria recibida en el comando
word2bytes nBytes		;//tamaño recibido en el comando
unsigned char chainCipherBlock[16];		// Buffer for Cipher Block Unchaining
#if KEY_COUNT > 0
uint8 tempbuf[256]; //Buffer temporal para aesInit, estático porque en la pila da problemas
#endif
uint8 rxBuffer[BUFFER_SIZE];		//Buffer de recepción del frame

void GoToApp(void)
{
	//reset stack pointer (lower byte - because compiler decreases SP with some bytes)			
	asm("LDW X,  SP ");
	asm("LD  A,  $FF");
	asm("LD  XL, A  ");
	asm("LDW SP, X  ");
	asm("JPF $9000");
	ILOP_RESET();	//Reset por código de instrucción ilegal (0x75) 
}

#define CRC_SIZE 2
#define CRC_SEED 0xAA55
void CalculaCRC(uint8 *pOrigen,uint16 size)
{
	#define crcPoly 0x1021
	//perro=100;

	crc=CRC_SEED;
	while(size)
	{
		if (size>=128)d=64;
		else		  d=(uint8)size;
		size-=d;
		WatchDog();
		do{
			m=(((unsigned long)crc<<8)|*pOrigen++)&0x00FFFFFF;
			for (c=0;c<8;c++)
				if ((m<<=1) & 0x1000000)
					m^=((unsigned long)crcPoly << 8);
			crc=(uint16)(m>>8);
		}while(--d);
	}
	//perro=101;
}

//uint8 testCRC[18];
//uint16 i;
//uint16 VerificaCRC(void)
//{
//	for(i=0;i<16;i++)testCRC[i]=i;
//	testCRC[16]=0;
//	testCRC[17]=0;
//	i=CalculaCRC(testCRC,18);
//	testCRC[16]=i>>8;
//	testCRC[17]=i;
//	i=CalculaCRC(testCRC,18);
//	if (i)
//	return 1;
//	return 0;
//}


#if KEY_COUNT > 0
BOOTFLASH unsigned char initialVector[16] =
{
	(unsigned char)((INITIALVECTOR_3 & 0xFF000000) >> 24),
	(unsigned char)((INITIALVECTOR_3 & 0x00FF0000) >> 16),
	(unsigned char)((INITIALVECTOR_3 & 0x0000FF00) >> 8	),
	(unsigned char)((INITIALVECTOR_3 & 0x000000FF) >> 0	),
	(unsigned char)((INITIALVECTOR_2 & 0xFF000000) >> 24),
	(unsigned char)((INITIALVECTOR_2 & 0x00FF0000) >> 16),
	(unsigned char)((INITIALVECTOR_2 & 0x0000FF00) >> 8	),
	(unsigned char)((INITIALVECTOR_2 & 0x000000FF) >> 0	),
	(unsigned char)((INITIALVECTOR_1 & 0xFF000000) >> 24),
	(unsigned char)((INITIALVECTOR_1 & 0x00FF0000) >> 16),
	(unsigned char)((INITIALVECTOR_1 & 0x0000FF00) >> 8	),
	(unsigned char)((INITIALVECTOR_1 & 0x000000FF) >> 0	),
	(unsigned char)((INITIALVECTOR_0 & 0xFF000000) >> 24),
	(unsigned char)((INITIALVECTOR_0 & 0x00FF0000) >> 16),
	(unsigned char)((INITIALVECTOR_0 & 0x0000FF00) >> 8	),
	(unsigned char)((INITIALVECTOR_0 & 0x000000FF) >> 0	)
};
#endif // KEY_COUNT > 0

void CopyBytes(uint8 *to,uint8* from,uint16 count)
{
	//perro=1;
	WatchDog();
	do
	{
		*to=*from;
		to++;
		from++;
	}while(--count);
}

unsigned char RecibeByteSCI(uint8_t *pRAM)
{
//	uint8 c=64;//Cambiar este valor para cambiar el tiempo que está esperando datos del ordenador
	uint8 c=128;//Cambiar este valor para cambiar el tiempo que está esperando datos del ordenador
	uint16 t;
	//perro=2;
	do
	{
		WatchDog();
		t=1024;
		while(--t)if((USART_LOADER->SR) & USART_SR_RXNE){*pRAM=USART_LOADER->DR;return 0;}
//		while(--t)if((USART_LOADER->SR) & USART_SR_RXNE)return USART_LOADER->DR;
	}while(--c);
//	ILOP_RESET();//Si no recibe nada en un tiempo se resetea para salir del bootloader
	return 1;
}
void EnviaByteSCI(unsigned char d)
{
	//perro=3;

	//wait for Tx empty
	while(((USART_LOADER->SR) & USART_SR_TXE)==0);//esperar registro de transmisión vacío
	USART_LOADER->DR=d;//enviar byte
	//wait for transmission complete
//	while(((USART_LOADER->SR) & USART_SR_TC)==0);//esperar fin de transmisión
	WatchDog();
}

void EnviaByteErrorSCI(uint8 d)
{
	/*error.Borrar++;*/
	/*error.Firma++;*/
	/*error.Crc++;*/
	if (++errores>=16)	{GoToApp();}//Reset después de muchos errores porque puede que no esté conectado al ordenador sino a otra placa
	else				EnviaByteSCI(d);
}

void main(void)
{//Después de reset siempre ejecuta el bootloader porque la placa normalmente nunca se resetea porque tiene pila
//Si después de un tiempo no recibe nada por USART_LOADER salta a la aplicación.
	disableInterrupts();	//deshabilitar interrupciones
	CLK->CKDIVR=0x00;//System clock source/1 --> 16MHz

	UART_CLK_ENABLE();

//Configurar pines RX2/TX2
//	ODR	putput
//	IDR	input
//	DDR	1=salida, 0=entrada
//	CR1	1=salida push-pull o entrada con pull-up, 0=salida open drain o entrada sin pull-up
//	CR2	1=salida rápida o entrada con interrupción, 0=salida lenta o entrada sin interrupción	//slow=2MHz, fast=10MHz
	#define PULL_SI	1	//CR1
	#define PULL_NO	0	//CR1
	#define IRQ_SI	1	//CR2
	#define IRQ_NO	0	//CR2
	#define FAST_SI	1	//CR2
	#define FAST_NO	0	//CR2
	#define SALIDA	1	//DDR
	#define ENTRADA	0	//DDR
//	GPIO_Mode	In_PU_No_IT	In_PU_IT	In_FL_No_IT	In_FL_IT	Out_PP_Low_Slow	Out_PP_High_Slow
//				PULL_SI	+	PULL_SI	+	PULL_NO	+	PULL_NO	+	PULL_SI	+		PULL_SI	+		
//				IRQ_NO	+	IRQ_SI	+	FAST_NO	+	FAST_NO	+	FAST_NO	+		FAST_NO	+		
//				0		+	0		+	0		+	0		+	0		+		1		+		
//				ENTRADA	+	ENTRADA	+	ENTRADA	+	ENTRADA	+	SALIDA	+		SALIDA	+		

//				HYDRO_SEL0		SWIM			HYDRO_SEL1		HYDRO_SEL2		ZUM				TX				RX				SYNC50HZ
//				In_PU_No_IT  	Out_PP_Low_Slow	In_PU_No_IT  	In_PU_No_IT  	Out_PP_High_SlowIn_PU_No_IT  	In_PU_No_IT  	In_PU_No_IT
	GPIOD->CR1=	0x01*PULL_SI	+0x02*PULL_SI	+0x04*PULL_SI	+0x08*PULL_SI	+0x10*PULL_SI	+0x20*PULL_SI	+0x40*PULL_SI	+0x80*PULL_SI	;//PULL_SI, PULL_NO
	GPIOD->CR2=	0x01*FAST_NO	+0x02*IRQ_NO	+0x04*IRQ_NO	+0x08*IRQ_NO	+0x10*IRQ_NO	+0x20*FAST_NO	+0x40*IRQ_NO	+0x80*IRQ_NO	;//IRQ_SI, IRQ_NO, FAST_SI, FAST_NO
	GPIOD->ODR=	0x01*0			+0x02*0			+0x04*0			+0x08*0			+0x10*0			+0x20*1			+0x40*1			+0x80*0			;//Valor como salida
	GPIOD->DDR=	0x01*ENTRADA	+0x02*ENTRADA	+0x04*ENTRADA	+0x08*ENTRADA	+0x10*ENTRADA	+0x20*SALIDA	+0x40*ENTRADA	+0x80*ENTRADA	;//ENTRADA, SALIDA

	USART_LOADER->CR1=	0*USART_CR1_R8		+//Receive Data bit 8
						0*USART_CR1_T8      +//Transmit data bit 8
						0*USART_CR1_USARTD  +//USART Disable (for low power consumption)
						0*USART_CR1_M       +//Word length mask
						0*USART_CR1_WAKE    +//Wake-up method mask
						0*USART_CR1_PCEN    +//Parity Control Enable mask
						0*USART_CR1_PS      +//USART Parity Selection
						0*USART_CR1_PIEN    ;//USART Parity Interrupt Enable mask
	USART_LOADER->CR2=	0*USART_CR2_TIEN    +//Transmitter Interrupt Enable mask
						0*USART_CR2_TCIEN   +//TransmissionComplete Interrupt Enable mask
						0*USART_CR2_RIEN    +//Receiver Interrupt Enable mask
						0*USART_CR2_ILIEN   +//IDLE Line Interrupt Enable mask
						1*USART_CR2_TEN     +//Transmitter Enable mask
						1*USART_CR2_REN     +//Receiver Enable mask
						0*USART_CR2_RWU     +//Receiver Wake-Up mask
						0*USART_CR2_SBK     ;//Send Break mask
	//16MHz/1Mbaudios=16=0x0010		0xABCD-->BRR2=0xAD	BRR1=0xBC
//	USART_LOADER->BRR2 = 0x00;//ESCRIBIR ANTES QUE BRR1
//	USART_LOADER->BRR1 = 0x01;

	//16MHz/500000baudios=32=0x0020		0xABCD-->BRR2=0xAD	BRR1=0xBC
	USART_LOADER->BRR2 = 0x00;//ESCRIBIR ANTES QUE BRR1
	USART_LOADER->BRR1 = 0x02;

	//16MHz/115200baudios=138,8=0x008B		0xABCD-->BRR2=0xAD	BRR1=0xBC
//	USART_LOADER->BRR2 = 0x0B;//ESCRIBIR ANTES QUE BRR1
//	USART_LOADER->BRR1 = 0x08;
	
	//Habilitar escritura en flash de programa
	FLASH->PUKR = 0x56;
	FLASH->PUKR = 0xAE;

	//Habilitar escritura en flash de datos
	FLASH->DUKR = 0xAE; /* Warning: keys are reversed on data memory !!! */
	FLASH->DUKR = 0x56;

	//Loader
#if KEY_COUNT > 0
	CopyBytes(chainCipherBlock,(uint8 *)initialVector,sizeof(initialVector));//Copiar initialVector de flash a RAM
	aesInit(tempbuf);//Inicializar algoritmo AES
	//ESTO CUESTA 34ms en un STM8L151C8 @16MHz
#endif
	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
	for(n=0;n<65535;n++){WatchDog();WatchDog();WatchDog();WatchDog();WatchDog();}//10K=13.8ms, 50K=69ms, 65535=69ms
//	for(n=0;n<8;n++)
//	{//Enviar varios caracteres antes de start para medir el baudrate y dar tiempo a que suba la alimentación
//		EnviaByteSCI(0x55);//Avisar al ordenador que ya puede enviar el programa
//		EnviaByteSCI(0);
//		EnviaByteSCI(START);
//		WatchDog();
//	}
//	for(n=0;n<100;n++){WatchDog();}

	EnviaByteSCI(START);//Avisar al ordenador que ya puede enviar el programa
		
	for (;;)
	{
		//Recibir tamaño de frame (que incluye datos + crc)
//		n=frameSize=((frameindex_t)RecibeByteSCI()<<8)|RecibeByteSCI();
		if (RecibeByteSCI(&nBytes.UINT8.H)){EnviaByteErrorSCI(ERROR_FORMATO);continue;}
		if (RecibeByteSCI(&nBytes.UINT8.L)){EnviaByteErrorSCI(ERROR_FORMATO);continue;}
		n=frameSize=nBytes.UINT16;
		//Si el tamaño es 0 o mayor que el buffer, salir del bootloader porque puede ser una placa en lugar del ordenador
		if ((n>0)&&(n<=BUFFER_SIZE))
		{
			//Recibir frame en rxBuffer
			p=rxBuffer;
//			do{*p++=RecibeByteSCI(p);}while(--n);
			do{if (RecibeByteSCI(p++))break;}while(--n);
			//calcular el CRC de rxBuffer
			if (n)crc=0xEEEE;else CalculaCRC(rxBuffer,frameSize);
			if (crc==0x0000)
			{//Si el CRC del frame es correcto, analiza su contenido
				#if KEY_COUNT>0
				//Descifrar el frame recibido, de 16 en 16 bytes. Los frames SIEMPRE tienen tamaño múltiplo de 16 porque se añade basura para rellenar
				p=rxBuffer;			
				frameSize-=CRC_SIZE;//el CRC se ignora
				do
				{
					aesDecrypt(p,chainCipherBlock);
					p+=16;
				}while(frameSize-=16);
				#endif //KEY_COUNT>0

				p=rxBuffer;
				if ((*p++==(unsigned char)((SIGNATURE & 0xFF000000)>>24))&&
					(*p++==(unsigned char)((SIGNATURE & 0x00FF0000)>>16))&&
					(*p++==(unsigned char)((SIGNATURE & 0x0000FF00)>> 8))&&
					(*p++==(unsigned char)((SIGNATURE & 0x000000FF)>> 0)))
				{//Si la firma es correcta se ejecutan los comandos que hay a continuación
					//Decodificar comandos hasta encontrar EOF
					while (COMANDO_EOF!=(comando=*p++))//Ignorar Waning del compilador (Assignment in condition)
					{
						//Dirección de memoria (4 bytes)
						address.UINT16.H.UINT8.H=*p++;
						address.UINT16.H.UINT8.L=*p++;
						address.UINT16.L.UINT8.H=*p++;
						address.UINT16.L.UINT8.L=*p++;
						//Número de bytes
						nBytes.UINT8.H=*p++;
						nBytes.UINT8.L=*p++;
						WatchDog();
						switch (comando)
						{
							case COMANDO_BORRAR_FLASH_INTERNA://Borrar página de flash
								BorraPaginaFlash(address);
								if (VerificaPaginaBorrada(address))				EnviaByteErrorSCI(ERROR_MEMORIA);//verificar desde la dirección inicial hasta el final de la página
								else											EnviaByteSCI(ACK);
								break;
							case COMANDO_ESCRIBIR_FLASH_INTERNA:
								CopiaRAMaFlash(   address,p,nBytes.UINT16);
								if (VerificaFlash(address,p,nBytes.UINT16))		EnviaByteErrorSCI(ERROR_MEMORIA);
								else											EnviaByteSCI(ACK);
								p+=nBytes.UINT16;
								break;
#ifdef COMPILAR_MEMORIA_EXTERNA
							case COMANDO_BORRAR_FLASH_EXTERNA:
//										if (M25P10_VerifyFF(address.UINT32,M25P10_SIZE_SECTOR))	//Si no está borrado el sector
									M25P10_SectorErase(address.UINT32);					//borrarlo. Si está borrado no se borra por velocidad.
								WatchDog();
								if (M25P10_VerifyFF(address.UINT32,M25P10_SIZE_SECTOR))			EnviaByteErrorSCI(ERROR_MEMORIA);
								else															EnviaByteSCI(ACK);
								break;
							case COMANDO_ESCRIBIR_FLASH_EXTERNA:
								M25P10_PageProgram(p,address.UINT32,nBytes.UINT8.L);				
								if (M25P10_Verify(p,address.UINT32,nBytes.UINT8.L))				EnviaByteErrorSCI(ERROR_MEMORIA); 
								else 															EnviaByteSCI(ACK);
								p+=nBytes.UINT16;
								break;
#endif
							case COMANDO_RESET:													EnviaByteSCI(ACK);
								WaitTxSCI();
								GoToApp();
							default://Basura de 1 byte, no se responde nada porque este comando solo puede ir delante de un comando, nunca detrás.
								p-=6;//quitar dirección y tamaño porque este comando no los tiene
								break;
						}
						WatchDog();
					}
				}
				else
	    			{EnviaByteErrorSCI(ERROR_FIRMA);}
					
			}
	    	else
	    		{EnviaByteErrorSCI(ERROR_CRC);}
		}
		else
    		{EnviaByteErrorSCI(ERROR_FORMATO);}
  	}
}

