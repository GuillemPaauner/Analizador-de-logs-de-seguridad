#include "archivos.h"
#include "log.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

void mostrarMenu() {
    std::cout << "\n=== SecurityLog Analyzer ===\n"
              << "1. Cargar registros\n"
              << "2. Mostrar registros\n"
              << "0. Salir\n"
              << "Seleccione una opcion: ";
}

void mostrarRegistros(const std::vector<Log>& registros) {
    if (registros.empty()) {
        std::cout << "No hay registros cargados.\n";
        return;
    }

    std::cout << "\nRegistros cargados: " << registros.size() << '\n';
    for (std::size_t i = 0; i < registros.size(); ++i) {
        std::cout << i + 1 << ") ";
        mostrarLog(registros.at(i));
    }
}

} // namespace

int main() {
    std::vector<Log> registros;
    bool salir = false;

    while (!salir) {
        mostrarMenu();

        int opcion = -1;
        std::cin >> opcion;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Error: introduzca una opcion numerica.\n";
            continue;
        }

        switch (opcion) {
            case 1: {
                std::cin.ignore(1000, '\n');

                std::cout << "Ruta del archivo: ";
                std::string ruta;
                std::getline(std::cin, ruta);

                if (ruta.empty()) {
                    std::cout << "Error: la ruta no puede estar vacia.\n";
                    break;
                }

                const std::size_t registrosAnteriores = registros.size();
                if (cargarLogs(ruta, registros)) {
                    const std::size_t registrosNuevos =
                        registros.size() - registrosAnteriores;
                    std::cout << "Carga completada: "
                              << registrosNuevos
                              << " registro(s) nuevo(s) valido(s). Total: "
                              << registros.size() << ".\n";
                }
                break;
            }

            case 2:
                mostrarRegistros(registros);
                break;

            case 0:
                salir = true;
                std::cout << "Saliendo del programa.\n";
                break;

            default:
                std::cout << "Error: opcion inexistente.\n";
                break;
        }
    }

    return 0;
}
