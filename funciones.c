#define FUSE_USE_VERSION 30


#include <fuse.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include "funciones.h"

// Variable Global

dir_block_t directorios;

// Funciones extras

dir_t* get_dir(int index){
	if(index<0){
		return &directorios.directorio[0];
	}
	return &directorios.directorio[index];
}

int find_index_file(const char* path, dir_t directorio){
	
	int i = 0;
	while(i < directorio.cantidad_de_archivos && i <MAX_NUMBER_OF_FILES){		
		if (strcmp(path,directorio.childs[i].filename) == 0){
			return i;
		}
		i ++;
	}
	return -1; 
}
int find_index_dir(const char* path){

	if (strcmp(path,directorios.directorio[0].dirname) == 0){
		return 0;
	}
	int i = 1;
	while(i < directorios.cant_directorios && i <MAX_NUMBER_OF_DIR){
		if (strcmp(path+1,directorios.directorio[i].dirname) == 0){
			return i;
		}
		i ++;
	}
	return -1; 
}

char* extraer_segmento(const char* path,bool directorio) {
    if (path == NULL) return NULL;

    char* primera_barra = strchr(path,'/');
    if (primera_barra == NULL) return NULL;
	
    // Buscar la segunda barra después de la primera
    char* segunda_barra = strchr(primera_barra + 1, '/');

    if ((segunda_barra == NULL)&&(directorio)) {

		size_t len =strlen(primera_barra);
		char* resultado = malloc(len+1);  // +1 para '\0'
		if (!resultado) {
    		return NULL;
		}
		resultado[0] = primera_barra[0]; 
		resultado[1] = '\0';  

        return resultado;
    } else if((segunda_barra == NULL)&& !directorio) {
        return primera_barra+1;
    } else if((segunda_barra != NULL)&& directorio){
		size_t len = segunda_barra - primera_barra;
		char* resultado = malloc(len + 1);  
        if (!resultado) return NULL;       
        strncpy(resultado, primera_barra, len);
        resultado[len] = '\0';             
        return resultado;                
	}else if((segunda_barra != NULL)&& !directorio){
		char* despues = segunda_barra + 1;
    	return despues;	
	}


    return NULL;
}

dir_t* buscar_directorio(const char* path){

	char* nombre_directorio = extraer_segmento(path,true);
	if (nombre_directorio == NULL){
		return NULL;
	}
	int index_dir = find_index_dir(nombre_directorio);
	if(index_dir<0){
		free(nombre_directorio);
		return NULL;
	}
	dir_t* dir = &(directorios.directorio[index_dir]);
	if(!dir){
		free(nombre_directorio);
		return NULL;
	}
	free(nombre_directorio);
	return dir;

}

file_t* buscar_archivo(const char* path){

	
	dir_t* dir = buscar_directorio(path);
	
	const char* nombre_archivo = extraer_segmento(path,false);
	if (nombre_archivo == NULL){
		return NULL;
	}
	int index_file = find_index_file(nombre_archivo,*dir);
	if(index_file < 0){
		return NULL;
	}
	file_t* archivo = &(dir->childs[index_file]);
	if(!archivo){
		return NULL;
	}

	return archivo;


}



