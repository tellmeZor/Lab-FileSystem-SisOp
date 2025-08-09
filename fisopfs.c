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

// CONSTANTES

#define PATH_MAX 1024
#define MAX_NUMBER_OF_DIR 255
#define MAX_NUMBER_OF_FILES 255
#define MAX_BYTES_PER_FILE 255
#define MAX_BYTES_PER_DIR 255
#define DIRECTORIO_BASE "/"

#define DEFAULT_FILE_DISK "persistence_file.fisopfs"

char *filedisk = DEFAULT_FILE_DISK;


#include <string.h>
#include <stdio.h>

// OPERACIONES


static int
fisopfs_getattr(const char *path, struct stat *st)
{
	memset(st, 0, sizeof(struct stat));  // Siempre inicializá la estructura
	int index_dir = find_index_dir(path);
	if (index_dir >= 0) {
		st->st_mode = __S_IFDIR | 0755;
		st->st_nlink = 2;
		return 0;
	}
	// Buscar directorio del archivo
	dir_t *dir = buscar_directorio(path);

	if (dir) {
		file_t *file = buscar_archivo(path);
		if (file) {
			return obtener_atributo_archivo(file, st);
		}
		return -ENOENT;
	}
	return -ENOENT;
}
static int
fisopfs_readdir(const char *path,
                void *buffer,
                fuse_fill_dir_t filler,
                off_t offset,
                struct fuse_file_info *fi)
{
	// Los directorios '.' y '..'
	filler(buffer, ".", NULL, 0);
	filler(buffer, "..", NULL, 0);

	int index = find_index_dir(path);
	if (index < 0) {
		dir_t *dir = buscar_directorio(path);
		if (!dir) {
			return -ENOENT;
		}
		return lectura_directorio(dir, buffer, filler);
	} else {
		dir_t *dir = get_dir(index);
		if (!dir) {
			return -ENOENT;
		}
		return lectura_directorio(dir, buffer, filler);
	}


	return -ENOENT;
}


static int
fisopfs_read(const char *path,
             char *buffer,
             size_t size,
             off_t offset,
             struct fuse_file_info *fi)
{
	file_t *file = buscar_archivo(path);
	if (!file) {
		return -ENOENT;
	}
	return lectura(file, offset, size, buffer);
}
static int
fisopfs_write(const char *path,
              const char *buffer,
              size_t size,
              off_t offset,
              struct fuse_file_info *fi)
{
	file_t *file = buscar_archivo(path);
	if (!file) {
		return -ENOENT;
	}

	return escritura(file, offset, size, buffer);
}

int
fisopfs_create(const char *path, mode_t mode, struct fuse_file_info *fi)
{
	int res = crear_archivo(path, mode);
	if (res != 0) {
		printf("[error] crear_archivo falló con código: %d\n", res);
		return res;
	}
	return 0;
}

static int
fisopfs_utimens(const char *path, const struct timespec tv[2])
{
	file_t *file = buscar_archivo(path);
	if (!file) {
		return -ENOENT;
	}


	return configurar_tiempo_archivo(file, tv);
}

int
fisopfs_unlink(const char *path)
{
	dir_t *dir = buscar_directorio(path);


	return borrar_archivo(dir, path);
}


void *
fisopfs_init(struct fuse_conn_info *conn)
{
	abrir_archivo(filedisk);

	return NULL;
}


void
fisopfs_destroy(void *private_data)
{
	guardar_archivo(filedisk);
}
static int
fisopfs_flush(const char *path, struct fuse_file_info *fi)
{
	return guardar_archivo(filedisk);
}

static int
fisopfs_mkdir(const char *path, mode_t mode)
{
	crear_directorio(path);
	return 0;
}

static int
fisopfs_rmdir(const char *path)
{
	// Evitar borrar el directorio raíz
	if (strcmp(path, DIRECTORIO_BASE) == 0) {
		return -EBUSY;  // No se puede eliminar el directorio raíz
	}
	int index = find_index_dir(path);
	if (index < 0) {
		return -ENOENT;  // No existe el directorio
	}

	return remover_directorio(index);
}
static int
fisopfs_truncate(const char *path, off_t offset)
{
	if (offset > MAX_BYTES_PER_FILE) {
		return -EFBIG;
	}
	file_t *file = buscar_archivo(path);
	if (!file) {
		return -ENOENT;
	}

	return truncate(file, offset);
}

static struct fuse_operations operations = {
	.getattr = fisopfs_getattr,
	.readdir = fisopfs_readdir,
	.read = fisopfs_read,
	.write = fisopfs_write,
	.create = fisopfs_create,
	.utimens = fisopfs_utimens,
	.unlink = fisopfs_unlink,
	.destroy = fisopfs_destroy,
	.init = fisopfs_init,
	.flush = fisopfs_flush,
	.mkdir = fisopfs_mkdir,
	.rmdir = fisopfs_rmdir,
	.truncate = fisopfs_truncate,
};

int
main(int argc, char *argv[])
{
	for (int i = 1; i < argc - 1; i++) {
		if (strcmp(argv[i], "--filedisk") == 0) {
			filedisk = argv[i + 1];

			// We remove the argument so that fuse doesn't use our
			// argument or name as folder.
			// Equivalent to a pop.
			for (int j = i; j < argc - 1; j++) {
				argv[j] = argv[j + 2];
			}

			argc = argc - 2;
			break;
		}
	}
	char buffer[1024];

	if (getcwd(buffer, sizeof(buffer)) == NULL) {
		perror("Error con el cwd.");
	}

	argv[0] = buffer;

	return fuse_main(argc, argv, &operations, NULL);
}