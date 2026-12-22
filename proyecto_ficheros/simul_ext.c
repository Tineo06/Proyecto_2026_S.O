#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cabeceras.h" //es como importarlo

#define LONGITUD_COMANDO 100

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps); // EXT_BYTE_MAPS *ext_bytemaps es el puntero a la estructura que contiene los bytemaps, vamos a hacer lo mismo que hicimos con LeeSUperbloque()
int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2);
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup);
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
              char *nombre);
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos);
/*EXT_ENTRADA_DIR *directorio	acceder a las entradas del directorio
EXT_BLQ_INODOS *inodos	ver el tamaño y los bloques de cada fichero
*/

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
              char *nombreantiguo, char *nombrenuevo);
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
             EXT_DATOS *memdatos, char *nombre);
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre, FILE *fich);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino, FILE *fich);
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich);
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich);
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich);

int main()
{
  char comando[LONGITUD_COMANDO];
  char orden[LONGITUD_COMANDO];
  char argumento1[LONGITUD_COMANDO];
  char argumento2[LONGITUD_COMANDO];
  // Quitamos los asteriscos porque necesitamos arrays de caracteres
  // para almacenar los comandos, no arrays de punteros a caracteres.

  int i, j;
  unsigned long int m;
  EXT_SIMPLE_SUPERBLOCK ext_superblock; // creacion delñ superbloque
  EXT_BYTE_MAPS ext_bytemaps;           // la estructura que nos da para rellenar los datos de la particion
  EXT_BLQ_INODOS ext_blq_inodos;
  EXT_ENTRADA_DIR directorio[MAX_FICHEROS]; // array de 20 estructuras
  EXT_DATOS memdatos[MAX_BLOQUES_DATOS];
  EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
  int entradadir;
  int grabardatos;
  FILE *fent;

  fent = fopen("particion.bin", "r+b");

  // Lectura del fichero completo de una sola vez
  if (fent == NULL)
  {                                      // si no encuentra el fichero
    printf("Error al abrir el fichero"); // imprime que no puede abrirlo
    return 1;                            // esto termina el programa
  }

  // fread(&datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent); (antes)
  if (fread(&datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent) != MAX_BLOQUES_PARTICION)
  {
    printf("Error al leer la particion\n");
    fclose(fent); // cierra el fichero abierto.
    return 1;
  }

  // lo que hacemos es comprobar si hemos leído menos bloques de los necesarios
  // esta funcion nos permite leer el contenido de un fichero
  /*&datosfich	Dónde guardamos los datos leídos.
  SIZE_BLOQUE	Tamaño de cada bloque (512 bytes).
  MAX_BLOQUES_PARTICION	Número de bloques que queremos leer (100).
  fent	Fichero del que leemos.
  */

  memcpy(&ext_superblock, (EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE); // rellena los datos del superbloque 0 de particion.bin a nuestra variable "superbloque"
  memcpy(&directorio, (EXT_ENTRADA_DIR *)&datosfich[3], sizeof(directorio));
  memcpy(&ext_bytemaps, (EXT_BYTE_MAPS *)&datosfich[1], SIZE_BLOQUE);             // copiamos el bloque 1 de la particioon a ext_bytemaps
  memcpy(&ext_blq_inodos, (EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);          // Copia los 512 bytes del bloque 2 de la partición donde están almacenados los 24 inodos.
  memcpy(&memdatos, (EXT_DATOS *)&datosfich[4], MAX_BLOQUES_DATOS * SIZE_BLOQUE); // Lo que hace es copiar los 96 bloques de datos empezando por el bloque 4 al array memdatos.

  // Buce de tratamiento de comandos
  for (;;)
  { // como un while true en java
    do
    {
      printf(">> ");
      fflush(stdout);                                      // usamos stdout para mostrar las >> antes de leer el comando del usuario
      if (fgets(comando, LONGITUD_COMANDO, stdin) == NULL) // hemos añadido una condicion nueva para cuando ocurra un error que el programa no intente procesar el comando
      {
        fclose(fent);
        return 1;
      }
    } while (ComprobarComando(comando, orden, argumento1, argumento2) != 0);
    // Comprobamos si el usuario quiere terminar el programa.
    if (strcmp(orden, "salir") == 0)
    {
      fclose(fent);
      return 0;
    }
    else if (strcmp(orden, "info") == 0) // Si el usuario escribe info vamos a mostrar los datos del superbloque llamando a la funcion que hemos creado antes
    {
      LeeSuperBloque(&ext_superblock); // se llama a la funcion pasandole com parametro la direccion de memoria del superbloque
    }

    else if (strcmp(orden, "bytemaps") == 0) // cuando escribaq bytemaps
    {
      Printbytemaps(&ext_bytemaps); // Se printea la funcion que hemos creado en este caso el mapa de bits
    }

    else if (strcmp(orden, "dir") == 0)
    {
      Directorio(directorio, &ext_blq_inodos);
    }
    else if (strcmp(orden, "rename") == 0)
    {
      //(antes)Renombrar(directorio, &ext_blq_inodos, argumento1, argumento2);
      if (Renombrar(directorio, &ext_blq_inodos, argumento1, argumento2) == 0)
      {
        Grabarinodosydirectorio(directorio, &ext_blq_inodos, fent);
        printf("Fichero renombrado correctamente\n");
      }
    }
    else if (strcmp(orden, "imprimir") == 0)
    {
      Imprimir(directorio, &ext_blq_inodos, memdatos, argumento1);
    }

    else if (strcmp(orden, "remove") == 0)
    {
      Borrar(directorio, &ext_blq_inodos,
             &ext_bytemaps, &ext_superblock,
             argumento1, fent);
    }

    else if (strcmp(orden, "copy") == 0)
    {
      Copiar(directorio, &ext_blq_inodos,
             &ext_bytemaps, &ext_superblock,
             memdatos, argumento1, argumento2, fent);
    }

    /*
    if (strcmp(orden, "dir") == 0)
    {
      Directorio(&directorio, &ext_blq_inodos);
      continue;
    }
    ...
        // Escritura de metadatos en comandos rename, remove, copy
        Grabarinodosydirectorio(&directorio, &ext_blq_inodos, fent);
    GrabarByteMaps(&ext_bytemaps, fent);
    GrabarSuperBloque(&ext_superblock, fent);
    if (grabardatos)
      GrabarDatos(&memdatos, fent);
    grabardatos = 0;
    // Si el comando es salir se habrán escrito todos los metadatos
    // faltan los datos y cerrar
    if (strcmp(orden, "salir") == 0)
    {
      GrabarDatos(&memdatos, fent);
      fclose(fent);
      return 0;
    }
      */
  }
}

int ComprobarComando(char *strcomando, char *orden, // hacemos el cuerpo de la funcion para compronar que no escriba cosas raras en el comando como dejarlo en blanco
                     char *argumento1, char *argumento2)
{
  // Separamos el comando en la orden y sus argumentos.
  char sobrante[LONGITUD_COMANDO];
  // Detectamos una cuarta palabra para rechazar argumentos sobrantes
  // por ejemplo "info" acepta, "info hola" rechaza
  int elementos = sscanf(strcomando, "%99s %99s %99s %99s",
                         orden, argumento1, argumento2, sobrante);

  // Comprobamos si el usuario ha introducido alguna palabra.
  if (elementos <= 0)
  {
    printf("Introduce un comando valido\n");
    return 1;
  }

  if (strcmp(orden, "info") != 0 &&     // tambien comprobamos que el comando que pone el usuario sea uno de los comandos permitidos
      strcmp(orden, "bytemaps") != 0 && // es lo mismo que poner en java orden.equals("bytemaps")
      strcmp(orden, "dir") != 0 &&
      strcmp(orden, "rename") != 0 &&
      strcmp(orden, "remove") != 0 &&
      strcmp(orden, "imprimir") != 0 &&
      strcmp(orden, "copy") != 0 &&
      strcmp(orden, "salir") != 0)
  {

    printf("Comando no valido\n");
    return 1;
  }

  // Comprobamos los comandos que no necesitan argumentos
  if (strcmp(orden, "info") == 0 ||
      strcmp(orden, "bytemaps") == 0 ||
      strcmp(orden, "dir") == 0 ||
      strcmp(orden, "salir") == 0)
  {

    if (elementos != 1)
    {
      printf("Este comando no necesita argumentos\n");
      return 1;
    }
  }

  // Comprobamos los comandos que necesitan un argumento.
  if (strcmp(orden, "remove") == 0 ||
      strcmp(orden, "imprimir") == 0)
  {

    if (elementos != 2)
    {
      printf("Este comando necesita un argumento\n"); // si ponemos remove HOLA.txt funciona, si ponemos remove no funciona
      return 1;
    }
  }
  // Comprobamos los comandos que necesitan dos argumentos.
  // si ponemos rename HOLA.txt NUEVO.txt funciona, si ponemos rename HOLA.txt no funciona
  if (strcmp(orden, "rename") == 0 ||
      strcmp(orden, "copy") == 0)
  {

    if (elementos != 3)
    {
      printf("Este comando necesita dos argumentos\n");
      return 1;
    }
  }

  return 0;
}

// Esta funcion si ponemos info nos mostrará la informacioón del superbloque que estaba creado al principio
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup) // Nos permite acceder a un campo de una estructura mediante un puntero. lo que hace lña funcion es recibir esa direccion del superbloque y accedemos a los datos
{
  // Mostramos los datos del superbloque accediendo a sus campos
  // mediante el puntero psup.
  printf("Bloque %u Bytes\n", psup->s_block_size); //%u Sirve para imprimir números enteros sin signo
  printf("Bloque %u Bytes\n", psup->s_block_size);
  printf("inodos particion = %u\n", psup->s_inodes_count);
  printf("inodos libres = %u\n", psup->s_free_inodes_count);
  printf("Bloques particion = %u\n", psup->s_blocks_count);
  printf("Bloques libres = %u\n", psup->s_free_blocks_count);
  printf("Primer bloque de datos = %u\n", psup->s_first_data_block);
}

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps) // funcion pra sacar el mapa de bytes
{
  printf("Inodos: ");

  for (int i = 0; i < MAX_INODOS; i++) // hacemos un for desde 0  hasta el numero maximo de inodos que es 23(24 inodos)
  {
    printf("%d ", ext_bytemaps->bmap_inodos[i]); // ext_bytemaps	es el puntero a nuestra estructura creada arriba y vamos a acceder (->) a bmap_inodos que es el array que tiene los inodos libres y ocupados
  } // si estan libres 0 y si estan ocupados 1

  printf("\n");

  printf("Bloques [0-25] :");

  for (int i = 0; i < 25; i++) // solo mostramos las 25 posiciones
  {
    printf("%d ", ext_bytemaps->bmap_bloques[i]); // hacemos lo mismo pro con los bloques
  }

  printf("\n");
}

