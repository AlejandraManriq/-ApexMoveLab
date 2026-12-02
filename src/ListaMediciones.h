#pragma once

#include <string>
#include "Medicion.h"
#include "Reglas.h"

class ListaMediciones {
private:
    Medicion* cabeza;
    int cantidad;
    int siguienteId;
    const Reglas& reglas;

    void liberarNodos();
    bool coincideConCategoria(const Medicion& medicion, const std::string& categoria) const;
    void imprimirEncabezado() const;
    void imprimirMedicion(const Medicion& medicion) const;
    double obtenerValorOrdenado(std::string categoria, int posicion) const;

public:
    explicit ListaMediciones(const Reglas& reglas);
    ~ListaMediciones();
    ListaMediciones(const ListaMediciones&) = delete;
    ListaMediciones& operator=(const ListaMediciones&) = delete;

    int insertarMedicion(const std::string& etiqueta, const std::string& categoria,
                        double valorMedido, const std::string& observacion);
    bool existeIdentificador(int id) const;
    const Medicion* buscarPorIdentificador(int id) const;
    bool modificarMedicion(int id, const std::string& etiqueta, const std::string& categoria,
                           double valorMedido, const std::string& observacion);
    bool eliminarMedicion(int id);

    void mostrarTodasLasMediciones() const;
    void mostrarMedicionesPorCategoria(const std::string& categoria) const;
    void mostrarMedicion(int id) const;

    int contarMediciones(const std::string& categoria) const;
    double calcularMedia(const std::string& categoria) const;
    double calcularMediana(const std::string& categoria) const;
    double calcularMinimo(const std::string& categoria) const;
    double calcularMaximo(const std::string& categoria) const;
    double calcularDesviacionEstandarPoblacional(const std::string& categoria) const;
    int contarMedicionesBajas(const std::string& categoria) const;
    int contarMedicionesEsperadas(const std::string& categoria) const;
    int contarMedicionesAltas(const std::string& categoria) const;
    double calcularPorcentaje(int cantidadNivel, int total) const;
    void generarReporteEstadistico(const std::string& categoria) const;
    bool cargarDatosDemostracion();

    bool estaVacia() const;
    int obtenerCantidad() const;
    int obtenerSiguienteId() const;
    void limpiar();
};
