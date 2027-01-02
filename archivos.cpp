#include "archivos.h"

#include <fstream>
#include <iostream>

namespace {

bool dividirLinea(const std::string& linea,
                  std::vector<std::string>& campos) {
    campos.clear();

    std::size_t inicio = 0;
    while (inicio <= linea.size()) {
        std::size_t fin = linea.find(';', inicio);
        if (fin == std::string::npos) {
            fin = linea.size();
        }

        campos.push_back(linea.substr(inicio, fin - inicio));

        if (fin == linea.size()) {
            break;
        }
        inicio = fin + 1;
    }

    return campos.size() == 5;
}

} // namespace

bool lineaALog(const std::string& linea, Log& registro) {
    std::string lineaSinRetorno = linea;
    if (!lineaSinRetorno.empty() &&
        lineaSinRetorno.back() == '\r') {
        lineaSinRetorno.pop_back();
    }

    std::vector<std::string> campos;
    if (!dividirLinea(lineaSinRetorno, campos)) {
        return false;
    }

    Log candidato;
    candidato.fecha = campos.at(0);
    candidato.hora = campos.at(1);
    candidato.ip = campos.at(2);
    candidato.usuario = campos.at(3);
    candidato.evento = campos.at(4);

    if (!logValido(candidato)) {
        return false;
    }

    registro = candidato;
    return true;
}

bool cargarLogs(const std::string& ruta,
                std::vector<Log>& registros) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "Error: no se pudo abrir el archivo \"" 
                  << ruta << "\" para lectura.\n";
        return false;
    }

    std::vector<Log> nuevosRegistros;
    std::string linea;
    int numeroLinea = 0;
    int descartadas = 0;

    while (std::getline(archivo, linea)) {
        ++numeroLinea;

        Log registro;
        if (lineaALog(linea, registro)) {
            nuevosRegistros.push_back(registro);
        } else {
            ++descartadas;
            std::cerr << "Aviso: linea " << numeroLinea
                      << " descartada por formato o datos invalidos.\n";
        }
    }

    if (archivo.bad()) {
        std::cerr << "Error: fallo durante la lectura del archivo \""
                  << ruta << "\".\n";
        return false;
    }

    if (descartadas > 0) {
        std::cerr << "Se descartaron " << descartadas
                  << " linea(s) invalida(s).\n";
    }

    registros.insert(registros.end(),
                     nuevosRegistros.begin(),
                     nuevosRegistros.end());
    return true;
}

bool guardarLogs(const std::string& ruta,
                 const std::vector<Log>& registros) {
    std::ofstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "Error: no se pudo abrir el archivo \""
                  << ruta << "\" para escritura.\n";
        return false;
    }

    for (const Log& registro : registros) {
        archivo << registro.fecha << ';'
                << registro.hora << ';'
                << registro.ip << ';'
                << registro.usuario << ';'
                << registro.evento << '\n';
    }

    if (!archivo) {
        std::cerr << "Error: no se pudo escribir el archivo \""
                  << ruta << "\".\n";
        return false;
    }

    archivo.close();
    if (!archivo) {
        std::cerr << "Error: no se pudo cerrar correctamente el archivo \""
                  << ruta << "\".\n";
        return false;
    }

    return true;
}