void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos) // los dos parametros que se pide
{
  // Recorremos las 20 entradas del directorio.
  for (int i = 0; i < MAX_FICHEROS; i++)
  {
    if (directorio[i].dir_inodo != NULL_INODO && strcmp(directorio[i].dir_nfich, ".") != 0) // no queremos acceder a cosas que no haya nada, es decir u fichero tiene un inodo, por lo que compribamos que si tiene inodo habra fichero y podemos acceder
    {
      int numeroInodo = directorio[i].dir_inodo; // guardamos el numro de inodo en una variable

      // ahora solo vamos a acceder a los directorios que no sean el raiz con el (.)
      printf("%s ", directorio[i].dir_nfich);                              //%s pra mostrar cadenas de caracteres en este caso para imprimir el nombre del fichero
      printf("Tamaño: %u ", inodos->blq_inodos[numeroInodo].size_fichero); // y asi podemos acceder al tamaño del fichero / inodo
      printf("Inodo: %d ", numeroInodo);                                   // accedemos al campo que almacena su número de inodo. Aqui se muestra el numro de inodo que es
      printf("Bloques: ");

      for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) // recorremos los bloques de cada fichero
      {
        int numeroBloque = inodos->blq_inodos[numeroInodo].i_nbloque[j]; // accedemos al array que tiene los inodos y seleccionamos el inodo del fichero elegido y se accede al atributo que tiene el array de bloques de ese inodo-fichero y por ultimo seleccionamos una posicion del array "[j]"
        // aclaracion nuestra seria como en java int numeroBloque = inodos.blq_inodos[numeroInodo].i_nbloque[j];

        if (numeroBloque != NULL_BLOQUE) // hay que comprobar que no este vacio
        {
          printf("%d ", numeroBloque); // y se muestra solo los bloques asignados al fichero
        }
      }
      printf("\n");
    }
  }
}

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo)
{
  // no dejamos que se pueda renombrar el directorio raiz
  if (strcmp(nombreantiguo, ".") == 0)
  {
    printf("No se puede renombrar el directorio raiz\n");
    return 1;
  }

  // Buscamos la posicion del fichero que queremos renombrar
  int posicion = BuscaFich(directorio, inodos, nombreantiguo);

  // Comprobamos que el fichero original existe
  if (posicion == -1)
  {
    printf("ERROR: Fichero %s no encontrado\n", nombreantiguo);
    return 1;
  }

  // Comprobamos que el nuevo nombre esta disponible
  if (BuscaFich(directorio, inodos, nombrenuevo) != -1)
  {
    printf("ERROR: El fichero %s ya existe\n", nombrenuevo);
    return 1;
  }

  // Comprobamos que el nuevo nombre cabe en el directorio.
  if (strlen(nombrenuevo) >= LEN_NFICH)
  {
    printf("ERROR: El fichero %s tiene un nombre largo\n", nombrenuevo);
    return 1;
  }

  // Copiamos el nuevo nombre en la entrada del directorio.
  strcpy(directorio[posicion].dir_nfich, nombrenuevo);

  return 0;
}

