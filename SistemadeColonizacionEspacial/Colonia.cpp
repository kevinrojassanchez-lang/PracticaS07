#include "Colonia.h"
#include <iostream>

namespace AgenciaMarciana {
    Colonia::Colonia(const std::string& _nombre, const std::string& _planeta, int _maxDomos)
        : nombre(_nombre), planeta(_planeta), capacidadDomos(_maxDomos), cantDomos(0)
    {
        domos = new Domo * [capacidadDomos];

        for (int i = 0; i < capacidadDomos; i++) {
            domos[i] = nullptr;
        }

        // colonos sin domo
        capacidadSinDomo = 1;
        cantidadSinDomo = 0;
        colonosSinDomo = new Colono * [capacidadSinDomo];

        for (int i = 0; i < capacidadSinDomo; i++) {
            colonosSinDomo[i] = nullptr;
        }
        siguienteIdColono = 1;
        siguienteCodigoDomo = 100;
    }

    void Colonia::agregarColonoSinDomo(Colono* _colono)
    {
        if (_colono == nullptr) return;

        // evitar duplicados
        for (int i = 0; i < cantidadSinDomo; i++) {
            if (colonosSinDomo[i] != nullptr &&
                colonosSinDomo[i]->getId() == _colono->getId()) {
                return;
            }
        }

        if (cantidadSinDomo >= capacidadSinDomo) {
            redimensionarColonosSinDomo();
        }

        colonosSinDomo[cantidadSinDomo] = _colono;
        cantidadSinDomo++;
    }

    bool Colonia::agregarDomo(Domo* domoNuevo) {

        if (domoNuevo == nullptr) return false;
        if (cantDomos >= capacidadDomos) return false;

        domos[cantDomos] = domoNuevo;
        cantDomos++;

        return true;
    }

    Domo* Colonia::buscarDomo(int codigo) const {

        for (int i = 0; i < cantDomos; i++) {
            if (domos[i] != nullptr && domos[i]->getCodigo() == codigo) {
                return domos[i];
            }
        }
        return nullptr;
    }

