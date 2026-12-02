#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include "ListaMediciones.h"
#include "Reglas.h"

using namespace std;

string recortar(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

bool leerTexto(const string& mensaje, string& valor) {
    cout << mensaje;
    if (!getline(cin, valor)) return false;
    valor = recortar(valor);
    return true;
}

bool convertirEntero(const string& texto, int& resultado) {
    try {
        size_t fin = 0;
        int numero = stoi(texto, &fin);
        if (fin != texto.size()) return false;
        resultado = numero;
        return true;
    } catch (...) {
        return false;
    }
}

bool convertirDecimal(string texto, double& resultado) {
    replace(texto.begin(), texto.end(), ',', '.');
    try {
        size_t fin = 0;
        double numero = stod(texto, &fin);
        if (fin != texto.size()) return false;
        resultado = numero;
        return true;
    } catch (...) {
        return false;
    }
}

bool solicitarOpcion(int& opcion) {
    string texto;
    if (!leerTexto("Opcion: ", texto)) return false;
    if (!convertirEntero(texto, opcion)) opcion = numeric_limits<int>::min();
    return true;
}

bool solicitarIdentificador(int& id, const string& mensaje) {
    string texto;
    while (true) {
        if (!leerTexto(mensaje, texto)) return false;
        if (convertirEntero(texto, id) && id > 0) return true;
        cout << "Identificador invalido. Ingrese un numero entero positivo.\n";
    }
}

bool solicitarEtiqueta(const Reglas& reglas, string& etiqueta) {
    while (true) {
        if (!leerTexto("Etiqueta (1 a 40 caracteres): ", etiqueta)) return false;
        if (reglas.esEtiquetaValida(etiqueta)) return true;
        cout << "Etiqueta invalida: debe tener entre 1 y 40 caracteres.\n";
    }
}

bool solicitarCategoria(const Reglas& reglas, string& categoria) {
    reglas.imprimirCategorias();
    while (true) {
        if (!leerTexto("Categoria (codigo): ", categoria)) return false;
        for (char& caracter : categoria) {
            caracter = static_cast<char>(toupper(static_cast<unsigned char>(caracter)));
        }
        if (reglas.esCategoriaValida(categoria)) return true;
        cout << "Categoria invalida: use 1RES, 2COM o 3UNI.\n";
    }
}

bool solicitarValorMedido(const Reglas& reglas, double& valor) {
    string texto;
    while (true) {
        if (!leerTexto("Tiempo del recorrido en minutos (1 a 120): ", texto)) return false;
        if (convertirDecimal(texto, valor) && reglas.esTiempoMedidoValido(valor)) return true;
        cout << "Tiempo invalido: ingrese un valor entre 1 y 120 minutos.\n";
    }
}

bool solicitarObservacion(const Reglas& reglas, string& observacion) {
    while (true) {
        if (!leerTexto("Observacion (opcional, maximo 100 caracteres): ", observacion)) return false;
        if (reglas.esObservacionValida(observacion)) return true;
        cout << "Observacion invalida: maximo 100 caracteres.\n";
    }
}

bool solicitarDatos(const Reglas& reglas, string& etiqueta, string& categoria,
                    double& valor, string& observacion) {
    return solicitarEtiqueta(reglas, etiqueta)
        && solicitarCategoria(reglas, categoria)
        && solicitarValorMedido(reglas, valor)
        && solicitarObservacion(reglas, observacion);
}

void accionRegistrarMedicion(ListaMediciones& lista, const Reglas& reglas) {
    string etiqueta, categoria, observacion;
    double tiempo = 0.0;
    if (!solicitarDatos(reglas, etiqueta, categoria, tiempo, observacion)) return;
    int id = lista.insertarMedicion(etiqueta, categoria, tiempo, observacion);
    if (id == -1) cout << "No se pudo registrar la medicion. Revise los datos.\n";
    else cout << "Medicion registrada correctamente con ID " << id << ".\n";
}

void accionBuscarMedicion(const ListaMediciones& lista) {
    int id = 0;
    if (solicitarIdentificador(id, "ID de la medicion a buscar: ")) lista.mostrarMedicion(id);
}

void accionModificarMedicion(ListaMediciones& lista, const Reglas& reglas) {
    int id = 0;
    if (!solicitarIdentificador(id, "ID de la medicion a modificar: ")) return;
    if (!lista.existeIdentificador(id)) {
        cout << "No existe una medicion con el ID " << id << ".\n";
        return;
    }
    cout << "Datos actuales:\n";
    lista.mostrarMedicion(id);
    string etiqueta, categoria, observacion;
    double tiempo = 0.0;
    if (!solicitarDatos(reglas, etiqueta, categoria, tiempo, observacion)) return;
    if (lista.modificarMedicion(id, etiqueta, categoria, tiempo, observacion)) {
        cout << "Medicion " << id << " modificada correctamente.\n";
    } else {
        cout << "No se pudo modificar la medicion.\n";
    }
}

void accionEliminarMedicion(ListaMediciones& lista) {
    int id = 0;
    if (!solicitarIdentificador(id, "ID de la medicion a eliminar: ")) return;
    if (lista.eliminarMedicion(id)) cout << "Medicion " << id << " eliminada correctamente.\n";
    else cout << "No existe una medicion con el ID " << id << ".\n";
}

void accionMostrarPorCategoria(const ListaMediciones& lista, const Reglas& reglas) {
    string categoria;
    if (solicitarCategoria(reglas, categoria)) lista.mostrarMedicionesPorCategoria(categoria);
}

void accionCargarDatosDemostracion(ListaMediciones& lista) {
    if (!lista.cargarDatosDemostracion()) {
        cout << "No se cargaron datos: la lista debe estar vacia.\n";
        return;
    }
    cout << "Se cargaron 6 recorridos de demostracion.\n";
}

void mostrarMenuPrincipal() {
    cout << "\n=== APEX Move ===\n";
    cout << "1. Gestion de mediciones\n";
    cout << "2. Consulta y analisis\n";
    cout << "3. Cargar datos de demostracion\n";
    cout << "4. Salir\n";
}

void mostrarSubmenuGestion() {
    cout << "\n=== Gestion ===\n";
    cout << "1. Registrar medicion\n";
    cout << "2. Modificar medicion\n";
    cout << "3. Eliminar medicion\n";
    cout << "4. Volver al menu principal\n";
}

void mostrarSubmenuConsulta() {
    cout << "\n=== Consulta y analisis ===\n";
    cout << "1. Buscar por identificador\n";
    cout << "2. Mostrar todas las mediciones\n";
    cout << "3. Mostrar mediciones por categoria\n";
    cout << "4. Generar estadisticas\n";
    cout << "5. Volver al menu principal\n";
}

void mostrarSubmenuEstadisticas() {
    cout << "\n=== Estadisticas ===\n";
    cout << "1. Estadisticas generales\n";
    cout << "2. Estadisticas por categoria\n";
    cout << "3. Volver a consulta y analisis\n";
}

void menuGestion(ListaMediciones& lista, const Reglas& reglas) {
    int opcion = 0;
    do {
        mostrarSubmenuGestion();
        if (!solicitarOpcion(opcion)) return;
        switch (opcion) {
            case 1: accionRegistrarMedicion(lista, reglas); break;
            case 2: accionModificarMedicion(lista, reglas); break;
            case 3: accionEliminarMedicion(lista); break;
            case 4: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 4);
}

void menuEstadisticas(const ListaMediciones& lista, const Reglas& reglas) {
    int opcion = 0;
    do {
        mostrarSubmenuEstadisticas();
        if (!solicitarOpcion(opcion)) return;
        switch (opcion) {
            case 1: lista.generarReporteEstadistico("Todas"); break;
            case 2: {
                string categoria;
                if (solicitarCategoria(reglas, categoria)) lista.generarReporteEstadistico(categoria);
                break;
            }
            case 3: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 3);
}

void menuConsulta(ListaMediciones& lista, const Reglas& reglas) {
    int opcion = 0;
    do {
        mostrarSubmenuConsulta();
        if (!solicitarOpcion(opcion)) return;
        switch (opcion) {
            case 1: accionBuscarMedicion(lista); break;
            case 2: lista.mostrarTodasLasMediciones(); break;
            case 3: accionMostrarPorCategoria(lista, reglas); break;
            case 4: menuEstadisticas(lista, reglas); break;
            case 5: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 5);
}

int main() {
    Reglas reglas;
    ListaMediciones lista(reglas);
    int opcion = 0;
    do {
        mostrarMenuPrincipal();
        if (!solicitarOpcion(opcion)) break;
        switch (opcion) {
            case 1: menuGestion(lista, reglas); break;
            case 2: menuConsulta(lista, reglas); break;
            case 3: accionCargarDatosDemostracion(lista); break;
            case 4: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 4);
    cout << "Fin del programa.\n";
    return 0;
}
