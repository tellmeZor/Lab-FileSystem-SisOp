#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdbool.h>
#define MAX_NUMBER_OF_DIR 255
#define MAX_NUMBER_OF_FILES 255
#define MAX_BYTES_PER_FILE 255
#define MAX_BYTES_PER_DIR 255
#define DIRECTORIO_BASE "/"


typedef struct {
	char content[MAX_BYTES_PER_FILE]; /* bytes contained on the file */
	uint8_t st_size; /* total size, in bytes */
	ino_t st_ino; /* inode number */
	mode_t st_mode; /* protection */
	nlink_t st_nlink; /* number of hard links */
	// uid_t st_uid; /* user ID of owner */
	time_t st_atime; /* time of last access */
	time_t st_mtime; /* time of last modification */
	char filename[MAX_BYTES_PER_FILE];
} file_t;

typedef struct dir {
	file_t childs[MAX_NUMBER_OF_FILES]; // Maxima cantidad de archivos que puede tener un directprio
	int cantidad_de_archivos;
	char dirname[MAX_BYTES_PER_DIR];
} dir_t;

typedef struct dir_block{
	dir_t directorio[MAX_NUMBER_OF_DIR];
	int cant_directorios;
}dir_block_t;

//busca un directorio en el path
dir_t* buscar_directorio(const char* path);

// busca un archivo que este en ese path
file_t* buscar_archivo(const char* path);

//Devuelve el directorio segun el indice
dir_t* get_dir(int index);

//busca la posicion del directorio 
int find_index_dir(const char* path);

//persistencia en el disco, guarda en el archivo todos los directorios y sus files.
int guardar_archivo(char *filedisk);

//persistencia en el disco, abre el archivo y escribe los directorios guardados.
void abrir_archivo(char *filedisk);

//crea un directorio vacio
int crear_directorio(const char *path);

// elimina el archivo en el directorio que se encuentra
int borrar_archivo(dir_t* dir,const char* path);

//setea el tiempo de ultimo acceso y ultima mmodificacion a la hora de crear el archivo
int configurar_tiempo_archivo(file_t* archivo,const struct timespec tv[2]);

//crea un archivo vacio en el directorio
int crear_archivo(const char* path,mode_t mode);

//escribe en un archivo
int escritura(file_t* archivo,off_t offset,size_t size,const char *buffer);

//lee un archivo
int lectura(file_t* archivo,off_t offset,size_t size,void *buffer);

//lee un directorio
int lectura_directorio(dir_t* dir,void *buffer,fuse_fill_dir_t filler);

//setea los stats del archivo
int obtener_atributo_archivo(file_t* archivo,struct stat *st);

//elimina el directorio
int remover_directorio(int index);

//maneja el tamaño del archivo
int truncate(file_t* file,off_t offset);

#endif  // FISOPFS_AUX_H