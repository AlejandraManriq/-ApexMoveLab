# UML actualizado — estado del código entregado

El diagrama previo del equipo usaba `Nodo`, `ListaMediciones` y una clase `Main`. El repositorio real de Alejo ya usaba `Medicion`, `ListaMediciones` y `Reglas`, además de funciones globales para el menú. Esta entrega conserva esa organización existente y ajusta sus relaciones y atributos.

```mermaid
classDiagram
    class Medicion {
      -const int identificador
      -string etiqueta
      -string categoria
      -double valorMedido
      -string observacion
      -Medicion* siguiente
      +getIdentificador() int
      +getEtiqueta() string
      +getCategoria() string
      +getValorMedido() double
      +getObservacion() string
      +getSiguiente() Medicion*
      +setEtiqueta(valor) void
      +setCategoria(valor) void
      +setValorMedido(valor) void
      +setObservacion(valor) void
      +setSiguiente(siguiente) void
    }
    class ListaMediciones {
      -Medicion* cabeza
      -int cantidad
      -int siguienteId
      -const Reglas& reglas
      +insertarMedicion(...) int
      +buscarPorIdentificador(id) const Medicion*
      +modificarMedicion(...) bool
      +eliminarMedicion(id) bool
      +mostrarTodasLasMediciones() void
      +mostrarMedicionesPorCategoria(categoria) void
      +contarMediciones(categoria) int
      +calcularMedia(categoria) double
      +calcularMediana(categoria) double
      +calcularMinimo(categoria) double
      +calcularMaximo(categoria) double
      +calcularDesviacionEstandarPoblacional(categoria) double
      +generarReporteEstadistico(categoria) void
      +cargarDatosDemostracion() bool
      +limpiar() void
    }
    class Reglas {
      +esEtiquetaValida(etiqueta) bool
      +esCategoriaValida(categoria) bool
      +esTiempoMedidoValido(tiempo) bool
      +esObservacionValida(observacion) bool
      +obtenerNombreCategoria(codigo) string
      +clasificarNivel(tiempo) string
    }
    ListaMediciones "1" *-- "0..*" Medicion : administra
    Medicion "1" --> "0..1" Medicion : siguiente
    ListaMediciones ..> Reglas : valida
```

`main()` es una función global de `ApexMoveLab.cpp`, no un método de una clase. Controla los submenús con `do-while` y `switch-case` y usa una instancia de `ListaMediciones` y otra de `Reglas`.

La relación de composición supone que la lista es responsable de liberar todos los nodos. La referencia `reglas` existe durante la vida de la lista: en `main()`, `Reglas reglas;` se crea antes que `ListaMediciones lista(reglas);`.

El método `buscarPorIdentificador` expone un apuntador de solo lectura (`const Medicion*`) al exterior. La modificación controlada se realiza mediante `modificarMedicion`.
