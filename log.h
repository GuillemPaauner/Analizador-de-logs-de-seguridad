#ifndef LOG_H
#define LOG_H

#include <string>

struct Log {
    std::string fecha;
    std::string hora;
    std::string ip;
    std::string usuario;
    std::string evento;
};

bool fechaValida(const std::string& fecha);
bool horaValida(const std::string& hora);
bool logValido(const Log& registro);
int horaEnSegundos(const std::string& hora);
void mostrarLog(const Log& registro);

#endif
