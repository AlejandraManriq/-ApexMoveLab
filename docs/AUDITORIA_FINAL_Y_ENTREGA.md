# Auditoría final de fase 1 — ÁPEX Move

Fecha de verificación: 1 de diciembre de 2026 (hora de Colombia).

## 1. Base de comparación

- Guía oficial del curso: Proyecto de Algoritmos y Programación 2 — Fase 1 (docente David Córdoba Pimienta).
- Decisiones documentadas por el equipo para ÁPEX Move: recorrido urbano simulado de 2 km en automóvil particular; tres categorías (1RES, 2COM, 3UNI); duración de 1 a 120 minutos; bajo <8, esperado 8–20 inclusive y alto >20; etiquetas de 1 a 40 caracteres; observación opcional hasta 100; ID automático consecutivo desde 101, sin reutilización en la misma ejecución.
- Conjunto conocido para pruebas: seis recorridos con tiempos 6, 8, 20, 24, 12 y 14 minutos.
- La versión de GitHub de Alejo fue la base del código; la presente revisión es una copia separada y no altera su repositorio.

## 2. Matriz de cumplimiento técnico

| Requisito | Estado comprobado | Evidencia en el paquete |
|---|---|---|
| Aplicación de consola en C++ y POO | Implementado | `src/ApexMoveLab.cpp`, `src/Medicion.*`, `src/ListaMediciones.*`, `src/Reglas.*` |
| Lista simplemente ligada creada manualmente | Implementado | Punteros `Medicion*`, inserción, recorrido, eliminación y destructor |
| Cinco datos por nodo + enlace al siguiente | Implementado | Clase `Medicion` |
| Menú principal y submenús con `do-while` y `switch-case` | Implementado | `src/ApexMoveLab.cpp` y pruebas de consola |
| Registrar, buscar por ID, modificar y eliminar | Implementado | Métodos de `ListaMediciones` y pruebas F01–F05 |
| Mostrar todas y filtrar por categoría | Implementado | Pruebas F06–F07 |
| Estadísticas generales y por categoría | Implementado | Cinco pruebas E01–E05; pruebas C07–C08 |
| Cantidad, media, mediana, mínimo, máximo y DE poblacional | Implementado | `src/ListaMediciones.cpp` |
| Niveles bajo/esperado/alto con recuentos y porcentajes | Implementado | Código y resultados de los seis recorridos |
| Estadísticas recorriendo LSL, sin arreglos auxiliares | Implementado | `src/ListaMediciones.cpp`: no usa `vector` ni `sort` |
| Carga de datos de demostración | Implementado | Seis registros predefinidos; F08, A09 y A10 |
| Salir, volver a submenús y opción inválida | Implementado | F10–F11 y C13–C15 |
| Código fuente sin comentarios explicativos | Comprobado | Archivos `src/*.cpp` y `src/*.h` |
| Validación de categorías, tiempo, etiqueta y observación | Implementado | Trece pruebas de validación y A21 |
| Manejo de memoria, enlaces e ID no reutilizable | Comprobado con pruebas | A05–A10, Clang con sanitizers |
| Código compilable en GCC y Clang | Comprobado en Linux | 49 pruebas unitarias y 20 de consola |
| Compilación y ejecución en Windows con Visual Studio | Pendiente de verificación local | Requiere prueba en el equipo del estudiante |
| Documentación al día en el Notion original | Pendiente de actualización manual | Consultar sección 4 de este documento |

**Nota:** el resultado de esta revisión no certifica la ausencia absoluta de defectos. Son las pruebas y herramientas efectivamente utilizadas.

## 3. Resultados de pruebas

- 29/29 pruebas de Notion aprobadas en Linux.
- 40/40 pruebas complementarias aprobadas en Linux, incluyendo dos pruebas nuevas de auditoría.
- Total: 69/69 casos aprobados, sin fallos detectados en estas ejecuciones.
- 49 pruebas de lógica en C++ y 20 flujos de menú/consola.
- GCC C++17 con `-Wall -Wextra -Wpedantic -Wconversion -Werror`: compilación correcta.
- Clang C++17 con AddressSanitizer y UndefinedBehaviorSanitizer: ejecuciones realizadas sin fallos detectados.
- CTest ejecuta las dos suites si hay un intérprete de Python disponible; sin Python ejecuta las pruebas C++ y las de consola pueden probarse manualmente.

## 4. Pasos que aún debe realizar el equipo

1. Abrir y compilar el proyecto en Visual Studio con soporte C++ y CMake; registrar una captura de ejecución real.
2. Reproducir por lo menos el registro, búsqueda, modificación, eliminación, carga de demostración y reporte estadístico desde el menú.
3. Revisar y aprobar entre ambos la decisión de cargar demostración solo con lista vacía y la actualización del UML a las clases reales `Medicion`, `ListaMediciones` y `Reglas`.
4. Actualizar `3. Modelado`, `4. Navegación` y `8. Librerías` del Notion existente. No hace falta crear otra página principal.
5. Completar resultados/evidencias en los 29 registros existentes de `5. Pruebas` sin duplicarlos. Las evidencias automáticas corresponden a Linux, no a Windows.
6. Registrar contribuciones reales en `6. Seguimiento` y el uso de IA en `7. Uso de IA`, sin atribuirse cambios que no se programaron personalmente.
7. Ambos integrantes deben entender y poder modificar en vivo la lista, los menús y las estadísticas para la evaluación individual.
8. Revisar las diferencias antes de subir la versión a la rama `master` del repositorio compartido. Esta revisión no realizó ningún `push`.

## 5. Cambios de la última auditoría

- La validación de `Reglas::esEtiquetaValida` rechaza ahora una etiqueta hecha únicamente con espacios o tabuladores, incluso si se invoca la clase por fuera del menú. Prueba A21.
- Las columnas de consola reservan espacio para etiquetas de 40 caracteres sin que se pegue el nombre de categoría. Prueba A22.
- CMake incorpora la prueba automatizada de consola a CTest cuando detecta Python; el programa de producción sigue siendo exclusivamente C++.
- Para Microsoft Visual C++ se configura `/utf-8`, de modo que los literales con acentos de las pruebas se interpreten correctamente en el compilador.
- Se regeneraron los resultados y documentos de pruebas para que coincidan con esta versión exacta.

## 6. Referencias dentro del paquete

- `src/`: todo el código del programa en C++.
- `tests/pruebas_unitarias.cpp`: pruebas de lógica en C++ (usa herramientas auxiliares para comparar resultados, no en el programa de producción).
- `tests/pruebas_consola.py`: script opcional para simular entradas reales en la consola.
- `docs/INFORME_DE_PRUEBAS.pdf`: matriz de casos de prueba y resultados.
- `docs/PRUEBAS_NOTION.csv`: referencia para las filas existentes de Notion.
- `docs/PRUEBAS_ADICIONALES.csv`: casos adicionales ejecutados.
- `docs/UML_ACTUALIZADO.md` y `docs/GUIA_SUSTENTACION.md`: base para la explicación individual.
- `evidencias/`: salidas reproducibles de pruebas de biblioteca y consola.
