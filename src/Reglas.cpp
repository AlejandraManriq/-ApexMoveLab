#include "Reglas.h"
#include <cmath>
#include <cctype>
#include <iostream>

using namespace std;

namespace {
size_t contarCaracteres(const string& texto) {
    size_t total = 0;
    size_t i = 0;
    while (i < texto.size()) {
        unsigned char inicial = static_cast<unsigned char>(texto[i]);
        size_t longitud = 1;
        if (inicial >= 0xC2 && inicial <= 0xDF) longitud = 2;
        else if (inicial >= 0xE0 && inicial <= 0xEF) longitud = 3;
        else if (inicial >= 0xF0 && inicial <= 0xF4) longitud = 4;
        if (i + longitud <= texto.size()) {
            bool continuaciones = true;
            for (size_t j = 1; j < longitud; ++j) {
                unsigned char c = static_cast<unsigned char>(texto[i + j]);
                if ((c & 0xC0) != 0x80) continuaciones = false;
            }
            if (continuaciones) i += longitud;
            else ++i;
        } else {
            ++i;
        }
        ++total;
    }
    return total;
}
}

double Reglas::getTiempoMin() const { return 1.0; }
double Reglas::getTiempoMax() const { return 120.0; }
double Reglas::getDistancia() const { return 2.0; }
int Reglas::getCaracterMinEtiqueta() const { return 1; }
int Reglas::getCaracterMaxEtiqueta() const { return 40; }
int Reglas::getCaracterMaxObservacion() const { return 100; }
string Reglas::getUnidadTiempo() const { return "min"; }
string Reglas::getUnidadDistancia() const { return "km"; }
string Reglas::getMedioTransporte() const { return "automovil particular"; }

bool Reglas::esTiempoMedidoValido(double valor) const {
    return isfinite(valor) && valor >= getTiempoMin() && valor <= getTiempoMax();
}

bool Reglas::esEtiquetaValida(const string& valor) const {
    bool contieneTexto = false;
    for (unsigned char caracter : valor) {
        if (!isspace(caracter)) {
            contieneTexto = true;
            break;
        }
    }
    return contieneTexto && contarCaracteres(valor) <= static_cast<size_t>(getCaracterMaxEtiqueta());
}

bool Reglas::esCategoriaValida(const string& codigo) const {
    return codigo == "1RES" || codigo == "2COM" || codigo == "3UNI";
}

bool Reglas::esObservacionValida(const string& valor) const {
    return contarCaracteres(valor) <= static_cast<size_t>(getCaracterMaxObservacion());
}

string Reglas::obtenerNombreCategoria(const string& codigo) const {
    if (codigo == "1RES") return "Residencial";
    if (codigo == "2COM") return "Comercial";
    if (codigo == "3UNI") return "Universitaria";
    return "Desconocida";
}

string Reglas::clasificarNivel(double valor) const {
    if (valor < 8.0) return "bajo";
    if (valor <= 20.0) return "esperado";
    return "alto";
}

void Reglas::imprimirCategorias() const {
    cout << "Categorias disponibles:\n";
    cout << "1RES - Residencial\n";
    cout << "2COM - Comercial\n";
    cout << "3UNI - Universitaria\n";
}