    bool Colonia::asignarColonoInteligente(Colono* c) {

        if (c == nullptr) return false;

        Domo* mejor = nullptr;
        double mejorRatio = -1;

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                if (!domos[i]->estaSellado()) {

                    if (domos[i]->esCompatible(c->getEspecialidad())) {

                        if (domos[i]->tieneEspacioYOxigeno(c->getConsumoO2())) {

                            double consumoActual = domos[i]->getConsumoActual();
                            double consumoNuevo = consumoActual + c->getConsumoO2();
                            double capacidad = domos[i]->getCapacidadO2();

                            double ratioNuevo = capacidad / consumoNuevo;

                            if (mejor == nullptr || ratioNuevo > mejorRatio) {
                                mejor = domos[i];
                                mejorRatio = ratioNuevo;
                            }
                        }
                    }
                }
            }
        }

        // si encontro domo
        if (mejor != nullptr) {
            bool admitido = mejor->admitirColono(c);

            if (admitido) {
                removerColonoSinDomo(c->getId()); 
            }

            return admitido;
        }

        // si no encontro domo, no se pierde
        agregarColonoSinDomo(c);

        return false;
    }

    int Colonia::evacuarDomoEmergencia(int codDomo) {

        Domo* domo = buscarDomo(codDomo);
        if (domo == nullptr) return 0;

        int noReubicados = 0;
        int cantidad = 0;

        Colono** lista = domo->evacuarForzosamente(cantidad);

        for (int i = 0; i < cantidad; i++) {

            Colono* colonoEvacuado = lista[i];

            bool asignado = asignarColonoInteligente(colonoEvacuado);

            if (!asignado) {
                noReubicados++;
            }
        }

        delete[] lista;
        return noReubicados;
    }

    bool Colonia::transferirColono(int id, int origen, int destino) {

        Domo* domoOrigen = buscarDomo(origen);
        Domo* domoDestino = buscarDomo(destino);

        if (!domoOrigen || !domoDestino) { return false; }

        Colono* colono = domoOrigen->buscarColono(id);
        if (!colono) { return false; }

        if (!domoDestino->esCompatible(colono->getEspecialidad())) { return false; }
        if (domoDestino->estaSellado()) { return false; }
        if (!domoDestino->tieneEspacioYOxigeno(colono->getConsumoO2())) { return false; }

        Colono* extraido = domoOrigen->extraerColono(id);

        if (extraido != nullptr) {
            return domoDestino->admitirColono(extraido);
        }

        return false;
    }

    int Colonia::rebalancearColonia() {

        int movidos = 0;

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                double ratio = domos[i]->calcularRatioO2();

                if (ratio < 1.3) {

                    int cantidad = domos[i]->getCantidadActual();

                    for (int j = 0; j < cantidad; j++) {

                        Colono* colono = domos[i]->obtenerColono(0);

                        if (colono != nullptr) {

                            Colono* extraido = domos[i]->extraerColono(colono->getId());

                            if (extraido != nullptr) {

                                bool movido = asignarColonoInteligente(extraido);

                                if (movido) {
                                    movidos++;
                                }
                                else {
                                    domos[i]->admitirColono(extraido);
                                }
                            }
                        }
                    }
                }
            }
        }

        return movidos;
    }

    Colono* Colonia::buscarColono(int id, int& cod) const {

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                Colono* colono = domos[i]->buscarColono(id);

                if (colono != nullptr) {
                    cod = domos[i]->getCodigo();
                    return colono;
                }
            }
        }

        cod = -1;
        return nullptr;
    }

    void Colonia::alertaOxigeno(double umbral) const {

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                double ratio = domos[i]->calcularRatioO2();

                if (ratio < umbral) {
                    std::cout << "ALERTA Domo " << domos[i]->getCodigo()
                        << " Ratio: " << ratio << std::endl;
                }
            }
        }
    }

    int Colonia::productividadPorEspecialidad(Especialidad esp) const {

        int total = 0;

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                int cantidad = domos[i]->getCantidadActual();

                for (int j = 0; j < cantidad; j++) {

                    Colono* colonoActual = domos[i]->obtenerColono(j);

                    if (colonoActual != nullptr && colonoActual->getEspecialidad() == esp) {
                        total += colonoActual->getProductividad();
                    }
                }
            }
        }

        return total;
    }

    void Colonia::reporteGlobal() const {

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                std::cout << "\nDomo " << domos[i]->getCodigo()
                    << "\nColonos: " << domos[i]->getCantidadActual()
                    << "\nRatio Oxigeno: " << domos[i]->calcularRatioO2()
                    << std::endl;
            }
        }

        std::cout << "\nColonos sin domo: " << cantidadSinDomo << std::endl;
    }

    void Colonia::estadisticasGlobales() const {

        int totalColonos = 0;
        double consumo = 0;
        double capacidad = 0;
        int productividad = 0;

        for (int i = 0; i < cantDomos; i++) {

            if (domos[i] != nullptr) {

                int cantidad = domos[i]->getCantidadActual();

                totalColonos += cantidad;
                capacidad += domos[i]->getCapacidadO2();

                for (int j = 0; j < cantidad; j++) {

                    Colono* colonoEnDomo = domos[i]->obtenerColono(j);

                    if (colonoEnDomo != nullptr) {
                        consumo += colonoEnDomo->getConsumoO2();
                        productividad += colonoEnDomo->getProductividad();
                    }
                }
            }
        }
         // incluir colonos sin domo
        for (int i = 0; i < cantidadSinDomo; i++) {

            Colono* colonoSinDomo = colonosSinDomo[i];

            if (colonoSinDomo != nullptr) {
                totalColonos++;
                consumo += colonoSinDomo->getConsumoO2();
                productividad += colonoSinDomo->getProductividad();
            }
        }

        std::cout << "\n<< ESTADISTICAS GLOBALES >>\n";
        std::cout << "Total colonos: " << totalColonos << std::endl;
        std::cout << "Consumo Oxigeno: " << consumo << std::endl;
        std::cout << "Capacidad Oxigeno: " << capacidad << std::endl;
        std::cout << "Productividad: " << productividad << std::endl;
    }

    int Colonia::getCantidadDomos() const {
        return cantDomos;
    }

    Colonia::~Colonia() {

        for (int i = 0; i < cantDomos; i++) {
            if (domos[i] != nullptr) {
                delete domos[i];
            }
        }

        delete[] domos;
        delete[] colonosSinDomo;
    }

    bool Colonia::existeColonoSinDomo(int id) const {

        for (int i = 0; i < cantidadSinDomo; i++) {
            if (colonosSinDomo[i] != nullptr &&
                colonosSinDomo[i]->getId() == id) {
                return true;
            }
        }

        return false;
    }

    Colono* Colonia::crearColono(const std::string& nombre,Especialidad esp,double consumo,int productividad) {
       
        Colono* nuevo = new Colono(siguienteIdColono, nombre, esp, consumo, productividad);

        siguienteIdColono++;

        return nuevo;
    }

    Domo* Colonia::crearDomo(TipoDomo tipo,double capacidadO2,int maxColonos) {

        Domo* nuevo = new Domo(siguienteCodigoDomo, tipo, capacidadO2, maxColonos);

        siguienteCodigoDomo += 100;

        agregarDomo(nuevo);

        return nuevo;
    }

    void Colonia::removerColonoSinDomo(int id)
    {
        for (int i = 0; i < cantidadSinDomo; i++) {

            if (colonosSinDomo[i] != nullptr &&
                colonosSinDomo[i]->getId() == id) {

                colonosSinDomo[i] = colonosSinDomo[cantidadSinDomo - 1];
                colonosSinDomo[cantidadSinDomo - 1] = nullptr;
                cantidadSinDomo--;
                return;
            }
        }
    }

    void Colonia::redimensionarColonosSinDomo()
    {
        int nuevaCapacidad = capacidadSinDomo * 2;

        Colono** nuevo = new Colono * [nuevaCapacidad];

        for (int i = 0; i < nuevaCapacidad; i++) {
            nuevo[i] = nullptr;
        }
             // copiar los existentes
        for (int i = 0; i < cantidadSinDomo; i++) {
            nuevo[i] = colonosSinDomo[i];
        }

        delete[] colonosSinDomo;
        colonosSinDomo = nuevo;
        capacidadSinDomo = nuevaCapacidad;
    }

}