int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre) // va a recorrer las 20 posiciones del directorio buscnado un fichero que coincida con el que escribamos
{
  for (int i = 0; i < MAX_FICHEROS; i++)
  {
    if (directorio[i].dir_inodo != NULL_INODO && strcmp(directorio[i].dir_nfich, nombre) == 0) // Comprobamos que el i-nodo esta ocupado y si el nombre coincide
    {
      return i; // nos devuelve la posicion del array
    }
  }
  return -1; // ponemos -1 oara que no sea una posicion valida en el array
}

void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, // la funcion nos va a servir para guardar los cambios (la información de los inodos y del directorio) que actualicemos en el propio disco, no que se reinciie al repetir el programa, como renombrar un fichro
                             EXT_BLQ_INODOS *inodos,
                             FILE *fich)
{
  // Nos situamos en el bloque 2 donde estan los inodos, con fseek nos metemos en el fichero
  fseek(fich, 2 * SIZE_BLOQUE, SEEK_SET);

  // Guardamos los inodos escribiendo
  fwrite(inodos, SIZE_BLOQUE, 1, fich); // con fwrite escribimos la info en el fichero

  // Nos situamos en el bloque 3 donde esta el directorio
  fseek(fich, 3 * SIZE_BLOQUE, SEEK_SET);

  // Guardamos las entradas del directorio
  fwrite(directorio, sizeof(EXT_ENTRADA_DIR), MAX_FICHEROS, fich);
}

