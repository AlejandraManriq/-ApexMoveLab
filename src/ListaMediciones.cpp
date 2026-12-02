#include "ListaMediciones.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

ListaMediciones::ListaMediciones(const Reglas& reglas)
    : cabeza(nullptr), cantidad(0), siguienteId(101), reglas(reglas) {}

ListaMediciones::~ListaMediciones() {
    liberarNodos();
}

int ListaMediciones::insertarMedicion(const string& etiqueta, const string& categoria,
                                     double valorMedido, const string& observacion) {
    if (!reglas.esEtiquetaValida(etiqueta) || !reglas.esCategoriaValida(categoria)
        || !reglas.esTiempoMedidoValido(valorMedido)
        || !reglas.esObservacionValida(observacion)) {
        return -1;
    }

    Medicion* nuevo = new Medicion(siguienteId, etiqueta, categoria, valorMedido, observacion);
    if (cabeza == nullptr) {
        cabeza = nuevo;
    } else {
        Medicion* actual = cabeza;
        while (actual->getSiguiente() != nullptr) {
            actual = actual->getSiguiente();
        }
        actual->setSiguiente(nuevo);
    }
    ++cantidad;
    return siguienteId++;
}

bool ListaMediciones::existeIdentificador(int id) const {
    return buscarPorIdentificador(id) != nullptr;
}

const Medicion* ListaMediciones::buscarPorIdentificador(int id) const {
    const Medicion* actual = cabeza;
    while (actual != nullptr) {
        if (actual->getIdentificador() == id) return actual;
        actual = actual->getSiguiente();
    }
    return nullptr;
}

bool ListaMediciones::modificarMedicion(int id, const string& etiqueta,
                                      const string& categoria, double valorMedido,
                                      const string& observacion) {
    if (!reglas.esEtiquetaValida(etiqueta) || !reglas.esCategoriaValida(categoria)
        || !reglas.esTiempoMedidoValido(valorMedido)
        || !reglas.esObservacionValida(observacion)) {
        return false;
    }

    Medicion* actual = cabeza;
    while (actual != nullptr && actual->getIdentificador() != id) {
        actual = actual->getSiguiente();
    }
    if (actual == nullptr) return false;
    actual->setEtiqueta(etiqueta);
    actual->setCategoria(categoria);
    actual->setValorMedido(valorMedido);
    actual->setObservacion(observacion);
    return true;
}

bool ListaMediciones::eliminarMedicion(int id) {
    Medicion* anterior = nullptr;
    Medicion* actual = cabeza;
    while (actual != nullptr && actual->getIdentificador() != id) {
        anterior = actual;
        actual = actual->getSiguiente();
    }
    if (actual == nullptr) return false;
    if (anterior == nullptr) {
        cabeza = actual->getSiguiente();
    } else {
        anterior->setSiguiente(actual->getSiguiente());
    }
    delete actual;
    --cantidad;
    return true;
}

void ListaMediciones::imprimirEncabezado() const {
    cout << left << setw(7) << "ID" << setw(42) << "Etiqueta"
         << setw(23) << "Categoria" << setw(16) << "Tiempo (min)"
         << "Observacion\n";
}

void ListaMediciones::imprimirMedicion(const Medicion& medicion) const {
    string categoria = reglas.obtenerNombreCategoria(medicion.getCategoria())
                       + " (" + medicion.getCategoria() + ")";
    cout << left << setw(7) << medicion.getIdentificador()
         << setw(42) << medicion.getEtiqueta()
         << setw(23) << categoria
         << setw(16) << fixed << setprecision(2) << medicion.getValorMedido()
         << medicion.getObservacion() << '\n';
}

void ListaMediciones::mostrarTodasLasMediciones() const {
    if (estaVacia()) {
        cout << "No hay mediciones registradas.\n";
        return;
    }
    imprimirEncabezado();
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        imprimirMedicion(*actual);
    }
}

void ListaMediciones::mostrarMedicionesPorCategoria(const string& categoria) const {
    if (estaVacia()) {
        cout << "No hay mediciones registradas.\n";
        return;
    }
    bool hay = false;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)) {
            if (!hay) imprimirEncabezado();
            imprimirMedicion(*actual);
            hay = true;
        }
    }
    if (!hay) cout << "No hay mediciones para la categoria " << categoria << ".\n";
}

void ListaMediciones::mostrarMedicion(int id) const {
    const Medicion* medicion = buscarPorIdentificador(id);
    if (medicion == nullptr) {
        cout << "No existe una medicion con el ID " << id << ".\n";
        return;
    }
    imprimirEncabezado();
    imprimirMedicion(*medicion);
}

bool ListaMediciones::coincideConCategoria(const Medicion& medicion, const string& categoria) const {
    return categoria == "Todas" || medicion.getCategoria() == categoria;
}

int ListaMediciones::contarMediciones(const string& categoria) const {
    int total = 0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)) ++total;
    }
    return total;
}

double ListaMediciones::calcularMedia(const string& categoria) const {
    double suma = 0.0;
    int total = 0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)) {
            suma += actual->getValorMedido();
            ++total;
        }
    }
    return total == 0 ? 0.0 : suma / total;
}

double ListaMediciones::obtenerValorOrdenado(string categoria, int posicion) const {
    for (const Medicion* candidato = cabeza; candidato != nullptr;
         candidato = candidato->getSiguiente()) {
        if (!coincideConCategoria(*candidato, categoria)) continue;
        int menores = 0;
        int iguales = 0;
        double valor = candidato->getValorMedido();
        for (const Medicion* otro = cabeza; otro != nullptr; otro = otro->getSiguiente()) {
            if (!coincideConCategoria(*otro, categoria)) continue;
            if (otro->getValorMedido() < valor) ++menores;
            if (otro->getValorMedido() == valor) ++iguales;
        }
        if (menores <= posicion && posicion < menores + iguales) return valor;
    }
    return 0.0;
}

