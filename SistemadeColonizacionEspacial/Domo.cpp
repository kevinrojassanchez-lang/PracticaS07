#include "Domo.h"
#include <iostream>

namespace AgenciaMarciana {

    Domo::Domo(int _codigo, TipoDomo _tipo, double _capacidadO2, int _capacidadMaxColonos)
        : codigo(_codigo),
        tipo(_tipo),
        capacidadO2(_capacidadO2),
        capacidadMaxColonos(_capacidadMaxColonos),
        cantidadActual(0),
        sellado(false)
    {
        colonos = new Colono * [capacidadMaxColonos];

        for (int i = 0; i < capacidadMaxColonos; i++) {
            colonos[i] = nullptr;
        }
    }

    Domo::~Domo() {
        delete[] colonos;
    }

    bool Domo::esCompatible(Especialidad e) const {

        switch (tipo) {

        case TipoDomo::LABORATORIO:
            return (e == Especialidad::BIOLOGO ||
                e == Especialidad::MEDICO ||
                e == Especialidad::GEOLOGO);

        case TipoDomo::INGENIERIA:
            return (e == Especialidad::INGENIERO ||
                e == Especialidad::PILOTO);

        case TipoDomo::HABITAT:
            return true;
        }

        return false;
    }

    double Domo::getConsumoActual() const {

        double consumo = 0.0;

        for (int i = 0; i < cantidadActual; i++) {
            if (colonos[i]) {
                consumo += colonos[i]->getConsumoO2();
            }
        }

        return consumo;
    }

    bool Domo::tieneEspacioYOxigeno(double nuevo) const {

        return (cantidadActual < capacidadMaxColonos &&
            (getConsumoActual() + nuevo <= capacidadO2));
    }

    double Domo::calcularRatioO2() const {

        double consumo = getConsumoActual();
        return (consumo > 0.0) ? (capacidadO2 / consumo) : capacidadO2;
    }

    bool Domo::admitirColono(Colono* c) {

        if (!c || sellado) return false;
        if (!esCompatible(c->getEspecialidad())) return false;
        if (!tieneEspacioYOxigeno(c->getConsumoO2())) return false;

        colonos[cantidadActual++] = c;
        return true;
    }

    Colono* Domo::buscarColono(int id) const {

        for (int i = 0; i < cantidadActual; i++) {
            if (colonos[i] && colonos[i]->getId() == id) {
                return colonos[i];
            }
        }

        return nullptr;
    }

    Colono* Domo::extraerColono(int id) {

        if (sellado) return nullptr;

        for (int i = 0; i < cantidadActual; i++) {

            if (colonos[i] && colonos[i]->getId() == id) {

                Colono* c = colonos[i];

                colonos[i] = colonos[cantidadActual - 1];
                colonos[cantidadActual - 1] = nullptr;

                cantidadActual--;

                return c;
            }
        }

        return nullptr;
    }

    Colono** Domo::evacuarForzosamente(int& cantidadEvacuados) {

        cantidadEvacuados = cantidadActual;

        Colono** lista = new Colono * [cantidadEvacuados];

        for (int i = 0; i < cantidadEvacuados; i++) {
            lista[i] = colonos[i];
            colonos[i] = nullptr;
        }

        cantidadActual = 0;
        sellado = true;

        return lista;
    }

    Colono* Domo::obtenerColono(int i) const {

        if (i < 0 || i >= cantidadActual) return nullptr;
        return colonos[i];
    }

    int Domo::getCantidadActual() const { return cantidadActual; }
    int Domo::getCapacidadMax() const { return capacidadMaxColonos; }
    double Domo::getCapacidadO2() const { return capacidadO2; }
    bool Domo::estaSellado() const { return sellado; }
    TipoDomo Domo::getTipo() const { return tipo; }
    int Domo::getCodigo() const { return codigo; }

}