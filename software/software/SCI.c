//////////////////////////SCI.C////////////////////////////////
#include "compiler.h"
#include "iodefine.h"
#include "sci.h"
#include "mat.h"
#include "test.h"
#include "io.h"


		uint8_t BufferRX[SIZE_BUFFER_RX];
__tiny 	uint8_t FrenteBufferRX;
__tiny 	uint8_t ColaBufferRX;

uint8_t BufferTX[SIZE_BUFFER_TX];
__tiny 	uint8_t FrenteBufferTX;
__tiny 	uint8_t ColaBufferTX;

__tiny uint8_t Size_DatosRX;

uint8_t DatosRX[8];
uint8_t IndiceRX;

#define CABECERA_RECEPCION 		0xBB
#define CABECERA_TRANSMISION 	0xBB


void InsertaBufferTX(uint8_t dato)
{
	BufferTX[FrenteBufferTX++]=dato;
	if (FrenteBufferTX>=SIZE_BUFFER_TX)
		FrenteBufferTX=0;
}

uint8_t ExtraeBufferRX(void)
{
	if (ColaBufferRX<(SIZE_BUFFER_RX-1))
		return BufferRX[ColaBufferRX++];
   	ColaBufferRX=0;
	return BufferRX[(SIZE_BUFFER_RX-1)];
}

void RecepcionX(void)
{
#if defined(COMPILAR_TEST_COMPROBADOR)&&!defined(COMPILAR_TEST_MANUAL)
	if(!f_EnComprobador)return;
	while (FrenteBufferRX!=ColaBufferRX)
	{
		DatosRX[IndiceRX++]=ExtraeBufferRX();

		if(DatosRX[0]!=CABECERA_RECEPCION)
		{
			IndiceRX=0;
		}

		if (IndiceRX>5)
		{
			crc=CRC_INICIAL;
			for (IndiceRX=0;IndiceRX<5;IndiceRX++)
			{
				CalculaCRC8(DatosRX[IndiceRX]);
			}
			if (crc==DatosRX[5])
			{
#if defined(COMPILAR_TEST_COMPROBADOR)&&!defined(COMPILAR_TEST_MANUAL)
				Comando=DatosRX[2];
				Parametro_1=DatosRX[3];
				Parametro_2=DatosRX[4];
				if(Comando==COMANDO_INI_TEST)f_Test=1;//si se recibe el comando de inicio de test se inicia el test
#endif
			}
			IndiceRX=0;
		}
	}
	//UART2_ITConfig(UART2_IT_RXNE,ENABLE);
#endif
}
void TransmisionX(void)
{
#if defined(COMPILAR_TEST_COMPROBADOR)&&!defined(COMPILAR_TEST_MANUAL)
		if(!f_EnComprobador)return;
		if ((FrenteBufferTX==ColaBufferTX) && (DatoEnvio>0))
		{
			crc=CRC_INICIAL;
			InsertaBufferTX(CABECERA_TRANSMISION);
			InsertaBufferTX(3);
			InsertaBufferTX(DatoEnvio);
			InsertaBufferTX(ParametroEnvio_1);
			InsertaBufferTX(ParametroEnvio_2);

			CalculaCRC8(CABECERA_TRANSMISION);
			CalculaCRC8(3);
			CalculaCRC8(DatoEnvio);
			CalculaCRC8(ParametroEnvio_1);
			CalculaCRC8(ParametroEnvio_2);
			InsertaBufferTX(crc);
			UART2_ITConfig(UART2_IT_TXE,ENABLE);
			DatoEnvio=0;

		}
#endif
}
//void TransmisionX(void)
//{
//	if ((USART1->CR2 & USART_CR2_TIEN)==0)//Esperar a que termine la transmisión anterior
//		if (ColaBufferTX1!=FrenteBufferTX1)
//			USART1->CR2|=USART_CR2_TIEN;
//}




