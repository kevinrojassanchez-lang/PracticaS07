#ifndef COLONO_H
#define COLONO_H

#include <string>

namespace AgenciaMarciana {

    enum class Especialidad { INGENIERO, BIOLOGO, MEDICO, GEOLOGO, PILOTO };

    class Colono {
    private:
        int id;
        std::string nombre;
        Especialidad especialidad;
		double consumoO2; 
        int productividad;

    public:
        Colono(int _id, const std::string& _nombre, Especialidad _especialidad, double _consumoO2, int _productividad);

        // Metodos de acceso constantes
        int getId() const;
        Especialidad getEspecialidad() const;
        double getConsumoO2() const;
        int getProductividad() const;
        std::string getNombre() const;
		std::string especialidadToString() const;
    };
}

#endif
