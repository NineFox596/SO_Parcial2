#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

// Bloque A
int crearArchivo(const char *ruta);
int mostrarArchivo(const char *ruta);

// Bloque B
int generarRespaldo(const char *origen, const char *directorio, const char *destino);
int restaurarArchivo(const char *respaldo, const char *original);

// Bloque C
int simularPerdida(const char *original, const char *respaldo);
int verificarIntegridad(const char *original, const char *respaldo);

// Bloque D
int consultarPermisos(const char *ruta);
int modificarPermisos(const char *ruta);

// Aun pienso, y si despues implemento todo en un mismo archivo main.c? Unificacion masiva
// Lo evaluare cuando esten los demas archivos listos, no quisiera tampoco 800 lineas en un archivo 
// AAAAAAAAAAAAAAAAAAAAAA SON CASI LAS 1 AM MATENME
// Actu: Ya son las 1:06, chingao, menos tiempo pa soñar con la que no supero. Lloremos

// Retorna 1 si logra leer una entrada
// Retorna 0 si ocurre un error o si se finaliza la entrada (Probado con Ctrl+D)
// Retorna -1 si la entrada es demasiado extensa
int leerEntrada(char *entrada, int capacidad){
    if(fgets(entrada, capacidad, stdin) == NULL){
        if(ferror(stdin)){
            perror("Error al leer la entrada");
        }
        return 0;
    }

    char *salto = strchr(entrada, '\n');

    if(salto != NULL){
        *salto = '\0';
        return 1;
    }

    // Si la entrada no cabe en el buffer, descartar los caracteres restantes.
    int caracter = fgetc(stdin);

    if(caracter == '\n'){
        return 1;
    }

    if(caracter == EOF){
        if(ferror(stdin)){
            perror("Error al leer la entrada");
            return 0;
        }
        return 1;
    }

    while(caracter != '\n' && caracter != EOF){
        caracter = fgetc(stdin);
    }

    if(ferror(stdin)){
        perror("Error al leer la entrada");
        return 0;
    }

    return -1;
}

void mostrarMenu(void){
    printf("\n\nSISTEMA DE RESPALDO ACADEMICO\n\n");

    printf("1. Crear documento de calificaciones\n");
    printf("2. Mostrar documento actual\n");
    printf("3. Generar respaldo\n");
    printf("4. Simular perdida de informacion\n");
    printf("5. Restaurar documento\n");
    printf("6. Verificar integridad\n");
    printf("7. Consultar permisos\n");
    printf("8. Modificar permisos\n");
    printf("0. Salir\n\n");

    printf("Seleccione una opcion: ");
    fflush(stdout);
}

// Retorna 1 si se puede crear el documento y 0 si no se autoriza
// Tambien, en caso de que ya exista el archivo, se pedira confirmacion para sobreescribir los datos
int confirmarCreacion(const char *ruta){
    struct stat informacion;
    char respuesta[80];

    if(stat(ruta, &informacion) == -1){
        if(errno == ENOENT){
            return 1;
        }

        perror("Error al consultar el documento");
        return 0;
    }

    printf("El archivo %s ya existe.\n", ruta);
    printf("Desea sobrescribirlo? [s/N]: ");
    fflush(stdout);

    if(leerEntrada(respuesta, sizeof(respuesta)) == 1 &&
       (strcmp(respuesta, "s") == 0 || strcmp(respuesta, "S") == 0)){
        return 1;
    }

    printf("Operacion cancelada. El documento no fue modificado.\n");
    return 0;
}

int main(void){
    const char *archivo_original = "calificaciones.txt";
    const char *directorio_respaldo = "respaldos";
    const char *archivo_respaldo = "respaldos/calificaciones.txt";
    char entrada[80];

    while(1){
        mostrarMenu();

        int lectura = leerEntrada(entrada, sizeof(entrada));

        if(lectura == 0){
            break;
        }

        if(lectura == -1 || entrada[0] == '\0' || entrada[1] != '\0'){
            printf("Opcion invalida. Ingrese un numero del 0 al 8.\n");
            continue;
        }

        switch(entrada[0]){
            case '1':
                if(confirmarCreacion(archivo_original)){
                    crearArchivo(archivo_original);
                }
                break;

            case '2':
                mostrarArchivo(archivo_original);
                break;
            // PENDIENTES
            case '3':
                // B: generarRespaldo(archivo_original, directorio_respaldo, archivo_respaldo);
                printf("Bloque B pendiente. Directorio: %s\n", directorio_respaldo);
                break;

            case '4':
                // C: simularPerdida(archivo_original, archivo_respaldo);
                printf("Bloque C pendiente de implementacion.\n");
                break;

            case '5':
                // B: si restaurarArchivo(archivo_respaldo, archivo_original) retorna 0, llamar a mostrarArchivo(archivo_original)
                printf("Bloque B pendiente. Respaldo: %s\n", archivo_respaldo);
                break;

            case '6':
                // C: verificarIntegridad(archivo_original, archivo_respaldo);
                printf("Bloque C pendiente de implementacion.\n");
                break;

            case '7':
                // D: consultarPermisos(archivo_original);
                printf("Bloque D pendiente de implementacion.\n");
                break;

            case '8':
                // D: modificarPermisos(archivo_original);
                printf("Bloque D pendiente de implementacion.\n");
                break;

            case '0':
                printf("Programa finalizado.\n");
                return 0;

            default:
                printf("Opcion invalida. Ingrese un numero del 0 al 8.\n");
                break;
        }
    }

    printf("\nPrograma finalizado.\n");
    if(ferror(stdin)){
        return 1;
    }

    return 0;
}