void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich)
{
  // Nos situamos en el bloque 1, donde están los bytemaps
  fseek(fich, 1 * SIZE_BLOQUE, SEEK_SET);

  // Guardamos los mapas de bits
  fwrite(ext_bytemaps, SIZE_BLOQUE, 1, fich);
}

void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich)
{
  // Nos situamos en el bloque 0, donde está el superbloque
  fseek(fich, 0 * SIZE_BLOQUE, SEEK_SET);

  // Guardamos el superbloque
  fwrite(ext_superblock, SIZE_BLOQUE, 1, fich);
}

/*Necesita:
- El directorio para localizar el fichero
- Los inodos para conocer sus bloques
- Los datos para acceder al contenido
- El nombre para saber qué fichero queremos imprimir*/
int Imprimir(EXT_ENTRADA_DIR *directorio, // lo que va a hacer la funcion es que si ponemos "Imprimir nombrefichero" podamos ver el contenido del fichero
             EXT_BLQ_INODOS *inodos,
             EXT_DATOS *memdatos,
             char *nombre)
{

  int posicion = BuscaFich(directorio, inodos, nombre); // hacemos lo mismo que en buscarFichero para conseguir la posicion la posicion

  if (posicion == -1) // por is no existe
  {
    printf("ERROR: Fichero %s no encontrado\n", nombre);
    return 1;
  }

  int numeroInodo = directorio[posicion].dir_inodo; // ya una vez sabemos que existe tenemos que saber que inodo le corresponde

  int tamaño = inodos->blq_inodos[numeroInodo].size_fichero; // necesitamos el tamaño porque vamos a concatenar los bloques

  char texto[MAX_NUMS_BLOQUE_INODO * SIZE_BLOQUE + 1]; // creamnos el array texto para concatenar todo el contenido

  int bytesCopiados = 0; // sirve para ver cuantos bytes llevamos almacenados por ejemplo si el fichero tiene 600 primer bloque =  512 bytes Segundo bloque= 88 bytes

  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
  {
    int numeroBloque = inodos->blq_inodos[numeroInodo].i_nbloque[j]; // coger el num de bloque del fichero

    if (numeroBloque != NULL_BLOQUE)
    {
      int posicionDatos = numeroBloque - PRIM_BLOQUE_DATOS; // convertimos el numero del bloque fisico en una posición del array memdatos (restando 4)

      int bytesRestantes = tamaño - bytesCopiados; // para saber los bytes que nos quedan como hicimos con bytescopiados (es la cantidad que nos falta por copiar)

      int bytesCopiar;

      if (bytesRestantes < SIZE_BLOQUE) // si quedan mas de 512 es faLso por lo que entrariamos en el else
      {
        bytesCopiar = bytesRestantes;
      }
      else
      {
        bytesCopiar = SIZE_BLOQUE; // Copiamos un bloque completo
      }

      memcpy(                           // nempcy sirve para copiar una cantidad de bytes (en este caso los del fichero) de una zona de memoria a otra -> memcpy(destino, origen, cantidad);
          texto + bytesCopiados,        // copiamos texto (el array donde queremos juntar todo el contenido del fichero) y sumamos bytesCopiados para nmo empezar desde la posicion 0 para no copiar desde el principio sino desde lo que queda
          memdatos[posicionDatos].dato, // copiamos  desde aqui
          bytesCopiar);                 // y es la cantidaad que copiamos

      bytesCopiados += bytesCopiar; // actualizamos el contador
    }
  }

  texto[bytesCopiados] = '\0'; // es el caracter nulo que en c lo que hace es marcar el final de una cadena (aclaracion nuestra)
  printf("%s\n", texto);       // mostramos todo el contenido

  return 0;
}
/* no borramos solo el nombre del fichero, sino que tenemos que tm borrar los recursos del fichero,
eliminamos su entrada del directorio, liberamos su inodo, liberamos los bloques y
actualizamos los contadores*/
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre, FILE *fich)
{
  // No permitimos borrar el directorio raiz.
  if (strcmp(nombre, ".") == 0)
  {
    printf("ERROR: No se puede borrar el directorio raiz\n");
    return 1;
  }
  
  int posicion = BuscaFich(directorio, inodos, nombre); // HACEMOS LO DE TODAS LAS FUNCIONES  conseguir la posicion

  if (posicion == -1) // comprobar que sea valido
  {
    printf("ERROR: Fichero %s no encontrado\n", nombre);
    return 1;
  }

  int numeroInodo = directorio[posicion].dir_inodo; // numnero de inodo

  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) // recorremos los bloques
  {
    int numeroBloque = inodos->blq_inodos[numeroInodo].i_nbloque[j];

    if (numeroBloque != NULL_BLOQUE)
    {
      // Liberaremos recursos
      ext_bytemaps->bmap_bloques[numeroBloque] = 0; // liberamos los recursos que hemos dicho en este caso el numeor de bloque

      ext_superblock->s_free_blocks_count++; // actualizamos el superblopque añadiumos uni nuevo ya que hemos eliminado uno
    }
  }

  ext_bytemaps->bmap_inodos[numeroInodo] = 0; // liberamos el inodo
  ext_superblock->s_free_inodes_count++;      // actualizamos el superbloque

  inodos->blq_inodos[numeroInodo].size_fichero = 0; // ponemos el tamaño a 0 para liberar la informacion completa

  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) // recorremos todo el array seleccionamos cada posicion del inodo y lo ponemos null_bloque
  {
    inodos->blq_inodos[numeroInodo].i_nbloque[j] = NULL_BLOQUE;
  }

  directorio[posicion].dir_inodo = NULL_INODO; // la posiucion del directorio ya no esta ocupada

  strcpy(directorio[posicion].dir_nfich, ""); // eliminamos el nombre

  Grabarinodosydirectorio(directorio, inodos, fich);
  GrabarByteMaps(ext_bytemaps, fich);
  GrabarSuperBloque(ext_superblock, fich);

  printf("Fichero %s borrado correctamente\n", nombre);

  return 0;
}

