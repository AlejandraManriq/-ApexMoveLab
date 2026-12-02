# Informe de ejecución y auditoría de pruebas — ÁPEX Move

Fecha: 1 de diciembre de 2026.

## Resultado global

- 29 de 29 pruebas de Notion: aprobadas.
- 40 de 40 pruebas complementarias: aprobadas.
- 69 de 69 casos automatizados: aprobados en Linux.
- 49 casos de biblioteca en C++; 20 flujos de consola.
- GCC C++17 con -Wall -Wextra -Wpedantic -Wconversion -Werror: compilación correcta.
- Clang C++17 + AddressSanitizer y UndefinedBehaviorSanitizer: sin fallos detectados en las ejecuciones.
- CMake/CTest: 2 suites ejecutadas (unitarias y consola con Python disponible).
- Visual Studio en Windows: pendiente de reproducir por los integrantes.

## Las 29 pruebas de Notion

| ID | Prueba | Datos | Esperado | Obtenido | Estado |
|---|---|---|---|---|---|
| F01 | Registrar recorrido | 1RES;12 min;lista vacia | ID 101 y recorrido guardado | ID=101;cantidad=1 | PASS |
| F02 | Buscar recorrido | ID 101 existente | Se devuelven los datos | ID=101;tiempo=12.00 | PASS |
| F03 | Buscar ID inexistente | ID 999 | nullptr y mensaje de no existe | nullptr y mensaje visible | PASS |
| F04 | Modificar recorrido | ID 101;tiempo 18 | ID 101 conservado;tiempo 18 | ID=101;tiempo=18.00 | PASS |
| F05 | Eliminar recorrido | Eliminar ID 101 | Sin registro y cantidad 0 | cantidad=0;vacia=si | PASS |
| F06 | Mostrar recorridos | IDs 101 y 102 | Aparecen ambos | Se visualizaron IDs 101 y 102 | PASS |
| F07 | Filtrar por categoría | 1RES:101;2COM:102 | Solo ID 102 al filtrar 2COM | Solo aparece Comercial | PASS |
| F08 | Cargar datos de demostración | Lista vacia | 6 mediciones 101 a 106 | cantidad=6;IDs=101..106 | PASS |
| F09 | Registrar después de eliminar | Registrar 101;eliminar;registrar | Siguiente ID 102 | ID=102 | PASS |
| F10 | Opción inválida del menú | 15 / 4 | Opcion invalida.; Fin del programa. | Opcion invalida.; Fin del programa. | PASS |
| F11 | Salir del programa | 4 | Fin del programa. | Fin del programa. | PASS |
| V01 | Tiempo negativo | -5 min | Rechazado | rechazado | PASS |
| V02 | Tiempo igual a cero | 0 min | Rechazado | rechazado | PASS |
| V03 | Tiempo mayor al permitido | 121 min | Rechazado | rechazado | PASS |
| V04 | Tiempo mínimo | 1 min | Aceptado | ID 101;tiempo=1 | PASS |
| V05 | Tiempo máximo | 120 min | Aceptado | ID 101;tiempo=120 | PASS |
| V06 | Tiempo decimal | 12.5 min | Aceptado | tiempo=12.50 | PASS |
| V07 | Categoría inválida | codigo 4 | Rechazado | rechazado | PASS |
| V08 | Etiqueta vacía | etiqueta vacia | Rechazada | rechazada | PASS |
| V09 | Etiqueta muy larga | 41 caracteres | Rechazada | rechazada | PASS |
| V10 | Observación muy larga | 101 caracteres | Rechazada | rechazada | PASS |
| V11 | Observación vacía | observacion vacia | Aceptada | ID 101;observacion vacia | PASS |
| V12 | Clasificación límite inferior | 8 min | Esperado | esperado | PASS |
| V13 | Clasificación límite superior | 20 min | Esperado | esperado | PASS |
| E01 | Estadísticas generales | 6;8;20;24;12;14 | n6;media14;mediana13;desv6.32;bajo1;esperado4;alto1 | n=6;media=14;mediana=13;desv=6.32;1/4/1 | PASS |
| E02 | Estadísticas residenciales | 6;8 | n2;media7;mediana7;desv1;bajo1;esperado1 | n=2;media=7;mediana=7;desv=1;1/1/0 | PASS |
| E03 | Estadísticas comerciales | 20;24 | n2;media22;mediana22;desv2;esperado1;alto1 | n=2;media=22;mediana=22;desv=2;0/1/1 | PASS |
| E04 | Estadísticas universitarias | 12;14 | n2;media13;mediana13;desv1;esperado2 | n=2;media=13;mediana=13;desv=1;0/2/0 | PASS |
| E05 | Estadísticas sin registros | Lista vacia | Mensaje sin division por cero | mensaje sin calcular media | PASS |

