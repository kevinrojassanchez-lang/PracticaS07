#ifndef DOMO_H
#define DOMO_H

#include "Colono.h"

namespace AgenciaMarciana {

    enum class TipoDomo { LABORATORIO, INGENIERIA, HABITAT };

    class Domo {

    private:
        int codigo;
        TipoDomo tipo;
        double capacidadO2;
        int capacidadMaxColonos;

        Colono** colonos;
        int cantidadActual;
        bool sellado;

    public:
        Domo(int _codigo, TipoDomo _tipo, double _capacidadO2, int _capacidadMaxColonos);
        ~Domo();

        bool esCompatible(Especialidad eEspecialidad) const;
        bool tieneEspacioYOxigeno(double nuevo) const;
        double calcularRatioO2() const;

        bool admitirColono(Colono* colonoNuevo);
        Colono* buscarColono(int idColonoBuscado) const;
        Colono* extraerColono(int idColonoBuscado);
        Colono** evacuarForzosamente(int& cantidadEvacuados);
        Colono* obtenerColono(int index) const;
        double getConsumoActual() const;
        int getCantidadActual() const;
        int getCapacidadMax() const;
        double getCapacidadO2() const;
        bool estaSellado() const;
        TipoDomo getTipo() const;
        int getCodigo() const;
    };

}

#endif
