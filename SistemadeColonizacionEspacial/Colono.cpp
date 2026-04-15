#include "Colono.h"

namespace AgenciaMarciana {

    Colono::Colono(int _id, const std::string& _nombre, Especialidad _especialidad,
        double _consumoO2, int _productividad)
        : id(_id),
        nombre(_nombre),
        especialidad(_especialidad),
        consumoO2(_consumoO2),
        productividad(_productividad)
    {
        // Validacion de productividad
        if (productividad < 1) productividad = 1;
        else if (productividad > 100) productividad = 100;

        // Validacion de oxigeno
        if (consumoO2 < 0) consumoO2 = 0;

        // Validacion de ID
        if (id < 0) id = 0;
    }

    int Colono::getId() const { return id; }
    Especialidad Colono::getEspecialidad() const { return especialidad; }
    double Colono::getConsumoO2() const { return consumoO2; }
    int Colono::getProductividad() const { return productividad; }
    std::string Colono::getNombre() const { return nombre; }

    std::string Colono::especialidadToString() const
    {
        switch (especialidad)
        {
        case Especialidad::INGENIERO: return "Ingeniero";
        case Especialidad::BIOLOGO: return "Biologo";
        case Especialidad::MEDICO: return "Medico";
        case Especialidad::GEOLOGO: return "Geologo";
        case Especialidad::PILOTO: return "Piloto";
        default: return "Desconocida";
        }
    }

}