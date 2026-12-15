//cabeceras lo que tiene son las constantes y las definiciones de las estructuras de datos

#define SIZE_BLOQUE 512  //Bytes que ocupa cada bloque.
#define MAX_INODOS 24 //Número máximo de inodos.
#define MAX_FICHEROS 20  //Número de entradas del directorio.
#define MAX_BLOQUES_DATOS 96 //Bloques destinados a datos.
#define PRIM_BLOQUE_DATOS 4 //numero del primer bloque de datos.
#define MAX_BLOQUES_PARTICION MAX_BLOQUES_DATOS+PRIM_BLOQUE_DATOS //Número total de bloques.
  //superbloque + bytemap inodos y bytemap bloques + inodos + directorio
#define MAX_NUMS_BLOQUE_INODO 7 //Bloques que puede referenciar un inodo.
#define LEN_NFICH 17 //Espacio reservado para el nombre de un fichero.
#define NULL_INODO 0xFFFF //Identificador de inodo no asignado.
#define NULL_BLOQUE 0xFFFF //Identificador de bloque no asignado.

/* Estructura del superbloque */ //en java seria como una clase con sus variables en este caso al ser c se utiliza struct
typedef struct {
  unsigned int s_inodes_count;          /* inodos de la partición */
  unsigned int s_blocks_count;          /* bloques de la partición */
  unsigned int s_free_blocks_count;     /* bloques libres */
  unsigned int s_free_inodes_count;     /* inodos libres */
  unsigned int s_first_data_block;      /* primer bloque de datos */
  unsigned int s_block_size;        /* tamaño del bloque en bytes */
  unsigned char s_relleno[SIZE_BLOQUE-6*sizeof(unsigned int)]; /* relleno a 0's*/
} EXT_SIMPLE_SUPERBLOCK;

/* Bytemaps, caben en un bloque */
typedef struct {
  unsigned char bmap_bloques[MAX_BLOQUES_PARTICION]; //es el Array de 100 elementos
  unsigned char bmap_inodos[MAX_INODOS];  /* inodos 0 y 1 reservados, inodo 2 directorio */  //Array de 24 elementos.
  unsigned char bmap_relleno[SIZE_BLOQUE-(MAX_BLOQUES_PARTICION+MAX_INODOS)*sizeof(char)];  //	Relleno para completar los 512 bytes del bloque.
} EXT_BYTE_MAPS;

/* inodo */
typedef struct {
  unsigned int size_fichero; //representa elk tamaño del inodo
  unsigned short int i_nbloque[MAX_NUMS_BLOQUE_INODO]; //y sus bloques asignados
} EXT_SIMPLE_INODE;

/* Lista de inodos, caben en un bloque */
typedef struct {
  EXT_SIMPLE_INODE blq_inodos[MAX_INODOS]; //el array con los 24 inodos
  unsigned char blq_relleno[SIZE_BLOQUE-MAX_INODOS*sizeof(EXT_SIMPLE_INODE)];
} EXT_BLQ_INODOS;

/* Entrada individual del directorio */
typedef struct { //cada entrada va a almacenar el nombre del fichro y su numero de inodo
  char dir_nfich[LEN_NFICH];
  unsigned short int dir_inodo;
} EXT_ENTRADA_DIR;

/* Bloque de datos */
typedef struct{  //Cada elemento contiene un array de 512 bytes.
  unsigned char dato[SIZE_BLOQUE]; 	
} EXT_DATOS;