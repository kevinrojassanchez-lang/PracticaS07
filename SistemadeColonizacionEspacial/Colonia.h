#ifndef COLONIA_H
#define COLONIA_H

#include "Domo.h"
#include <string>

namespace AgenciaMarciana {

    class Colonia {

    private:
        std::string nombre;
        std::string planeta;
        void redimensionarColonosSinDomo();
        Domo** domos;
        int capacidadDomos;
        int cantDomos;
        int siguienteIdColono;
        int siguienteCodigoDomo;
        Colono** colonosSinDomo;
        int cantidadSinDomo;
        int capacidadSinDomo;
        void agregarColonoSinDomo(Colono* Ccolono);

    public:
        Colonia(const std::string& nombre, const std::string& planeta, int maxDomos);
        ~Colonia();

        bool agregarDomo(Domo* domo);

        Domo* buscarDomo(int codigo) const;
        int getCantidadDomos() const;

        Colono* crearColono(const std::string& nombre, Especialidad esp, double consumo, int productividad);
        Domo* crearDomo(TipoDomo tipo, double capacidadO2, int maxColonos);

        bool asignarColonoInteligente(Colono* colono);
        int evacuarDomoEmergencia(int codDomo);
        bool transferirColono(int id, int origen, int destino);
        int rebalancearColonia();
        void removerColonoSinDomo(int id);

        Colono* buscarColono(int id, int& cod) const;

        void alertaOxigeno(double umbral) const;
        int productividadPorEspecialidad(Especialidad esp) const;
        bool existeColonoSinDomo(int id) const;
        void reporteGlobal() const;
        void estadisticasGlobales() const;

    };

}

#endif
