# ÁPEX Move

Proyecto de Algoritmos y Programación 2 desarrollado en C++17.

ÁPEX Move es una aplicación de consola que permite registrar, administrar y analizar tiempos de recorridos urbanos simulados de 2 km realizados en automóvil particular, utilizando una lista simplemente ligada.

## Funcionalidades

- Registrar mediciones con identificadores automáticos.
- Buscar mediciones por identificador.
- Modificar y eliminar mediciones.
- Mostrar todas las mediciones registradas.
- Consultar mediciones por categoría.
- Generar estadísticas generales y por categoría.
- Cargar datos de demostración.
- Validar los datos ingresados y controlar opciones inválidas del menú.

## Reglas del sistema

Categorías disponibles:

- `1RES`: Residencial.
- `2COM`: Comercial.
- `3UNI`: Universitaria.

Los tiempos permitidos van de 1 a 120 minutos, incluyendo valores decimales.

Clasificación de tiempos:

- Bajo: menos de 8 minutos.
- Esperado: entre 8 y 20 minutos, inclusive.
- Alto: más de 20 minutos.

Los identificadores se generan automáticamente desde 101 y no se reutilizan durante una misma ejecución.

## Estructura del proyecto

- `src/`: implementación de las clases y del programa principal.
- `tests/`: pruebas unitarias en C++ y pruebas automatizadas de consola en Python.
- `CMakeLists.txt`: configuración para compilar el proyecto con CMake.
- `README.md`: descripción e instrucciones de ejecución.

## Tecnologías utilizadas

- C++17.
- Programación orientada a objetos.
- Lista simplemente ligada implementada manualmente.
- CMake para la compilación.
- Python como herramienta auxiliar para pruebas de consola.

## Cómo ejecutar el proyecto

### Requisitos

- Visual Studio Code.
- Extensiones C/C++ y CMake Tools.
- Compilador de C++ compatible con C++17.
- CMake.

### Pasos

1. Descargar o clonar el repositorio.
2. Abrir la carpeta del proyecto en Visual Studio Code.
3. Ejecutar `CMake: Configure` desde la paleta de comandos (`Ctrl + Shift + P`).
4. Seleccionar el compilador disponible.
5. Ejecutar `CMake: Build`.
6. Seleccionar `ApexMoveLab` mediante `CMake: Set Launch Target`.
7. Ejecutar `CMake: Run Without Debugging`.

El programa se abrirá en la terminal y mostrará el menú principal.

## Pruebas

El proyecto incluye pruebas unitarias en C++ y pruebas automatizadas de consola.

Para ejecutar las pruebas desde la terminal de VS Code, después de compilar en configuración Debug:

`ctest --test-dir build -C Debug --output-on-failure`

Python 3 es necesario para ejecutar las pruebas automatizadas de consola; el programa principal funciona sin Python.

Las pruebas funcionales, sus resultados esperados y las evidencias de ejecución también se documentan en Notion.
📋 [Ver pruebas y evidencias en Notion](https://guiltless-foundation-a16.notion.site/408a5995bd0a8033b9abde5f121ea262?v=408a5995bd0a8050b0c6000c09c05eec&source=copy_link)

## Estadísticas

El programa calcula cantidad de mediciones, media, mediana, mínimo, máximo, desviación estándar poblacional y porcentajes de mediciones bajas, esperadas y altas.

Los cálculos se realizan recorriendo la lista simplemente ligada, sin utilizar arreglos auxiliares para obtener las estadísticas.

## Almacenamiento

Las mediciones permanecen en memoria mientras el programa está en ejecución. Al finalizar, los registros no se guardan de manera permanente.