int guardar_archivo(char *filedisk){

	int fd_archivo_persistencia = open(filedisk, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd_archivo_persistencia >= 0) {
		ssize_t bytes_escritos = write(fd_archivo_persistencia, &directorios, sizeof(dir_block_t));

		if (bytes_escritos == -1) {
		    perror("Error al escribir en el archivo de persistencia");
			close(fd_archivo_persistencia);

		    return -EIO;
		}

		if (bytes_escritos != sizeof(dir_block_t)) {
		    fprintf(stderr, "Error: no se escribió la cantidad esperada de bytes\n");
			close(fd_archivo_persistencia);
		    return -EIO;
		}
		close(fd_archivo_persistencia);
		return 0;
	}
	return -ENFILE;
}
void abrir_archivo(char *filedisk){

	int fd = open(filedisk, O_RDONLY);
	if (fd >= 0) {
    	ssize_t bytes_leidos = read(fd, &directorios, sizeof(dir_block_t));
    	if (bytes_leidos != sizeof(dir_block_t)) {
			fprintf(stderr,
		        "[debug] init_filesystem - error: %s\n",
		        strerror(errno));
			close(fd);
			return;
		}
    	close(fd);
	} else {

    	memset(&directorios, 0, sizeof(dir_block_t));

		strcpy(directorios.directorio[0].dirname, DIRECTORIO_BASE);  // nombre del directorio raíz
    	directorios.directorio[0].cantidad_de_archivos = 0;
    	directorios.cant_directorios = 1;

		return ;
	}

}


int crear_directorio(const char* path){

	const char* nombre = path +1;
	if (directorios.cant_directorios >= MAX_NUMBER_OF_DIR) {
		return -ENOSPC; // No hay espacio
	}
	//verificar que no se haga un directorio dentro de otro
	int barra_count = 0;
    for (int i = 0; path[i]; i++) {
        if (path[i] == '/') barra_count++;
    }
	if(barra_count !=1){
		return -EPERM;
	}
	// Verificar si ya existe un directorio con ese nombre
	for (int i = 0; i < directorios.cant_directorios; i++) {
		if (strcmp(directorios.directorio[i].dirname, nombre) == 0) {
			fprintf(stderr, "[error] El directorio '%s' ya existe.\n", nombre);
			return -EEXIST;
		}
	}
	dir_t *nuevo_directorio = &(directorios.directorio[directorios.cant_directorios]);
	const char *nombre_directorio = nombre;
   
	strncpy(nuevo_directorio->dirname, nombre_directorio, MAX_BYTES_PER_DIR - 1);
    nuevo_directorio->dirname[MAX_BYTES_PER_DIR - 1] = '\0';  // asegurar terminación nula para que funcione el strcpy o las otras
	nuevo_directorio->cantidad_de_archivos=0;
	//vacia los archivos en caso de q haga falta
	memset(nuevo_directorio->childs, 0, sizeof(nuevo_directorio->childs));

	directorios.cant_directorios++;
	return 0;
}

int borrar_archivo(dir_t* dir,const char* path){
	const char* nombre_archivo = extraer_segmento(path,false);
	int index_file = find_index_file(nombre_archivo,*dir);
	if(index_file<0){
		return -ENOENT;
	}
	for (int i = index_file; i < dir->cantidad_de_archivos - 1; i++) {
        dir->childs[i] =  dir->childs[i + 1];
    }

	//limpia el ultimo archivo por las dudas
    memset(&(dir->childs[ dir->cantidad_de_archivos - 1]), 0, sizeof(file_t));

    dir->cantidad_de_archivos--;

	return 0;
}

int configurar_tiempo_archivo(file_t* archivo,const struct timespec tv[2]){

	if(!archivo){
		return -ENOENT;
	}
	archivo->st_atime = tv[0].tv_sec;
    archivo->st_mtime = tv[1].tv_sec;

	return 0;
}

