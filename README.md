# Sistemas Operativos — Evaluación Parcial RA2

Programa en C para Linux destinado a administrar, respaldar, recuperar y proteger documentos de calificaciones académicas mediante operaciones sobre archivos y permisos del sistema operativo.

**Felipe que es ese archivo sistema** Ni extencion tiene

## Estado de desarrollo

| Bloque | Implementaciones | Responsable | Estado |
| --- | --- | --- | --- |
| A | Menú interactivo, creación de 18 registros y visualización del documento. | Angelo | Completado (v1.1) |
| B | Creación del directorio, copia de archivos, generación de respaldo y restauración segura. | Rigoberto | En desarrollo |
| C | Simulación de pérdida de un registro, conteo y comparación del contenido de archivos. | Bastián Sanhueza | En desarrollo y testeo |
| D | Consulta y modificación de permisos, pruebas de errores e integración. | Felipe | Testeo |

Para reclamar un bloque, sustituir "Sin asignar" por el nombre o usuario de GitHub del integrante y cambiar su estado a "En desarrollo". Actualizar el estado a "Completado" cuando las funcionalidades se hayan integrado y probado.

## Funcionalidades

El programa permitirá:

1. Crear el archivo `calificaciones.txt` con 18 registros de estudiantes ficticios.
2. Mostrar el contenido del documento.
3. Generar una copia de seguridad en el directorio `respaldos/`.
4. Simular la pérdida de información eliminando un registro del archivo original sin modificar el respaldo.
5. Restaurar el documento desde su copia de seguridad y mostrar el contenido recuperado.
6. Verificar que los registros recuperados coincidan con los originales.
7. Consultar los permisos del archivo mediante `stat()`.
8. Modificar los permisos mediante `chmod()`.

El programa comprobará las operaciones de lectura, escritura y cierre, e informará los errores que impidan completarlas.

## Requisitos

- Sistema operativo Linux.
- Compilador GCC.
- No requiere bibliotecas externas.

## Estructura prevista

```text
.
├── main.c          # Menú y coordinación de operaciones
├── documentos.c    # Creación y visualización
├── respaldos.c     # Respaldo y restauración
├── integridad.c    # Pérdida y verificación de registros
├── permisos.c      # Consulta y modificación de permisos
└── README.md
```

Durante la ejecución se generarán los siguientes archivos y directorios:

```text
calificaciones.txt
respaldos/
└── calificaciones.txt
```

## Compilación y ejecución

Desde la raíz del repositorio, una vez integrados los archivos fuente, compilar el programa con:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c documentos.c respaldos.c integridad.c permisos.c -o sistema
```

Ejecutar:

```bash
./sistema
```

Ejecutar con un usuario normal de Linux, en un directorio de trabajo con permisos de escritura y datos de prueba. Los comandos y la estructura corresponden al diseño previsto y se actualizarán si cambia la implementación.

## Uso

El programa presentará un menú interactivo:

```text
1. Crear documento de calificaciones
2. Mostrar documento actual
3. Generar respaldo
4. Simular perdida de informacion
5. Restaurar documento
6. Verificar integridad
7. Consultar permisos
8. Modificar permisos
0. Salir
```

Para demostrar el proceso completo, crear y mostrar el documento, generar el respaldo, simular una pérdida, verificar la diferencia, restaurar y comprobar nuevamente la integridad. El archivo deberá pasar de 15 registros a 14 (propuesta inicial) y volver a 15 tras la restauración. Después, consultar y modificar sus permisos para comprobar los cambios.

Al terminar cada operación, el programa mostrará su resultado y volverá al menú, sin necesidad de ejecutarlo nuevamente. La opción 0 finalizará la aplicación.
