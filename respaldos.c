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


//esta funcion nos permite crear un respaldo del archivo de un archivo en la carpeta que creamos en "crearDirectorio"
//tambien se usa el origen del archivo y el destino (que es el directorio)
int generarRespaldo(const char *origen, const char *directorio, const char *destino){
    
    //el primer if nos dice si es que existe el directorio mediante
    //la funcion que tenemos arriba, si es que es 0 es porque se creo existosamente
    //si es -1 es porque hubo un error, por eso lo comparamos con que sea distinto de 0
    // ya que si eso es verdadero, es porque retorno -1 o algun otro numero
    // asi que si es distinto, igual retornamos -1, para saber que fue un error
    if (crearDirectorio(directorio) != 0){
        perror("Error al generar respaldo \n");
        return -1;
    }
    FILE *origenArchivo = fopen(origen, "rb");
    //vemos si es que el archivo de origen realmente existe, porque si no comparamos esto
    //y pasamos directamente a la siguiente linea de codigo, nuestro archivo que es el respaldo
    //quedara vacio, ya que wb escribira, pero rb no leyo nada
    if(origenArchivo == NULL){
        printf("No existe el archivo de calificaciones \n");
        return -1;
    }
    FILE *destinoRespaldo = fopen (destino, "wb");

    char buffer [1024];
    size_t cantidad; 

    //vemos si realmente existe el origen y destino
    if(origenArchivo == NULL || destinoRespaldo == NULL){
        printf("Error al abrir el archivo\n");

        if(origenArchivo != NULL) fclose(origenArchivo);
        if(destinoRespaldo != NULL) fclose(destinoRespaldo);
        return -1;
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

    return 0;
}

//La funcion de restaurarArchivo hace basicamente lo mismo que generarRespaldo, pero a la inversa, osea
//toma el archivo del directorio y lo vuelve a su ubicación original. 
//usa variables diferentes eso si, aca usamos respaldo y original.
int restaurarArchivo(const char *respaldo, const char *original){

    FILE *origenArchivo = fopen(respaldo, "rb");
    if(origenArchivo == NULL){
        printf("No existe el archivo de respaldo\n");
        return -1;
    }
    FILE *destinoRespaldo = fopen (original, "wb");

    char buffer [1024];
    size_t cantidad; 

    //vemos si realmente existe el origen y destino
    if(origenArchivo == NULL || destinoRespaldo == NULL){
        printf("Error al abrir el archivo\n");

        if(origenArchivo != NULL) fclose(origenArchivo);
        if(destinoRespaldo != NULL) fclose(destinoRespaldo);
        return -1;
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
    return 0;
}