int Copiar(EXT_ENTRADA_DIR *directorio,
           EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps,
           EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos,
           char *nombreorigen,
           char *nombredestino,
           FILE *fich)
{
  // No permitimos copiar el directorio raiz.
  if (strcmp(nombreorigen, ".") == 0)
  {
    printf("ERROR: No se puede copiar el directorio raiz\n");
    return 1;
  }

  // Buscamos la posicion del fichero que queremos copiar.
  int posicionOrigen = BuscaFich(directorio, inodos, nombreorigen);

  // Comprobamos que el fichero original existe.
  if (posicionOrigen == -1)
  {
    printf("ERROR: Fichero %s no encontrado\n", nombreorigen);
    return 1;
  }

  // Comprobamos que el nombre del fichero destino no exista.
  if (BuscaFich(directorio, inodos, nombredestino) != -1)
  {
    printf("ERROR: El fichero %s ya existe\n", nombredestino);
    return 1;
  }

  // Comprobamos que el nombre destino no sea demasiado largo.
  if (strlen(nombredestino) >= LEN_NFICH)
  {
    printf("ERROR: Nombre de fichero demasiado largo\n");
    return 1;
  }

  int posicionDestino = -1;

  // Buscamos la primera entrada libre del directorio.
  for (int i = 0; i < MAX_FICHEROS; i++)
  {
    if (directorio[i].dir_inodo == NULL_INODO)
    {
      posicionDestino = i;
      break;
    }
  }

  // Comprobamos que hay espacio en el directorio.
  if (posicionDestino == -1)
  {
    printf("ERROR: No hay entradas libres en el directorio\n");
    return 1;
  }

  int inodoDestino = -1;

  // Buscamos el primer inodo libre.
  for (int i = 0; i < MAX_INODOS; i++)
  {
    if (ext_bytemaps->bmap_inodos[i] == 0)
    {
      inodoDestino = i;
      break;
    }
  }

  // Comprobamos que hay algun inodo disponible.
  if (inodoDestino == -1)
  {
    printf("ERROR: No hay inodos libres\n");
    return 1;
  }

  // Obtenemos el inodo del fichero original.
  int inodoOrigen = directorio[posicionOrigen].dir_inodo;

  // Contamos cuantos bloques utiliza el fichero original
  // para saber cuantos bloques necesitamos para la copia.
  int bloquesNecesarios = 0;

  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
  {
    int numeroBloque = inodos->blq_inodos[inodoOrigen].i_nbloque[j];

    if (numeroBloque != NULL_BLOQUE)
    {
      bloquesNecesarios++;
    }
  }

  // Comprobamos que tenemos suficiente espacio.
  if (ext_superblock->s_free_blocks_count < bloquesNecesarios)
  {
    printf("ERROR: No hay suficientes bloques libres\n");
    return 1;
  }

  // Buscamos los bloques libres para el nuevo fichero.
  int bloquesDestino[MAX_NUMS_BLOQUE_INODO];
  int bloquesEncontrados = 0;

  for (int i = PRIM_BLOQUE_DATOS; i < MAX_BLOQUES_PARTICION; i++)
  {
    if (bloquesEncontrados == bloquesNecesarios)
    {
      break;
    }

    if (ext_bytemaps->bmap_bloques[i] == 0)
    {
      bloquesDestino[bloquesEncontrados] = i;
      bloquesEncontrados++;
    }
  }

  // Comprobamos que hemos encontrado todos los bloques necesarios.
  if (bloquesEncontrados < bloquesNecesarios)
  {
    printf("ERROR: No se han encontrado suficientes bloques libres\n");
    return 1;
  }

  // Copiamos el contenido de los bloques originales
  // a los nuevos bloques de datos.
  int indiceDestino = 0;

  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
  {
    int bloqueOrigen = inodos->blq_inodos[inodoOrigen].i_nbloque[j];

    if (bloqueOrigen != NULL_BLOQUE)
    {
      int bloqueDestino = bloquesDestino[indiceDestino];

      memcpy(memdatos[bloqueDestino - PRIM_BLOQUE_DATOS].dato,
             memdatos[bloqueOrigen - PRIM_BLOQUE_DATOS].dato,
             SIZE_BLOQUE);

      indiceDestino++;
    }
  }

  // Asignamos al nuevo inodo el tamaño del fichero original.
  inodos->blq_inodos[inodoDestino].size_fichero =
      inodos->blq_inodos[inodoOrigen].size_fichero;

  // Asignamos los bloques al nuevo inodo.
  for (int j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
  {
    if (j < bloquesNecesarios)
    {
      inodos->blq_inodos[inodoDestino].i_nbloque[j] =
          bloquesDestino[j];
    }
    else
    {
      inodos->blq_inodos[inodoDestino].i_nbloque[j] =
          NULL_BLOQUE;
    }
  }

  // Creamos la nueva entrada del directorio.
  strcpy(directorio[posicionDestino].dir_nfich, nombredestino);
  directorio[posicionDestino].dir_inodo = inodoDestino;

  // Marcamos el nuevo inodo como ocupado.
  ext_bytemaps->bmap_inodos[inodoDestino] = 1;

  // Marcamos los nuevos bloques como ocupados.
  for (int j = 0; j < bloquesNecesarios; j++)
  {
    int numeroBloque = bloquesDestino[j];

    ext_bytemaps->bmap_bloques[numeroBloque] = 1;
  }

  // Actualizamos los contadores del superbloque.
  ext_superblock->s_free_inodes_count--;
  ext_superblock->s_free_blocks_count -= bloquesNecesarios;

  // Guardamos los cambios en la particion.
  GrabarDatos(memdatos, fich);
  Grabarinodosydirectorio(directorio, inodos, fich);
  GrabarByteMaps(ext_bytemaps, fich);
  GrabarSuperBloque(ext_superblock, fich);

  fflush(fich);

  printf("Fichero %s copiado correctamente a %s\n",
         nombreorigen, nombredestino);

  return 0;
}

void GrabarDatos(EXT_DATOS *memdatos, FILE *fich)
{
  // Nos situamos en el primer bloque de datos.
  fseek(fich, PRIM_BLOQUE_DATOS * SIZE_BLOQUE, SEEK_SET);

  // Guardamos todos los bloques de datos.
  fwrite(memdatos, SIZE_BLOQUE, MAX_BLOQUES_DATOS, fich);
}