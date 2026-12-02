# Cómo usar la documentación en Notion sin perder las pruebas

1. Abre la base de datos existente `5. Pruebas`. Ya tiene 29 registros, no crees otra base ni importes el CSV para generar 29 duplicados.
2. Usa `docs/PRUEBAS_NOTION.csv` como referencia para localizar cada caso por su nombre y copiar el **Resultado obtenido** de la prueba automatizada.
3. Si consideran válida la evidencia del entorno de prueba, adjunten el log correspondiente del ZIP en **Evidencia** e indiquen en la descripción que fue una ejecución automatizada en Linux. El estado `Complete` es apropiado para las pruebas automatizadas que pasaron, pero no equivale a haberlas reproducido en el PC de clase.
4. Cuando reproduzcan la prueba en Visual Studio, adjunten una captura real de consola y, si todo coincide, pueden actualizar el estado para la verificación local. Si aparece un fallo, conserven el resultado y documenten la corrección.
5. Para las 5 pruebas estadísticas utilicen una ejecución nueva, carguen demostración en lista vacía y comparen los valores con `5.1. Datos de demostración y resultados esperados`.
6. En `3. Modelado`, actualicen el diagrama para que coincida con `Medicion`, `ListaMediciones` y `Reglas` (el UML anterior usaba `Nodo` y `Main`). Usen `docs/UML_ACTUALIZADO.md` como referencia, pero revísenlo juntos.
7. En `4. Navegación` documenten el menú principal y los tres submenús reales, además del regreso a menús anteriores.
8. En `6. Seguimiento` registren los aportes efectivos de cada uno. No asignen automáticamente el código generado por IA a alguno de los compañeros como si lo hubiera escrito individualmente.
9. En `7. Uso de IA` documentar la ayuda real. Ejemplo de registro: “Usamos ChatGPT para analizar el código que ya estaba en GitHub, revisar diferencias con las reglas de ÁPEX Move, proponer correcciones y preparar y ejecutar pruebas automatizadas. Revisaremos los cambios entre los dos antes de integrarlos.”
10. En `8. Librerías` expliquen para qué sirven `iostream`, `string`, `iomanip`, `cmath`, `algorithm`, `cctype` y `limits`. No se usan `vector` ni funciones automáticas de estadística en el código de producción. Los archivos de pruebas pueden usar herramientas auxiliares para contrastar resultados, lo cual es distinto del algoritmo del programa.

## Datos de demostración oficiales del equipo

| ID esperado al comenzar desde cero | Etiqueta | Código | Tiempo (min) |
|---|---|---|---:|
| 101 | Recorrido residencial 1 | 1RES | 6 |
| 102 | Recorrido residencial 2 | 1RES | 8 |
| 103 | Recorrido comercial 1 | 2COM | 20 |
| 104 | Recorrido comercial 2 | 2COM | 24 |
| 105 | Recorrido universitario 1 | 3UNI | 12 |
| 106 | Recorrido universitario 2 | 3UNI | 14 |

No sobrescriban la base de datos de pruebas ni las vistas de Notion; todos los archivos entregados son externos a Notion y esta revisión no realizó cambios en ese sitio.
