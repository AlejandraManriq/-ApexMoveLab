#include "Medicion.h"

Medicion::Medicion(int identificador, const std::string& etiqueta,
                   const std::string& categoria, double valorMedido,
                   const std::string& observacion)
    : identificador(identificador), etiqueta(etiqueta), categoria(categoria),
      valorMedido(valorMedido), observacion(observacion), siguiente(nullptr) {}

int Medicion::getIdentificador() const { return identificador; }
const std::string& Medicion::getEtiqueta() const { return etiqueta; }
const std::string& Medicion::getCategoria() const { return categoria; }
double Medicion::getValorMedido() const { return valorMedido; }
const std::string& Medicion::getObservacion() const { return observacion; }
Medicion* Medicion::getSiguiente() const { return siguiente; }

void Medicion::setEtiqueta(const std::string& valor) { etiqueta = valor; }
void Medicion::setCategoria(const std::string& valor) { categoria = valor; }
void Medicion::setValorMedido(double valor) { valorMedido = valor; }
void Medicion::setObservacion(const std::string& valor) { observacion = valor; }
void Medicion::setSiguiente(Medicion* valor) { siguiente = valor; }
