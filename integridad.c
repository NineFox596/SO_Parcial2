#include <stdio.h>
//rl contador de archivos
int contarRegistros(const char *ruta) {
    FILE *archivo = fopen(ruta, "r");
    char linea[256];
    int contador = 0;

    if (archivo == NULL) {
        return -1;
    }

    while (fgets(linea, 256, archivo) != NULL) {
        contador++;
    }

    fclose(archivo);
    return contador;
}

//aca esta la simulacion de perdida de datos
int simularPerdida(const char *original, const char *respaldo) {
    FILE *checkRespaldo = fopen(respaldo, "r");
    if (checkRespaldo == NULL) {
        printf("Error: No existe respaldo en %s. Genere un respaldo primero.\n", respaldo);
        return -1;
    }
    fclose(checkRespaldo);

    int total = contarRegistros(original);
    if (total <= 0) {
        printf("Error: El archivo %s no existe o esta vacio.\n", original);
        return -1;
    }

    FILE *origen = fopen(original, "r");
    FILE *temporal = fopen("temp_calificaciones.txt", "w");
    char linea[256];
    int actual = 0;

    if (origen == NULL || temporal == NULL) {
        printf("Error al abrir los archivos para simular la perdida.\n");
        if (origen != NULL) fclose(origen);
        if (temporal != NULL) fclose(temporal);
        return -1;
    }

    //copiamos todos los registros menos el ultimo 
    while (fgets(linea, 256, origen) != NULL) {
        actual++;
        if (actual < total) {
            fputs(linea, temporal);
        }
    }

    fclose(origen);
    fclose(temporal);

    if (rename("temp_calificaciones.txt", original) != 0) {
        printf("Error al actualizar el archivo original.\n");
        return -1;
    }

    printf("Perdida simulada correctamente en %s.\n", original);
    printf("Registros antes: %d | Registros actuales: %d\n", total, total - 1);
    return 0;
}