## Pruebas adicionales (40)

| ID | Prueba | Datos | Esperado | Obtenido | Estado |
|---|---|---|---|---|---|
| A01 | Mediana con tres datos | 2;3;100 | 3 | 3.00 | PASS |
| A02 | Mediana con repetidos | 5;5;12;12 | 8.5 | 8.50 | PASS |
| A03 | Categoria con un dato | 1RES=14 | media/mediana14;desv0 | mediana=14;desv=0 | PASS |
| A04 | Categoria sin mediciones | Solo 1RES;consultar 2COM | Sin datos categoria | sin mediciones 2COM | PASS |
| A05 | ID despues de limpiar | insertar 101;limpiar;insertar | 102 | ID=102 | PASS |
| A06 | Modificacion invalida sin cambios | Modificar 101 con 121 min | No modifica nada | valor inicial intacto | PASS |
| A07 | ID no avanza con insercion invalida | 121 min;despues 10 min | Primer valido obtiene 101 | invalido=-1;valido=101 | PASS |
| A08 | Eliminar cabeza medio cola | 4 nodos;eliminar 101,103,104 | Solo 102 enlazado | solo ID 102 | PASS |
| A09 | Demo no se duplica | Cargar dos veces | Segunda carga rechazada | 6 registros;segunda carga rechazada | PASS |
| A10 | Demo no borra registros | Existe ID 101; intentar demo | Lista intacta | ID 101 original intacto | PASS |
| A11 | NaN rechazado | valor NaN | Invalido | rechazado | PASS |
| A12 | Infinito rechazado | valor +infinito | Invalido | rechazado | PASS |
| A13 | Umbrales cercanos | 7.9999;8;20;20.0001 | bajo;esperado;esperado;alto | bajo/esperado/esperado/alto | PASS |
| A14 | Repetidos en mediana filtrada | 1RES:6,6,8;2COM:100 | mediana 1RES=6 | 6.00 | PASS |
| A15 | Porcentajes exactos | 3 bajos;0 esperados | 100 por ciento | 100.00% | PASS |
| A16 | Lista de 100 registros | 100 valores alternos 2 y 120 | media y mediana 61 | n=100;media=61;mediana=61 | PASS |
| A17 | Eliminar ID inexistente | Lista con 101;eliminar 999 | Sin alteracion | cantidad=1 | PASS |
| A18 | Busquedas vacias | Lista vacia;ID 101 | nullptr | nullptr | PASS |
| A19 | Mediana aleatoria contrastada | 80 conjuntos de datos | Coincide con ordenacion de referencia | 80 grupos correctos | PASS |
| A20 | Limites de texto UTF-8 | 40 y 41 caracteres acentuados | 40 si;41 no | 40 aceptados;41 rechazados | PASS |
| A21 | Etiqueta con solo espacios | etiqueta con espacios y tabuladores | Rechazada sin consumir ID | Rechazada;primer ID valido=101 | PASS |
| A22 | Alineacion de etiqueta de 40 caracteres | Etiqueta de 40 letras | Categoria en columna separada | Etiqueta de 40;dos espacios antes de categoria | PASS |
| C01 | Registro y busqueda de punta a punta | 1 / 1 / Residencial prueba / 1RES / 12 / Normal / 4 / 2 | registrada correctamente con ID 101; Residencial prueba; 12.00; Fin del programa. | registrada correctamente con ID 101; Residencial prueba; 12.00; Fin del programa. | PASS |
| C02 | Entrada de tiempo negativa corregida | 1 / 1 / X / 1RES / -5 / 12 /  / 4 | Tiempo invalido; registrada correctamente con ID 101 | Tiempo invalido; registrada correctamente con ID 101 | PASS |
| C03 | Categoria invalida y nueva entrada | 1 / 1 / X / 4 / 1RES / 12 /  / 4 | Categoria invalida; registrada correctamente con ID 101 | Categoria invalida; registrada correctamente con ID 101 | PASS |
| C04 | Etiqueta vacia corregida | 1 / 1 /  / X / 1RES / 12 /  / 4 | Etiqueta invalida; registrada correctamente con ID 101 | Etiqueta invalida; registrada correctamente con ID 101 | PASS |
| C05 | Observacion de 101 caracteres corregida | 1 / 1 / X / 1RES / 12 / xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx /  / 4 | Observacion invalida; registrada correctamente con ID 101 | Observacion invalida; registrada correctamente con ID 101 | PASS |
| C06 | Tiempo decimal con coma | 1 / 1 / X / 1RES / 12,5 /  / 4 / 2 | registrada correctamente con ID 101; 12.50 | registrada correctamente con ID 101; 12.50 | PASS |
| C07 | Carga y estadisticas generales en consola | 3 / 2 / 4 / 1 / 3 / 5 / 4 | Se cargaron 6; Cantidad de mediciones: 6; Media: 14.00; Mediana: 13.00; Desviacion estandar poblacional: 6.32; Bajos: 1 (16.67%); Esperados: 4 (66.67%); Altos: 1 (16.67%) | Se cargaron 6; Cantidad de mediciones: 6; Media: 14.00; Mediana: 13.00; Desviacion estandar poblacional: 6.32; Bajos: 1 (16.67%); Esperados: 4 (66.67%); Altos: 1 (16.67%) | PASS |
| C08 | Estadisticas comerciales en consola | 3 / 2 / 4 / 2 / 2COM / 3 / 5 / 4 | Comercial (2COM); Cantidad de mediciones: 2; Media: 22.00; Mediana: 22.00; Desviacion estandar poblacional: 2.00; Bajos: 0 (0.00%); Esperados: 1 (50.00%); Altos: 1 (50.00%) | Comercial (2COM); Cantidad de mediciones: 2; Media: 22.00; Mediana: 22.00; Desviacion estandar poblacional: 2.00; Bajos: 0 (0.00%); Esperados: 1 (50.00%); Altos: 1 (50.00%) | PASS |
| C09 | Demo no borra recorrido previo | 1 / 1 / Original / 1RES / 10 /  / 4 / 3 | No se cargaron datos: la lista debe estar vacia.; Original | No se cargaron datos: la lista debe estar vacia.; Original | PASS |
| C10 | ID despues de eliminar en consola | 1 / 1 / X / 1RES / 10 /  / 3 / 101 | registrada correctamente con ID 101; eliminada correctamente; registrada correctamente con ID 102 | registrada correctamente con ID 101; eliminada correctamente; registrada correctamente con ID 102 | PASS |
| C11 | Modificacion en consola conserva ID | 1 / 1 / X / 1RES / 10 /  / 2 / 101 | Medicion 101 modificada correctamente; Y; Comercial (2COM); 18.00 | Medicion 101 modificada correctamente; Y; Comercial (2COM); 18.00 | PASS |
| C12 | Estadisticas sin datos en consola | 2 / 4 / 1 / 3 / 5 / 4 | Cantidad de mediciones: 0; No existen mediciones para calcular estadisticas. | Cantidad de mediciones: 0; No existen mediciones para calcular estadisticas. | PASS |
| C13 | Entrada no numerica en menu | abc / 4 | Opcion invalida.; Fin del programa. | Opcion invalida.; Fin del programa. | PASS |
| C14 | Filtrado en consola | 3 / 2 / 3 / 2COM / 5 / 4 | Recorrido comercial 1; Recorrido comercial 2 | Recorrido comercial 1; Recorrido comercial 2 | PASS |
| C15 | Submenus con vuelta a principal | 1 / 4 / 2 / 5 / 4 | === Gestion ===; === Consulta y analisis ===; Fin del programa. | === Gestion ===; === Consulta y analisis ===; Fin del programa. | PASS |
| C16 | ID inexistente desde consola | 2 / 1 / 999 / 5 / 4 | No existe una medicion con el ID 999. | No existe una medicion con el ID 999. | PASS |
| C17 | Numeros y textos invalidos de ID | 2 / 1 / abc / -5 / 999 / 5 / 4 | Identificador invalido; No existe una medicion con el ID 999. | Identificador invalido; No existe una medicion con el ID 999. | PASS |
| C18 | EOF finaliza sin bloqueo | EOF | Codigo 0 y finalizacion | codigo=0;fin=True | PASS |

## Notas sobre el alcance de esta auditoría

- Las comprobaciones enumeradas fueron ejecutadas en Linux; no constituyen prueba en Windows ni sustituyen la sustentación individual.
- Las categorías y umbrales son los establecidos por el equipo en Notion: 1RES, 2COM, 3UNI; bajo <8, esperado 8 a 20, alto >20 minutos.
- Los seis tiempos de demostración son 6, 8, 20, 24, 12 y 14 minutos.
- Los registros en Notion no han sido modificados. No creen 29 registros nuevos: completen las filas existentes y anexen la evidencia.
- No se puede certificar ausencia absoluta de fallos con un conjunto finito de pruebas.
- La implementación base procede del repositorio de Alejo; las correcciones y pruebas automatizadas recibieron asistencia de IA y deben documentarse en Notion.
