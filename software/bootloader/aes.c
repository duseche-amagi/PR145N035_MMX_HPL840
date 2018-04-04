#include "compiler.h"
#include "micro.h"
#include "aes.h"
#include "loader.h"

#if KEY_COUNT > 0

#include "AESkeys.c"

#define BPOLY 0x1b //!< Lower 8 bits of (x^8+x^4+x^3+x+1), ie. (x^4+x^3+x+1).
#define BLOCKSIZE 16 //!< Block size in number of bytes.

#if KEY_COUNT ==1
	#define KEYBITS 128 //!< Use AES128.
#elif KEY_COUNT ==2
	#define KEYBITS 192 //!< Use AES196.
#elif KEY_COUNT ==3
	#define KEYBITS 256 //!< Use AES256.
#else
	#error Use 1, 2 or 3 keys!
#endif

#if KEYBITS ==128
	#define ROUNDS 10 //!< Number of rounds.
	#define KEYLENGTH 16 //!< Key length in number of bytes.
#elif KEYBITS ==192
	#define ROUNDS 12 //!< Number of rounds.
	#define KEYLENGTH 24 //!< // Key length in number of bytes.
#elif KEYBITS ==256
	#define ROUNDS 14 //!< Number of rounds.
	#define KEYLENGTH 32 //!< Key length in number of bytes.
#else
	#error Key must be 128, 192 or 256 bits!
#endif

#define EXPANDED_KEY_SIZE (BLOCKSIZE * (ROUNDS+1)) //!< 176, 208 or 240 bytes.



uint8 block1[ 256 ]; //!< Workspace 1. Primero se usa para calcular powTbl, de él se calcula sBox y por último almacena expandedKey que se usa para descifrar
uint8 block2[ 256 ]; //!< Workspace 2. Primero se usa para calcular logTbl, de él se calcula sBox y por último almacena sBoxInv	   que se usa para descifrar

uint8 * powTbl		@"MY_ZEROPAGE";//!< Final location of exponentiation lookup table.
uint8 * logTbl	 	@"MY_ZEROPAGE";//!< Final location of logarithm lookup table.
uint8 * sBox 		@"MY_ZEROPAGE";//!< Final location of s-box.
uint8 * sBoxInv 	@"MY_ZEROPAGE";//!< Final location of inverse s-box.
uint8 * expandedKey	@"MY_ZEROPAGE";//!< Final location of expanded key.



void CalcPowLog(uint8 *powTbl,uint8 *logTbl)
{
	uint8 i=0;
	uint8 t=1;
	//perro=11;
	do
	{// Use 0x03 as root for exponentiation and logarithms.
		powTbl[i]=t;
		logTbl[t]=i;
		i++;
		// Muliply t by 3 in GF(2^8).
		t^=(t<<1)^(t & 0x80?BPOLY:0);
	}while(t!=1); // Cyclic properties ensure that i < 255.
	powTbl[255]=powTbl[0]; // 255='-0', 254=-1, etc.
}



void CalcSBox(uint8 * sBox)
{
	uint8 i,rot;
	uint8 temp;
	uint8 result;

	//perro=12;
	// Fill all entries of sBox[].
	i=0;
	do 
	{
		// Inverse in GF(2^8).
		if(i > 0) 	temp=powTbl[255-logTbl[i]];
		else 		temp=0;

		// Affine transformation in GF(2).
		result=temp^0x63; // Start with adding a vector in GF(2).
		for(rot=0; rot < 4; rot++) 
		{// Rotate left.
			temp=(temp<<1) | (temp>>7);
			// Add rotated uint8 in GF(2).
			result^=temp;
		}
		// Put result in table.
        sBox[i]=result;
	}while(++i!=0);
}	



