#define SIZE_BUFFER_RX	32
#define SIZE_BUFFER_TX	32


extern 			uint8_t BufferRX[SIZE_BUFFER_RX];
extern __tiny	uint8_t FrenteBufferRX;
extern __tiny	uint8_t ColaBufferRX;

extern 			uint8_t BufferTX[SIZE_BUFFER_TX];
extern __tiny 	uint8_t FrenteBufferTX;
extern __tiny 	uint8_t ColaBufferTX;

extern uint8_t ExtraeBufferRX(void);
extern void InsertaBufferTX(uint8_t dato);

extern void TransmisionX(void);
extern void RecepcionX(void);

//extern void TransmisionX(void);