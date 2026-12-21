#include <stdio.h>

// Se crea un registro con id, nombres, y notas
// Decidi usar la lista de nombres en el exel de notas, e inventar las notas sobre la marcha :D
int crearArchivo(const char *ruta){
    const char registros[] =
        "001;Rigoberto A.;6.4\n"
        "002;Thomas C.;4.9\n"
        "003;Max C.;6.3\n"
        "004;Felipe D.;5.6\n"
        "005;Alonso D.;6.4\n"
        "006;Joaquin G.;4.3\n"
        "007;Martin H.;5.4\n"
        "008;Andres H.;3.9\n"
        "009;Leonardo J.;6.7\n"
        "010;Cristofer L.;3.8\n"
        "011;Benjamin M.;6.9\n"
        "012;Emilia O.;5.7\n"
        "013;Angelo R.;5.0\n"
        "014;Miguel R.;5.1\n"
        "015;Matias R.;5.1\n"
        "016;Bastian S.;4.2\n"
        "017;Benjamin U.;1.0\n"
        "018;Camilo V.;6.5\n";

    FILE *archivo = fopen(ruta, "w");
    int resultado = 0;

    if(archivo == NULL){
        perror("Error al abrir el documento");
        return -1;
    }

    if(fprintf(archivo, "%s", registros) < 0){
        perror("Error al escribir en el documento");
        resultado = -1;
    }

    // Por si el cerrar llegara a fallar
    // Puede pasar si aun quedan datos por escribir
    if(fclose(archivo) == EOF){
        perror("Error al cerrar el documento");
        resultado = -1;
    }

    if(resultado == 0){
        printf("Documento creado correctamente: %s\n", ruta);
        printf("Registros almacenados: 18\n");
    }

    return resultado;
}

// Lee el documento (no modifica el contenido)
int mostrarArchivo(const char *ruta){
    FILE *archivo = fopen(ruta, "r");
    char linea[256];
    int resultado = 0;

    if(archivo == NULL){
        perror("Error al abrir el documento para lectura");
        return -1;
    }

    while(fgets(linea, sizeof(linea), archivo) != NULL){
        if(printf("%s", linea) < 0){
            perror("Error al mostrar el contenido");
            resultado = -1;
            break;
        }
    }

    // fgets retorna NULL tanto al terminar el archivo como ante un error
    if(ferror(archivo)){
        perror("Error al leer el documento");
        resultado = -1;
    }

    if(fclose(archivo) == EOF){
        perror("Error al cerrar el documento");
        resultado = -1;
    }

    // Comprueba que la salida pendiente se haya escrito correctamente
    if(fflush(stdout) == EOF){
        perror("Error en la salida del contenido");
        resultado = -1;
    }

    return resultado;
}
