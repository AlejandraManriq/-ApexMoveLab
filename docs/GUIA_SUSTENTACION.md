# Guía para explicar ÁPEX Move en la sustentación

## ¿Qué hace el programa?

Registra tiempos simulados de recorridos urbanos de 2 km realizados en automóvil particular. Organiza cada recorrido en tres categorías, permite buscar, modificar, eliminar y consultar y calcula estadísticas descriptivas.

## ¿Qué es una lista simplemente ligada?

Es una estructura formada por nodos. Cada nodo guarda una medición y un apuntador (`siguiente`) que indica dónde está el próximo. `cabeza` señala al primer nodo y el último tiene `siguiente == nullptr`. No se utiliza `vector` para almacenar registros.

## ¿Cuáles son las clases?

- `Medicion`: contiene identificador, etiqueta, categoría, tiempo, observación y enlace a la siguiente medición. El identificador es constante.
- `ListaMediciones`: administra `cabeza`, `cantidad`, `siguienteId`, nodos, consultas, cambios, eliminación y cálculos.
- `Reglas`: comprueba entradas y define las categorías y umbrales.
- `main()`: función global que presenta los menús; usa `do-while` para repetir y `switch-case` para elegir opciones.

## ¿Cómo se inserta un nodo?

Se comprueban los datos; si son inválidos se devuelve -1 y el contador de ID no avanza. Si son válidos se crea `new Medicion(...)` con `siguienteId`. Si la lista está vacía, `cabeza` apunta al nuevo nodo; si no, se recorre hasta el último nodo y se cambia su apuntador `siguiente`. Luego `cantidad` aumenta uno y `siguienteId` también.

## ¿Cómo se busca una medición?

Se empieza desde `cabeza`. Mientras el nodo actual no sea `nullptr`, se compara su identificador con el solicitado. Si coincide se devuelve el nodo; si no se avanza al siguiente. Si se llega al final se devuelve `nullptr`.

## ¿Cómo funciona modificar?

Valida todos los datos nuevos, localiza el nodo por su ID y cambia etiqueta, categoría, tiempo y observación. Nunca cambia el identificador. Si los datos son inválidos, deja el registro original intacto.

## ¿Cómo funciona eliminar?

Recorre hasta encontrar el ID, manteniendo una referencia al nodo anterior. Si es el primero, actualiza `cabeza`. Si está en el medio o al final, conecta el anterior con el siguiente. Libera memoria con `delete`, reduce `cantidad`, pero **no** reduce ni reinicia `siguienteId`.

## ¿Cómo se calcula cada estadística?

- Cantidad: recorre la lista y cuenta nodos de la categoría elegida.
- Media: suma los tiempos del conjunto seleccionado y divide por su cantidad.
- Mediana: obtiene el valor de la posición central en orden numérico mediante recorridos anidados de la LSL. Para cada tiempo candidato cuenta cuántos son menores e iguales. No necesita copiar ni ordenar los nodos. Si hay una cantidad par, promedia las dos posiciones centrales.
- Mínimo y máximo: recorre la lista manteniendo el menor y mayor valor observado.
- Desviación poblacional: calcula la media; después suma `(tiempo - media)^2`, divide entre `N` y aplica raíz cuadrada.
- Clasificación: bajo `<8`, esperado `8–20` inclusive, alto `>20`.
- Porcentaje: `100 * cantidadDelNivel / cantidadTotal`.

## ¿Por qué no usar vector para la mediana?

El profesor requiere que las estadísticas se calculen recorriendo la lista simplemente ligada sin arreglos auxiliares ni funciones de biblioteca que hagan los cálculos automáticamente. La mediana se resuelve con comparaciones entre nodos y recorridos repetidos; es menos rápida en listas muy grandes (aprox. O(n²)), pero respeta esa restricción.

## ¿Qué pasa con una lista vacía?

Los reportes muestran un mensaje y no intentan dividir entre cero. Buscar o eliminar devuelve que no existe el identificador. La demostración se puede cargar solo si no hay registros.

## ¿Por qué los ID no se reutilizan?

Porque `siguienteId` pertenece a la lista y aumenta solo cuando se registra exitosamente. Eliminar un nodo no lo modifica. Por ejemplo: registrar 101, eliminar 101, registrar otro recorrido produce 102.

## ¿Por qué la demostración tiene seis recorridos?

Permite comprobar números conocidos: tiempos `6,8,20,24,12,14`, media general 14, mediana 13 y desviación poblacional aprox. 6.32. De esta manera se contrastan resultados esperados contra resultados reales.

## ¿Cómo se desarrollaron las pruebas?

Se prepararon 29 pruebas en Notion antes de programar completamente: 11 de funcionamiento, 13 de validación y 5 de estadísticas. La nueva versión ejecuta esas 29 y otras 38 comprobaciones. Las pruebas automatizadas no sustituyen la ejecución en el computador del curso y las capturas reales de consola.

## ¿Qué partes de la fase 2 se pueden reutilizar?

Las reglas, ejemplos, casos de prueba, responsabilidades de clases y algoritmos. La fase 2 cambia a Java, por lo que los apuntadores y la gestión manual de memoria deben adaptarse a las referencias y estructuras requeridas por esa fase.
