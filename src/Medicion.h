#pragma once

#include <string>

class Medicion {
private:
    const int identificador;
    std::string etiqueta;
    std::string categoria;
    double valorMedido;
    std::string observacion;
    Medicion* siguiente;

public:
    Medicion(int identificador, const std::string& etiqueta,
             const std::string& categoria, double valorMedido,
             const std::string& observacion);

    int getIdentificador() const;
    const std::string& getEtiqueta() const;
    const std::string& getCategoria() const;
    double getValorMedido() const;
    const std::string& getObservacion() const;
    Medicion* getSiguiente() const;

    void setEtiqueta(const std::string& etiqueta);
    void setCategoria(const std::string& categoria);
    void setValorMedido(double valorMedido);
    void setObservacion(const std::string& observacion);
    void setSiguiente(Medicion* siguiente);
};
