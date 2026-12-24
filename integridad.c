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

int verificarIntegridad(const char *original, const char *respaldo){
    int cantOriginal = contarRegistros(original);
    int cantRespaldo = contarRegistros(respaldo);
    if (cantOriginal == -1) {
        printf("Error: No se pudo abrir el archivo original (%s).\n", original);
        return -1;
    }
    if (cantRespaldo == -1) {
        printf("Error: No se pudo abrir el respaldo (%s).\n", respaldo);
        return -1;
    }
    
    printf("Registros en original (%s): %d\n", original, cantOriginal);
    printf("Registros en respaldo (%s): %d\n", respaldo, cantRespaldo);
    FILE *f1 = fopen(original, "r");
    FILE *f2 = fopen(respaldo, "r");
    if (f1 == NULL || f2 == NULL) {
        printf("Error al abrir los archivos para comparar.\n");
        if (f1 != NULL) fclose(f1);
        if (f2 != NULL) fclose(f2);
        return -1;
    }
    int c1 = fgetc(f1);
    int c2 = fgetc(f2);
    // Variable para determinar si los archivos son iguales, la mas importante de todas
    int iguales = 1;

    //aca comparamos caracter a caracter los dos
    while (c1 != EOF && c2 != EOF) {
        if (c1 != c2) {
            iguales = 0;
            break;
        }
        c1 = fgetc(f1);
        c2 = fgetc(f2);
    }

    // Si uno termino antes que el otro, no son igualitos
    if (c1 != c2) {
        iguales = 0;
    }

    fclose(f1);
    fclose(f2);

    if (iguales == 1) {
        printf("Resultado: INTEGRIDAD CORRECTA: Ambos archivos son identicos.\n");
    } else {
        printf("Resultado: DIFERENCIA DETECTADA: El archivo original no coincide con el respaldo.\n");
    }

    return 0;
}