void CalcSBoxInv(uint8 * sBox, uint8 * sBoxInv)
{
	uint8 i;
	uint8 j;
	i=j=0;
	//perro=13;
	// Iterate through all elements in sBoxInv using  i.
	do {
		WatchDog();
		// Search through sBox using j.
		do {
			// Check if current j is the inverse of current i.
			if(sBox[j] ==i) {
				// If so, set sBoxInc and indicate search finished.
				sBoxInv[i]=j;
				j=255;
			}
		}while(++j!=0);
	}while(++i!=0);
}



void CycleLeft(uint8 * row)
{	// Cycle 4 bytes in an array left once.
	uint8 temp;
	//perro=14;
	temp=row[0];
	row[0]=row[1];
	row[1]=row[2];
	row[2]=row[3];
	row[3]=temp;
}



void InvMixColumn(uint8 * column)
{
	uint8 r0, r1, r2, r3;

	//perro=15;
	r0=column[1]^column[2]^column[3];
	r1=column[0]^column[2]^column[3];
	r2=column[0]^column[1]^column[3];
	r3=column[0]^column[1]^column[2];

 	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
 	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
   	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
   	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);

	r0^=column[0]^column[1];
	r1^=column[1]^column[2];
	r2^=column[2]^column[3];
	r3^=column[0]^column[3];

   	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
   	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
   	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
   	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);

	r0^=column[0]^column[2];
	r1^=column[1]^column[3];
	r2^=column[0]^column[2];
	r3^=column[1]^column[3];

   	column[0]=(column[0]<<1)^(column[0] & 0x80?BPOLY:0);
   	column[1]=(column[1]<<1)^(column[1] & 0x80?BPOLY:0);
   	column[2]=(column[2]<<1)^(column[2] & 0x80?BPOLY:0);
   	column[3]=(column[3]<<1)^(column[3] & 0x80?BPOLY:0);

	column[0]^=column[1]^column[2]^column[3];
	r0^=column[0];
	r1^=column[0];
	r2^=column[0];
	r3^=column[0];

	column[0]=r0;
	column[1]=r1;
	column[2]=r2;
	column[3]=r3;
}



void SubBytes(uint8 * bytes, uint8 count)
{
	//perro=16;
	do {
		*bytes=sBox[*bytes]; // Substitute every byte in state.
		bytes++;
	}while(--count);
}



void InvSubBytesAndXOR(uint8 * bytes, uint8 * key, uint8 count)
{
	//perro=17;
	do {
//		*bytes=sBoxInv[*bytes]^*key; // Inverse substitute every byte in state and add key.
		*bytes=block2[*bytes]^*key; // Use block2 directly. Increases speed.
		bytes++;
		key++;
	}while(--count);
}



void InvShiftRows(uint8 * state)
{
	uint8 temp;

	// Note: State is arranged column by column.
	//perro=18;

	// Cycle second row right one time.
	temp=state[1+3*4];
	state[1+3*4]=state[1+2*4];
	state[1+2*4]=state[1+1*4];
	state[1+1*4]=state[1+0*4];
	state[1+0*4]=temp;

	// Cycle third row right two times.
	temp=state[2+0*4];
	state[2+0*4]=state[2+2*4];
	state[2+2*4]=temp;
	temp=state[2+1*4];
	state[2+1*4]=state[2+3*4];
	state[2+3*4]=temp;

	// Cycle fourth row right three times, ie. left once.
	temp=state[3+0*4];
	state[3+0*4]=state[3+1*4];
	state[3+1*4]=state[3+2*4];
	state[3+2*4]=state[3+3*4];
	state[3+3*4]=temp;
}



void InvMixColumns(uint8 * state)
{
	//perro=19;
	InvMixColumn(state+0*4);
	InvMixColumn(state+1*4);
	InvMixColumn(state+2*4);
	InvMixColumn(state+3*4);
}



void XORBytes(uint8 * bytes1, uint8 * bytes2, uint8 count)
{
	//perro=20;
	do {
		*bytes1^=*bytes2; // Add in GF(2), ie. XOR.
		bytes1++;
		bytes2++;
	}while(--count);
}



