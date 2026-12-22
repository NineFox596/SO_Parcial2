#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>

// Crea el directorio de repaldos y nos regresa un 0 si se creo correctamente o -1 si hubo algun error
//El nombre del directorio se define en el main.
int crearDirectorio(const char *directorio){
    //crea el directorio y evalua si se creo correctamente.
    if(mkdir(directorio, 0755) == 0){
        printf("El directorio se creo exitosamente\n");
        return 0;
    }

    //evalua si es que ya existe el directorio antes de mandarlo como un error.
    if(errno == EEXIST){
        printf("El directorio ya existe\n");
        return 0;
    }
    perror("No se ha logrado crear el directorio");
    return -1;

}


void generarRespaldo(const char *origen, const char *directorio, const char *destino){
    FILE *origenArchivo = fopen(origen, "rb");
    FILE *destinoRespaldo = fopen (destino, "wb");

    char buffer [1024];
    size_t cantidad; 

    if(origenArchivo == NULL || destinoRespaldo == NULL){
        printf("Error al abrir el archivo\n");

        if(origenArchivo != NULL) fclose(origenArchivo);
        if(destinoRespaldo != NULL) fclose(destinoRespaldo);
        return;
    }
    while ((cantidad = fread(
        buffer, 1, sizeof(buffer), origenArchivo  
    )) > 0)  {
        if (fwrite(buffer, 1, cantidad, destinoRespaldo) != cantidad){
            printf("Error al escribir respaldo\n");
            break;
        } 

    }
    if(ferror(origenArchivo))
    printf("Error durante la lectura \n");

    fclose(origenArchivo);
    fclose(destinoRespaldo);
}

int restaurarArchivo(){


}
