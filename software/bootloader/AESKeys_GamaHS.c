// Fichero:          AESKeys_GamaHS.c
// Compilador:       Freescale Codewarrior
// Tamaño de salida: 32
// Creado:           Tue Mar 18 08:40:48 2014

//
// Description:      Este fichero es creado con la herramienta 'create' y debe
//                   ser incluido en el proyecto del bootloader.
//                   Contiene una tabla de claves AES para descrifrar el fichero
//                   cifrado usando la misma configuracion.
//
// Claves usadas:    Clave 1 = 1B808F85D188D00FDBF0CA34C0855D34541A
//                   Clave 2 = B1915308C23506727C
//                   Clave 3 = 2BCCEB324F3A336F41
//==============================================================================


const unsigned char kTable[32] = 
{
	0x1b, 0x01, 0x3e, 0x2e, 0x18, 0x1a, 0x03, 0xed,
	0xf0, 0x94, 0xd3, 0x04, 0x55, 0xa6, 0x15, 0x0d,

	0xb1, 0x22, 0x4c, 0x46, 0x23, 0xa0, 0x9c, 0x3e,

	0x2b, 0x99, 0xac, 0x92, 0xf3, 0x46, 0xdb, 0xa0,
};