int crear_archivo(const char* path,mode_t mode){



	dir_t *dir = buscar_directorio(path);
	if (dir == NULL) {
    	return -ENOENT;  // o el código de error que corresponda
	}
	if (dir->cantidad_de_archivos >= MAX_NUMBER_OF_FILES) {
		return -ENOSPC;  // sin espacio para más archivos
	}
	const char* nombre_archivo = extraer_segmento(path,false);
	if (nombre_archivo == NULL){
		return -ENFILE;
	}
	for(int i =0;i<dir->cantidad_de_archivos;i++){
		if(strcmp(nombre_archivo,dir->childs[i].filename)==0){
		fprintf(stderr, "[error] El archivo '%s' ya existe.\n", nombre_archivo);
			return -EEXIST;
		}
	}

	file_t *nuevo_archivo = &(dir->childs[dir->cantidad_de_archivos]);
	
	strncpy(nuevo_archivo->filename, nombre_archivo, MAX_BYTES_PER_FILE - 1);
    nuevo_archivo->filename[MAX_BYTES_PER_FILE - 1] = '\0';  // asegurar terminación nula

    nuevo_archivo->st_mode = mode;
    nuevo_archivo->st_nlink = 1;
    nuevo_archivo->st_size = 0;
    nuevo_archivo->st_atime = time(NULL);
    nuevo_archivo->st_mtime = time(NULL);

    memset(nuevo_archivo->content, 0, MAX_BYTES_PER_FILE);
	
	dir->cantidad_de_archivos++;

	return 0;
}
int escritura(file_t* archivo,off_t offset,size_t size,const char *buffer){

	if(!archivo){
		return -ENOENT;
	}
	
    if (offset >= MAX_BYTES_PER_FILE) {
        return -EFBIG;  // archivo demasiado grande
    }
    if (offset + size > MAX_BYTES_PER_FILE) {
        size = MAX_BYTES_PER_FILE - offset;
        if (size <= 0) {
            return -EIO;
        }
    }

    memcpy(archivo->content + offset, buffer, size);

    // Actualizar tamaño del archivo sólo si escribiste más allá del tamaño actual
    if (offset + size > archivo->st_size) {
        archivo->st_size = offset + size;
    }

    archivo->st_atime = time(NULL);
    archivo->st_mtime = time(NULL);

    return size;
}

int lectura(file_t* archivo,off_t offset,size_t size,void *buffer){

	if(!archivo){
		return -ENOENT;
	}

    if (offset >= archivo->st_size) {
        return 0;  // Nada para leer
    }

    if (offset + size > archivo->st_size)
        size = archivo->st_size - offset;

    size = size > 0 ? size : 0;

    memcpy(buffer, archivo->content + offset, size);

    // Actualizar el tiempo de último acceso
    archivo->st_atime = time(NULL);

    return size;
}

int lectura_directorio(dir_t* dir,void *buffer,fuse_fill_dir_t filler){

	if(!dir){
		return -ENOENT;
	}
	filler(buffer, ".", NULL, 0);
	filler(buffer, "..", NULL, 0);
	if(strcmp(dir->dirname,DIRECTORIO_BASE)==0){
		for(int i = 1;i<directorios.cant_directorios;i++){  
			if (strlen(directorios.directorio[i].dirname) > 0) {
            	filler(buffer, directorios.directorio[i].dirname, NULL, 0);
        	}
		}
	}
	for(int i = 0;i<dir->cantidad_de_archivos;i++){  
		if (strlen(dir->childs[i].filename) > 0) {
            filler(buffer, dir->childs[i].filename, NULL, 0);
        }
	}
	return 0;
	
}

int obtener_atributo_archivo(file_t* archivo,struct stat *st){

    st->st_mode = __S_IFREG | 0644;
    st->st_nlink = archivo->st_nlink;
    st->st_size = archivo->st_size;
	st->st_atime=archivo->st_atime;
	st->st_mtime= archivo->st_mtime;

    return 0;
}

int remover_directorio(int index){


    for (int i = index; i < directorios.cant_directorios - 1; i++) {
        directorios.directorio[i] = directorios.directorio[i + 1];
    }


    memset(&directorios.directorio[directorios.cant_directorios - 1], 0, sizeof(dir_t));
    directorios.cant_directorios--;

    return 0;
}
int truncate(file_t* file,off_t offset){
	if (offset < file->st_size) {
		// Acortar: limpiar bytes restantes
		memset(file->content + offset, 0, file->st_size - offset);
	} else if (offset > file->st_size) {
		// Agrandar: rellenar con ceros
		memset(file->content + file->st_size, 0, offset - file->st_size);
	}

	file->st_size = offset;
	file->st_mtime = time(NULL);
	return 0;
}