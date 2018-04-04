// Fichero:          AESKeys.c
// Compilador:       Freescale Codewarrior
// Tamaño de salida: 32
// Creado:           Thu Oct 22 16:54:19 2015

//
// Description:      Este fichero es creado con la herramienta 'create' y debe
//                   ser incluido en el proyecto del bootloader.
//                   Contiene una tabla de claves AES para descrifrar el fichero
//                   cifrado usando la misma configuracion.
//
// Claves usadas:    Clave 1 = 03DDCBD5993FAFEA3B0FAE5E58EDDE57B0F1
//                   Clave 2 = 4576D28CEE8C5C8A19
//                   Clave 3 = 50E2E3062080F4E689
//==============================================================================


const unsigned char kTable[32] = 
{
	0x03, 0xbb, 0x2f, 0xac, 0x93, 0xf5, 0xfa, 0x1d,
	0x0f, 0x5c, 0x79, 0xc7, 0xdd, 0xca, 0xec, 0x78,

	0x45, 0xed, 0x4a, 0x67, 0xe8, 0x8b, 0x22, 0x0c,

	0x50, 0xc5, 0x8c, 0x31, 0x08, 0x1e, 0x39, 0x44,
};
