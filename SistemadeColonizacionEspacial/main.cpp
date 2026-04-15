#include <iostream>
#include "Colonia.h"

using namespace AgenciaMarciana;

int main() {

    // Crear colonos
    Colonia colonia("Colonia Marte", "Marte", 3);

    // crear domos
    colonia.crearDomo(TipoDomo::LABORATORIO, 20.0, 3);
    colonia.crearDomo(TipoDomo::INGENIERIA, 15.0, 3);
    colonia.crearDomo(TipoDomo::HABITAT, 10.0, 3);

    // crear colonos
    Colono* colono1 = colonia.crearColono("Ana", Especialidad::INGENIERO, 5.0, 80);
    Colono* colono2 = colonia.crearColono("Luis", Especialidad::BIOLOGO, 3.0, 70);
    Colono* colono3 = colonia.crearColono("Maria", Especialidad::MEDICO, 4.0, 90);
    Colono* colono4 = colonia.crearColono("Jose", Especialidad::GEOLOGO, 6.0, 60);
    Colono* colono5 = colonia.crearColono("Elena", Especialidad::PILOTO, 7.0, 85);
    Colono* colono6 = colonia.crearColono("Carlos", Especialidad::INGENIERO, 8.0, 75);
    Colono* colono7 = colonia.crearColono("Sofia", Especialidad::BIOLOGO, 2.5, 95);
    Colono* colono8 = colonia.crearColono("Diego", Especialidad::MEDICO, 9.0, 65);

    // Asignacion inteligente
    colonia.asignarColonoInteligente(colono1);
    colonia.asignarColonoInteligente(colono2);
    colonia.asignarColonoInteligente(colono3);
    colonia.asignarColonoInteligente(colono4);
    colonia.asignarColonoInteligente(colono5);
    colonia.asignarColonoInteligente(colono6);
    colonia.asignarColonoInteligente(colono7);
    colonia.asignarColonoInteligente(colono8);

    std::cout << "\n<< REPORTE INICIAL >>\n";
    colonia.reporteGlobal();

    // Tablero y alertas
    std::cout << "\n<< ALERTAS OXIGENO >>\n";
    colonia.alertaOxigeno(1.5);

    // Busqueda de colono 
    std::cout << "\n<< BUSQUEDA DE COLONO >>\n";

    int domoEncontrado;
    Colono* buscado = colonia.buscarColono(3, domoEncontrado);

    if (buscado != nullptr) {
        std::cout << "Colono encontrado: " << buscado->getNombre()
            << " en Domo " << domoEncontrado << std::endl;
    }
    else {
        std::cout << "Colono no encontrado\n";
    }

    // Transferencias
    std::cout << "\n<< TRANSFERENCIAS >>\n";

    bool transferencia1 = colonia.transferirColono(1, 100, 200);
    std::cout << "Transferencia 1 (compatible): " << (transferencia1 ? "EXITO" : "FALLO") << std::endl;

    bool transferencia2 = colonia.transferirColono(2, 100, 200);
    std::cout << "Transferencia 2 (incompatible): " << (transferencia2 ? "EXITO" : "FALLO") << std::endl;

    bool transferencia3 = colonia.transferirColono(6, 200, 300);
    std::cout << "Transferencia 3 (posible fallo por O2): " << (transferencia3 ? "EXITO" : "FALLO") << std::endl;

    bool transferencia4 = colonia.transferirColono(3, 100, 300);
    std::cout << "Transferencia 4 (exitosa): " << (transferencia4 ? "EXITO" : "FALLO") << std::endl;

    // Evacuacion
    std::cout << "\n<< EVACUACION DOMO 100 >>\n";

    int noReubicados = colonia.evacuarDomoEmergencia(100);
    std::cout << "No reubicados: " << noReubicados << std::endl;

    colonia.reporteGlobal();

    // Rebalanceo
    std::cout << "\n<< REBALANCEO >>\n";

    int movidos = colonia.rebalancearColonia();
    std::cout << "Colonos movidos: " << movidos << std::endl;

    colonia.reporteGlobal();

    // Productividad
    std::cout << "\n<< PRODUCTIVIDAD >>\n";

    std::cout << "Ingenieros: "
        << colonia.productividadPorEspecialidad(Especialidad::INGENIERO)
        << std::endl;

    std::cout << "Biologos: "
        << colonia.productividadPorEspecialidad(Especialidad::BIOLOGO)
        << std::endl;

    // Estadisticas globales
    colonia.estadisticasGlobales();

    // Reporte final
    std::cout << "\n<< REPORTE FINAL >>\n";
    colonia.reporteGlobal();

    // Liberar memoria

    std::cout << "\nMemoria liberada correctamente.\n";

    return 0;
}