//void CopyBytes(uint8 * to, uint8 * from, uint8 count)
//{
//	do {
//		*to=*from;
//		to++;
//		from++;
//	}while(--count);
//}



void KeyExpansion(uint8 * expandedKey)
{
	uint8 temp[4];
	uint8 i;
	uint8 Rcon[4];
	unsigned char BOOTFLASH * key;
	//perro=21;
	Rcon[0]=0x01;
	Rcon[1]=0x00;
	Rcon[2]=0x00;
	Rcon[3]=0x00; // Round constant.
	key=kTable;

	// Copy key to start of expanded key.
	i=KEYLENGTH;
	do {
		*expandedKey=*key;
		expandedKey++;
		key++;
	}while(--i);

	//Prepare last 4 bytes of key in temp.
	expandedKey -=4;
	temp[0]=*(expandedKey++);
	temp[1]=*(expandedKey++);
	temp[2]=*(expandedKey++);
	temp[3]=*(expandedKey++);

	// Expand key.
	i=KEYLENGTH;
	while(i < BLOCKSIZE*(ROUNDS+1)) {
		// Are we at the start of a multiple of the key size?
		if((i % KEYLENGTH) ==0) {
			CycleLeft(temp); // Cycle left once.
			SubBytes(temp, 4); // Substitute each byte.
			XORBytes(temp, Rcon, 4); // Add constant in GF(2).
			*Rcon=(*Rcon<<1)^(*Rcon & 0x80?BPOLY:0);
		}

		// Keysize larger than 24 bytes, ie. larger that 192 bits?
		#if KEYLENGTH > 24
		// Are we right past a block size?
		else if((i % KEYLENGTH) ==BLOCKSIZE) {
			SubBytes(temp, 4); // Substitute each byte.
		}
		#endif

		// Add bytes in GF(2) one KEYLENGTH away.
		XORBytes(temp, expandedKey-KEYLENGTH, 4);

		// Copy result to current 4 bytes.
		*(expandedKey++)=temp[0];
		*(expandedKey++)=temp[1];
		*(expandedKey++)=temp[2];
		*(expandedKey++)=temp[3];

		i +=4; // Next 4 bytes.
	}	
}



void InvCipher(uint8 * block, uint8 * expandedKey)
{
	uint8 round=ROUNDS-1;
	//perro=22;
	expandedKey +=BLOCKSIZE * ROUNDS;

	XORBytes(block, expandedKey, 16);
	expandedKey -=BLOCKSIZE;

	do {
		InvShiftRows(block);
		InvSubBytesAndXOR(block, expandedKey, 16);
		expandedKey -=BLOCKSIZE;
		InvMixColumns(block);
	}while(--round);

	InvShiftRows(block);
	InvSubBytesAndXOR(block, expandedKey, 16);
}



void aesInit(unsigned char * tempbuf)
{
	//perro=23;
WatchDog();
	powTbl=block1;
	logTbl=block2;
	CalcPowLog(powTbl,logTbl);
WatchDog();
	sBox=tempbuf;
	CalcSBox(sBox);
WatchDog();
	expandedKey=block1;
	KeyExpansion(expandedKey);
WatchDog();	
	sBoxInv=block2; // Must be block2.
	CalcSBoxInv(sBox, sBoxInv);
WatchDog();
}	



void aesDecrypt(unsigned char * buffer,unsigned char * chainBlock)
{
#ifdef COMPILAR_AES
	uint8 temp[BLOCKSIZE];

	//perro=24;
WatchDog();
	CopyBytes(temp,buffer,BLOCKSIZE);
WatchDog();
	InvCipher(buffer,expandedKey);
WatchDog();
	XORBytes(buffer,chainBlock,BLOCKSIZE);
WatchDog();
	CopyBytes(chainBlock,temp,BLOCKSIZE);
WatchDog();
#else
	uint8 c;
	for(c=0;c<16;c++)
		buffer[c]-=c;
#endif
}
#endif
