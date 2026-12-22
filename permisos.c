#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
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
    printf("/");
    printf((informacion.st_mode & S_IRGRP) ? "r" : "-");
    printf((informacion.st_mode & S_IWGRP) ? "w" : "-");
    printf((informacion.st_mode & S_IXGRP) ? "x" : "-");
    printf("/");
    printf((informacion.st_mode & S_IROTH) ? "r" : "-");
    printf((informacion.st_mode & S_IWOTH) ? "w" : "-");
    printf((informacion.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");

    return 0;
}


 int modificarPermisos(const char *ruta) {
       unsigned int permisos;
        //se uso unsigned int en ves de int por un problema que no medejo comlilar despues me di cuenta que fue por que tenia que leer octales y esperaba un entero
      printf("Ingrese los nuevos permisos (ejemplo: 755, 644, 600): ");

     if (scanf("%o", &permisos) != 1) {
        printf("Error: debe ingresar un valor valido los ermisos tiene que ser entre 000 y 777\n");
       
            while (getchar() != '\n');

            return -1;
        }


    // aqui se modifica los permisos al usar chmod junto con la ruta del archivo mas el codigo octal del permiso ingrasado
int resultado = chmod(ruta, (mode_t)permisos);



    printf("Los permisos del archivo se modificaron correctamente.\n");

    return 0;
}
