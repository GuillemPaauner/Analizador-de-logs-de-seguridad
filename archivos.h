#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "log.h"

#include <string>
#include <vector>

bool cargarLogs(const std::string& ruta, std::vector<Log>& registros);
bool guardarLogs(const std::string& ruta,
                 const std::vector<Log>& registros);
bool lineaALog(const std::string& linea, Log& registro);

#endif