double ListaMediciones::calcularMediana(const string& categoria) const {
    int total = contarMediciones(categoria);
    if (total == 0) return 0.0;
    if (total % 2 != 0) return obtenerValorOrdenado(categoria, total / 2);
    return (obtenerValorOrdenado(categoria, total / 2 - 1)
            + obtenerValorOrdenado(categoria, total / 2)) / 2.0;
}

double ListaMediciones::calcularMinimo(const string& categoria) const {
    bool hay = false;
    double menor = 0.0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)) {
            if (!hay || actual->getValorMedido() < menor) menor = actual->getValorMedido();
            hay = true;
        }
    }
    return menor;
}

double ListaMediciones::calcularMaximo(const string& categoria) const {
    bool hay = false;
    double mayor = 0.0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)) {
            if (!hay || actual->getValorMedido() > mayor) mayor = actual->getValorMedido();
            hay = true;
        }
    }
    return mayor;
}

double ListaMediciones::calcularDesviacionEstandarPoblacional(const string& categoria) const {
    int total = contarMediciones(categoria);
    if (total == 0) return 0.0;
    double media = calcularMedia(categoria);
    double suma = 0.0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (!coincideConCategoria(*actual, categoria)) continue;
        double diferencia = actual->getValorMedido() - media;
        suma += diferencia * diferencia;
    }
    return sqrt(suma / total);
}

int ListaMediciones::contarMedicionesBajas(const string& categoria) const {
    int total = 0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)
            && reglas.clasificarNivel(actual->getValorMedido()) == "bajo") ++total;
    }
    return total;
}

int ListaMediciones::contarMedicionesEsperadas(const string& categoria) const {
    int total = 0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)
            && reglas.clasificarNivel(actual->getValorMedido()) == "esperado") ++total;
    }
    return total;
}

int ListaMediciones::contarMedicionesAltas(const string& categoria) const {
    int total = 0;
    for (const Medicion* actual = cabeza; actual != nullptr; actual = actual->getSiguiente()) {
        if (coincideConCategoria(*actual, categoria)
            && reglas.clasificarNivel(actual->getValorMedido()) == "alto") ++total;
    }
    return total;
}

double ListaMediciones::calcularPorcentaje(int cantidadNivel, int total) const {
    return total <= 0 ? 0.0 : (100.0 * cantidadNivel) / total;
}

void ListaMediciones::generarReporteEstadistico(const string& categoria) const {
    int total = contarMediciones(categoria);
    cout << "\n=== APEX Move - Reporte estadistico ===\n";
    cout << "Categoria analizada: ";
    if (categoria == "Todas") cout << "Todas las categorias\n";
    else cout << reglas.obtenerNombreCategoria(categoria) << " (" << categoria << ")\n";
    cout << "Unidad: minutos (min)\n";
    cout << "Cantidad de mediciones: " << total << '\n';
    if (total == 0) {
        cout << "No existen mediciones para calcular estadisticas.\n";
        return;
    }
    cout << fixed << setprecision(2);
    cout << "Media: " << calcularMedia(categoria) << '\n';
    cout << "Mediana: " << calcularMediana(categoria) << '\n';
    cout << "Minimo: " << calcularMinimo(categoria) << '\n';
    cout << "Maximo: " << calcularMaximo(categoria) << '\n';
    cout << "Desviacion estandar poblacional: "
         << calcularDesviacionEstandarPoblacional(categoria) << '\n';
    int bajos = contarMedicionesBajas(categoria);
    int esperados = contarMedicionesEsperadas(categoria);
    int altos = contarMedicionesAltas(categoria);
    cout << "Bajos: " << bajos << " (" << calcularPorcentaje(bajos, total) << "%)\n";
    cout << "Esperados: " << esperados << " (" << calcularPorcentaje(esperados, total) << "%)\n";
    cout << "Altos: " << altos << " (" << calcularPorcentaje(altos, total) << "%)\n";
}

bool ListaMediciones::cargarDatosDemostracion() {
    if (!estaVacia()) return false;
    insertarMedicion("Recorrido residencial 1", "1RES", 6.0, "Poco trafico");
    insertarMedicion("Recorrido residencial 2", "1RES", 8.0, "Trafico normal");
    insertarMedicion("Recorrido comercial 1", "2COM", 20.0, "Trafico moderado");
    insertarMedicion("Recorrido comercial 2", "2COM", 24.0, "Congestion vehicular");
    insertarMedicion("Recorrido universitario 1", "3UNI", 12.0, "Trafico normal");
    insertarMedicion("Recorrido universitario 2", "3UNI", 14.0, "Hora de entrada");
    return true;
}

bool ListaMediciones::estaVacia() const { return cabeza == nullptr; }
int ListaMediciones::obtenerCantidad() const { return cantidad; }
int ListaMediciones::obtenerSiguienteId() const { return siguienteId; }

void ListaMediciones::liberarNodos() {
    Medicion* actual = cabeza;
    while (actual != nullptr) {
        Medicion* siguiente = actual->getSiguiente();
        delete actual;
        actual = siguiente;
    }
    cabeza = nullptr;
    cantidad = 0;
}

void ListaMediciones::limpiar() {
    liberarNodos();
}
