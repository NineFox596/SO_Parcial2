#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
int seleccionarPermisos(int opcion);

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

//Recordatorio
//             Propietario / grupos / otros
//7 = 4+2+1 (rwx)
//6 = 4+2 (rw-)
//5 = 4+1 (r-x)
//4 = 4 (r--)
//3 = 2+1 (-wx)
//2 = 2 (-w-)
//1 = 1 (--x)
//0 = nada (---)






int modificarPermisos(const char *ruta){

    int opcion;
    int permisos;

    printf("Modificacion de permisos\n");
    printf("1. Propietario\n");
    printf("2. Grupo\n");
    printf("3. Otros Usuarios\n");
    printf("4. Todos\n");
    printf("5. Volver\n");

    printf("\nSeleccione una opcion: ");
    scanf("%d", &opcion);

    if (opcion == 5)
        return 0;

    if (opcion < 1 || opcion > 4) {
        printf("Opcion no valida.\n");
        return -1;
    }

    permisos = seleccionarPermisos(opcion);

    if (permisos == -1)
        return -1;

    struct stat informacion;

    if (stat(ruta, &informacion) == -1) {
        perror("Error al consultar permisos");
        return -1;
    }

    // Guardamos los permisos actuales del archivo
    mode_t permisoac = informacion.st_mode & 0777;

    mode_t mascara;

    // Identificamos que categoria queremos modificar
    switch (opcion) {
        case 1:
            mascara = 0700;
            break;

        case 2:
            mascara = 0070;
            break;

        case 3:
            mascara = 0007;
            break;

        case 4:
            mascara = 0777;
            break;

        default:
            return -1;
    }

    // Quitamos los permisos anteriores de la categoria seleccionada,
    // conservando los permisos de las demas categorias.
    // Luego agregamos los nuevos permisos elegidos por el usuario.
    mode_t permisos2 = (permisoac & ~mascara) | permisos;

    int resultado = chmod(ruta, permisos2);

    if (resultado == 0) {
        printf("Los permisos han sido modificados\n");
        printf("Permisos actuales: %03o\n", permisos2);
    } else {
        perror("Error al modificar permisos");
        return -1;
    }

    return 0;
}




// se mejoro la interfaz ya que solo los que supieran otal podrian usar bien el programa asi que se implemento esta mejora para mas comodidad
int seleccionarPermisos(int opcion) {

    int Eleccion;

    printf("Selecione los permisos que desea asignar\n");
    // OKEY...SI ME EQUIOQUE PORQUE EL 3 Y EL 4 ESTAN CAMBIADOS PERA QUE FUERA FACIL EN OCATALE PERO BUENO COSA QUE PASAN MEDIA HORA BUSCANDO PORQUE NO SALIA JSJSJS XD 
    printf("0. Sin permisos\n");
    printf("1. Solo ejecucion\n");
    printf("2. Solo escritura\n");
    printf("3. Solo lectura\n");

    printf("4. Escritura y ejecucion\n");
    printf("5. Lectura y ejecucion\n");
    printf("6. Lectura y escritura\n");
    printf("7. Lectura, escritura y ejecucion\n");
    printf("Seleccione una opcion: ");


    scanf("%d", &Eleccion);

    switch (opcion) {

         case 1: 
            switch ( Eleccion) {
                case 0:
                    return 0000;
                case 1:
                    return 0100;
                case 2:
                    return 0200;
                case 3: 
                    return 0400;
                case 4:
                    return 0300;
                case 5: 
                    return 0500;
                case 6: 
                    return 0600;
                case 7: 
                    return 0700;
            }
            break;

            case 2: 
            switch (Eleccion) {
                case 0:
                    return 0000;
                case 1:
                    return 0010;
                case 2:
                    return 0020;
                case 3: 
                    return 0040;
                case 4:
                    return 0030;
                case 5: 
                    return 0050;
                case 6: 
                    return 0060;
                case 7: 
                    return 0070;
            }
            break;
 case 3: 
            switch (Eleccion) {
                case 0:
                    return 0000;
                case 1:
                    return 0001;
                case 2:
                    return 0002;
                case 3: 
                    return 0004;
                case 4:
                    return 0003;
                case 5: 
                    return 0005;
                case 6: 
                    return 0006;
                case 7: 
                    return 0007;
            }
            break;
 case 4: 
            switch (Eleccion) {
                case 0:
                    return 0000;
                case 1:
                    return 0111;
                case 2:
                    return 0222;
                case 3: 
                    return 0444;
                case 4:
                    return 0333;
                case 5: 
                    return 0555;
                case 6: 
                    return 0666;
                case 7: 
                    return 0777;
            }
            break;









        default:
            printf("Opcion ingresada no es\n");
            return -1;
            }
     return -1;
}