#pragma once

#include <string>

class Reglas {
public:
    double getTiempoMin() const;
    double getTiempoMax() const;
    double getDistancia() const;
    int getCaracterMinEtiqueta() const;
    int getCaracterMaxEtiqueta() const;
    int getCaracterMaxObservacion() const;
    std::string getUnidadTiempo() const;
    std::string getUnidadDistancia() const;
    std::string getMedioTransporte() const;

    bool esTiempoMedidoValido(double valor) const;
    bool esEtiquetaValida(const std::string& valor) const;
    bool esCategoriaValida(const std::string& valor) const;
    bool esObservacionValida(const std::string& valor) const;
    std::string obtenerNombreCategoria(const std::string& codigo) const;
    std::string clasificarNivel(double valor) const;
    void imprimirCategorias() const;
};
