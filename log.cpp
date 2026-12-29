#include "log.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

bool numeroValido(const std::string& texto, int longitud) {
    if (texto.size() != static_cast<std::size_t>(longitud)) {
        return false;
    }

    for (char caracter : texto) {
        if (caracter < '0' || caracter > '9') {
            return false;
        }
    }
    return true;
}

bool anioValido(int anio) {
    return anio >= 1 && anio <= 9999;
}

bool mesValido(int mes) {
    return mes >= 1 && mes <= 12;
}

bool diaValido(int anio, int mes, int dia) {
    if (dia < 1) {
        return false;
    }

    int diasMes;
    switch (mes) {
        case 2:
            diasMes = ((anio % 400 == 0) ||
                       (anio % 4 == 0 && anio % 100 != 0))
                          ? 29
                          : 28;
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            diasMes = 30;
            break;
        default:
            diasMes = 31;
            break;
    }

    return dia <= diasMes;
}

bool numeroEntre(const std::string& texto,
                 std::size_t inicio,
                 std::size_t longitud,
                 int minimo,
                 int maximo,
                 int& resultado) {
    if (inicio + longitud > texto.size()) {
        return false;
    }

    std::string parte = texto.substr(inicio, longitud);
    if (!numeroValido(parte, static_cast<int>(longitud))) {
        return false;
    }

    std::istringstream conversor(parte);
    conversor >> resultado;
    return !conversor.fail() &&
           resultado >= minimo &&
           resultado <= maximo;
}

bool ipValida(const std::string& ip) {
    if (ip.empty()) {
        return false;
    }

    int octetos = 0;
    std::size_t inicio = 0;

    while (inicio <= ip.size()) {
        std::size_t fin = ip.find('.', inicio);
        if (fin == std::string::npos) {
            fin = ip.size();
        }

        if (fin == inicio) {
            return false;
        }

        std::string octeto = ip.substr(inicio, fin - inicio);
        if (octeto.size() > 3) {
            return false;
        }

        for (char caracter : octeto) {
            if (caracter < '0' || caracter > '9') {
                return false;
            }
        }

        int valor = 0;
        std::istringstream conversor(octeto);
        conversor >> valor;
        if (conversor.fail() || valor < 0 || valor > 255) {
            return false;
        }

        ++octetos;
        if (fin == ip.size()) {
            break;
        }
        inicio = fin + 1;
    }

    return octetos == 4;
}

} // namespace

bool fechaValida(const std::string& fecha) {
    if (fecha.size() != 10 ||
        fecha.at(4) != '-' ||
        fecha.at(7) != '-') {
        return false;
    }

    int anio = 0;
    int mes = 0;
    int dia = 0;

    if (!numeroEntre(fecha, 0, 4, 1, 9999, anio) ||
        !numeroEntre(fecha, 5, 2, 1, 12, mes) ||
        !numeroEntre(fecha, 8, 2, 1, 31, dia)) {
        return false;
    }

    return anioValido(anio) &&
           mesValido(mes) &&
           diaValido(anio, mes, dia);
}

bool horaValida(const std::string& hora) {
    if (hora.size() != 8 ||
        hora.at(2) != ':' ||
        hora.at(5) != ':') {
        return false;
    }

    int horas = 0;
    int minutos = 0;
    int segundos = 0;

    return numeroEntre(hora, 0, 2, 0, 23, horas) &&
           numeroEntre(hora, 3, 2, 0, 59, minutos) &&
           numeroEntre(hora, 6, 2, 0, 59, segundos);
}

bool logValido(const Log& registro) {
    return fechaValida(registro.fecha) &&
           horaValida(registro.hora) &&
           ipValida(registro.ip) &&
           !registro.usuario.empty() &&
           !registro.evento.empty();
}

int horaEnSegundos(const std::string& hora) {
    if (!horaValida(hora)) {
        return -1;
    }

    int horas = 0;
    int minutos = 0;
    int segundos = 0;

    numeroEntre(hora, 0, 2, 0, 23, horas);
    numeroEntre(hora, 3, 2, 0, 59, minutos);
    numeroEntre(hora, 6, 2, 0, 59, segundos);

    return horas * 3600 + minutos * 60 + segundos;
}

void mostrarLog(const Log& registro) {
    std::cout << registro.fecha << ';'
              << registro.hora << ';'
              << registro.ip << ';'
              << registro.usuario << ';'
              << registro.evento << '\n';
}
