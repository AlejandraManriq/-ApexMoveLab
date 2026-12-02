# Cambios respecto a la versión del repositorio de Alejo

Fuente revisada: https://github.com/slydragonn/ApexMoveLab, rama `master`, último commit visible `a2e801f5e563e2502df758de92f7628d92d6ce54` (9 de noviembre de 2026).

## Cambios funcionales y correcciones

1. Categorías: de `RES`, `COM`, `UNI` a `1RES`, `2COM`, `3UNI`, conforme a los códigos documentados por el equipo.
2. Clasificación: el valor 8 minutos ahora es **esperado**; antes estaba incluido incorrectamente en **bajo**. Los valores 8 y 20 son esperados, inclusivos.
3. Demostración: se reemplazan los 8 valores que había en GitHub por los 6 recorridos exactos de Notion: 6, 8, 20, 24, 12, 14 minutos.
4. Demostración sin pérdida de datos: en lugar de borrar automáticamente la lista, la carga se rechaza si ya existen mediciones.
5. Identificadores: `siguienteId` comienza en 101 y no se reinicia después de eliminar o limpiar datos durante la misma ejecución. No hay método público para modificar el ID de una medición.
6. Mediana: se eliminan `vector` y `sort`; se calcula recorriendo la LSL tantas veces como sea necesario, sin arreglos auxiliares ni ordenación física de registros.
7. Almacenamiento: `cabeza` pasa a ser privada. Se evita la copia accidental de `ListaMediciones` (que ocasionaría problemas de memoria).
8. Validación: los métodos para insertar y modificar comprueban directamente los datos además de las validaciones de entrada del menú. Rechazan NaN e infinito.
9. Menús: se conserva `do-while` y `switch-case`, con submenús funcionales, reintento ante entradas inválidas y finalización al recibir EOF.
10. Salida estadística: se muestran código y nombre de categoría, unidad de minutos y porcentajes con dos decimales.
11. Se incorporan pruebas automatizadas unitarias y pruebas reales de consola sin editar el repositorio original.

## Decisiones que debe validar el equipo

- El archivo original usaba clase `Medicion` en lugar de `Nodo`. Se conserva `Medicion`, pero deben actualizar el UML de Notion.
- Se conserva `Reglas` como clase separada para la validación. Las constantes y categorías se establecen de forma explícita.
- `cargarDatosDemostracion()` solo funciona cuando la lista está vacía; en una sesión ya utilizada no se reinicia la numeración automática. Esta política protege los registros y el requisito de no reutilizar IDs.
- No hay almacenamiento persistente entre ejecuciones, tal como corresponde a la fase 1 descrita en la documentación del proyecto.
- No hay pruebas realizadas en Windows ni evidencias de capturas de pantalla de la aplicación en el equipo del curso.

## Uso académico y trazabilidad

El código nuevo y el conjunto de pruebas fueron elaborados con asistencia de IA por solicitud del equipo. Antes de entregar, deben revisarlo ambos, entender cada función, comprobarlo en su entorno y documentar la ayuda en la sección `7. Uso de IA` de Notion. No corresponde atribuir a una persona cambios que no haya realizado.
