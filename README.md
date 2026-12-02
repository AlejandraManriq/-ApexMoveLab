# ÁPEX Move — versión revisada y comprobada

Programa de consola C++17 para el laboratorio ÁPEX Move, adaptado a las reglas acordadas por el equipo y a la guía de la fase 1 de Algoritmos y Programación 2.

## Qué incluye

- Lista simplemente ligada implementada con nodos dinámicos `Medicion` y enlaces `Medicion*`.
- Registro con IDs automáticos desde 101 que no se reutilizan durante una ejecución.
- Búsqueda por ID, modificación, eliminación, mostrar todo y filtrar por categoría.
- Validación de etiqueta (1–40 caracteres), categoría (`1RES`, `2COM`, `3UNI`), tiempo (1–120 min) y observación opcional (0–100 caracteres).
- Clasificación: bajo < 8; esperado 8–20; alto > 20 minutos.
- Estadísticas generales y por categoría: cantidad, media, mediana, mínimo, máximo, desviación estándar poblacional, cantidad y porcentaje por nivel.
- Mediana calculada recorriendo la LSL, sin `vector`, arreglos auxiliares ni ordenamiento automático.
- Seis recorridos de demostración, con valores exactos de la documentación en Notion. La carga solo se permite cuando la lista está vacía, para no borrar registros.
- Menús con `do-while` y `switch-case`.
- Pruebas automatizadas y evidencias de consola: 29 casos de Notion y 40 casos adicionales (69 aprobados en Linux).
- Validación de etiquetas compuestas solo por espacios y presentación alineada de etiquetas de hasta 40 caracteres.

## Cómo ejecutarlo en Windows (Visual Studio 2022 con CMake)

1. Extrae el ZIP completo.
2. Abre Visual Studio con el componente «Desarrollo para el escritorio con C++» instalado.
3. Ve a Archivo → Abrir → Carpeta y selecciona la carpeta extraída, que contiene `CMakeLists.txt`.
4. Espera a que Visual Studio configure CMake.
5. Selecciona el ejecutable `ApexMoveLab` y ejecútalo.
6. Para pruebas, selecciona `pruebas_unitarias` o ejecuta CTest desde la configuración CMake. Si el equipo tiene Python disponible, CTest también ejecuta `pruebas_consola`.

También puedes crear un proyecto C++ de consola y agregar los cuatro `.cpp` de `src/` y sus tres `.h`, reemplazando los archivos correspondientes del proyecto anterior. No mezcles archivos nuevos y antiguos con los mismos nombres.

## Cómo compilar desde terminal (Linux / macOS / MinGW)

```sh
cmake -S . -B build
cmake --build build
./build/ApexMoveLab
ctest --test-dir build --output-on-failure
python3 tests/pruebas_consola.py ./build/ApexMoveLab
```

Si no tienes CMake, con g++:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic src/*.cpp -o apex_move
./apex_move
```

Para reproducir las pruebas unitarias sin CMake:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Isrc src/Medicion.cpp src/Reglas.cpp src/ListaMediciones.cpp tests/pruebas_unitarias.cpp -o pruebas_unitarias
./pruebas_unitarias
```

En Windows con PowerShell, ejecuta `ApexMoveLab.exe` o `pruebas_unitarias.exe` según la carpeta de compilación.

## Dónde mirar la documentación

- `docs/INFORME_DE_PRUEBAS.pdf`: informe detallado con las 29 pruebas de Notion y las pruebas adicionales.
- `docs/INFORME_DE_PRUEBAS.docx`: informe editable.
- `docs/PRUEBAS_NOTION.csv`: resultados de referencia para llenar las filas existentes en Notion. No importar como registros nuevos si esas pruebas ya existen.
- `docs/UML_ACTUALIZADO.md`: clases reales de esta versión y diagrama Mermaid.
- `docs/GUIA_SUSTENTACION.md`: explicación funcional para ambos integrantes.
- `docs/CAMBIOS_RESPECTO_GITHUB.md`: diferencias con la versión original del repositorio.
- `evidencias/pruebas_unitarias.tsv`, `evidencias/pruebas_consola.tsv` y `evidencias/consola_Cxx.txt`: salidas verificables de las pruebas ejecutadas.

## Decisiones de diseño que deben conocer los dos

- `Reglas` centraliza la validación de entradas y clasificación; `ListaMediciones` también valida los valores recibidos, aunque se invoque fuera del menú.
- `Medicion` reemplaza al nombre preliminar `Nodo` del UML. El identificador es constante después de crear el objeto.
- `cabeza` es privada y apunta al primer nodo; `siguienteId` conserva la secuencia aunque se eliminen nodos.
- La mediana se obtiene por dos recorridos anidados para cada candidato, sin copiar los tiempos a otra colección: coste aproximado O(n²).
- El programa mantiene información solo en memoria durante una ejecución. No guarda archivos persistentes.
- En una ejecución recién iniciada, cargar demostración asigna IDs 101–106. Si se borraron recorridos antes, los ID posteriores continúan, pero las estadísticas de los seis tiempos no cambian.

## Alcance de la verificación

Las pruebas se ejecutaron en un entorno Linux de compilación C++17, con GCC, Clang y herramientas de sanitización de memoria; no se ha ejecutado esta entrega en el computador Windows ni en el Visual Studio del equipo. Por ello deben hacer una ejecución final allí y registrar evidencias reales antes de presentarlo.

Esta versión no se subió ni se fusionó automáticamente al repositorio GitHub de Alejo. Revisen los cambios juntos y documenten el uso de IA en Notion de forma acorde con el trabajo realizado.

## Auditoría final de la versión entregada

- Comparación con la guía oficial de la fase 1 y las reglas del equipo: `docs/AUDITORIA_FINAL_Y_ENTREGA.md`.
- Caso adicional A21: no se admiten etiquetas formadas solamente por espacios o tabulaciones.
- Caso adicional A22: las etiquetas de 40 caracteres se muestran con una columna de categoría separada.
- Se ejecutaron 49 pruebas de biblioteca C++ y 20 pruebas de consola automatizadas en Linux: 69/69 aprobadas.
- Con Python disponible, `ctest --test-dir build --output-on-failure` ejecuta ambas suites. Sin Python, ejecuta la suite C++ y puedes probar la consola manualmente.
- Esta versión todavía debe probarse en el Visual Studio del equipo, confirmarse la actualización del UML y registrarse su trazabilidad en el Notion original.
