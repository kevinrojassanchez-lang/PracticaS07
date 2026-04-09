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
        int capacidadMaxColonoss;
        int cantidadActual;
        bool sellado;
        Colono** colonos;  // Arreglo dinamico de punteros a colonos (Agregacion)

    public:
        Domo(int _codigo, TipoDomo _tipo, double _capacidad02, int _capacidadMaxColonos);
        ~Domo();

        // Reglas de negocio
        bool esCompatible(Especialidad especialidad) const;
        bool tieneEspacioYOxigeno(double consumoNuevo) const;
        double calcularRatioO2() const;

        // Gestion de colonos
        bool admitirColono(Colono* nuevo);
        Colono* extraerColono(int idBuscado);
        void evacuarForzosamente(); // Sella y vacia

        // Getters
        int getCantidadActual() const;
        int getCapacidadMax() const;
        bool estaSellado() const;
        TipoDomo getTipo() const;
    };
}

#endif
