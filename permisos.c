#include <stdio.h>
#include <sys/stat.h>
// Se  crea la funcion de consultar los permisos  
int consultarPermisos(const char *ruta) {
    struct stat informacion;

    if (stat(ruta, &informacion) == -1) {
        perror("Error al consultar permisos");
        return -1;
    }

    printf("Consulta de los permisos:\n");
    printf("Archivo: %s\n", ruta);
    printf("Permisos en octal: %o\n", informacion.st_mode & 0777);
    //Consulta los permissos de los 3 tipos de ususarios para no dejar margen a el error 
    printf("Permisos: ");
    printf((informacion.st_mode & S_IRUSR) ? "r" : "-");
    printf((informacion.st_mode & S_IWUSR) ? "w" : "-");
    printf((informacion.st_mode & S_IXUSR) ? "x" : "-");
    printf((informacion.st_mode & S_IRGRP) ? "r" : "-");
    printf((informacion.st_mode & S_IWGRP) ? "w" : "-");
    printf((informacion.st_mode & S_IXGRP) ? "x" : "-");
    printf((informacion.st_mode & S_IROTH) ? "r" : "-");
    printf((informacion.st_mode & S_IWOTH) ? "w" : "-");
    printf((informacion.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");

    return 0;
}

