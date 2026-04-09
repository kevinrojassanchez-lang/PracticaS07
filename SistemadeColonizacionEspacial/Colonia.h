#ifndef COLONIA_H
#define COLONIA_H

#include "Domo.h"

namespace AgenciaMarciana {

    class Colonia {
    private:
        std::string nombre;
        std::string planeta;
        Domo** domos; // Composicion (la colonia es dueña de los domos)
        int cantDomos;
        int capacidadDomos;

    public:
        Colonia(std::string _nombre, std::string _planeta, int _maxDomos);
        ~Colonia(); // Libera cada Domo y luego el arreglo

        // Operaciones requeridas
        bool asignarColonoInteligente(Colono* c);
        int evacuarDomoEmergencia(int codDomo);
        bool transferirColono(int idColono, int codOrigen, int codDestino);
        int rebalancearColonia();

        // Consultas y Reportes
        void reporteGlobal() const;
        void alertaOxigeno(double umbral) const;
        Colono* buscarColono(int id, int& codDomoEncontrado) const;
    };
}

#endif
