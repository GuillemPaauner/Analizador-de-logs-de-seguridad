# Analizador de logs de seguridad

Aplicacion de consola en C++ para cargar y consultar logs de seguridad simulados.

## Funcionalidades actuales

- Cargar registros desde archivos de texto.
- Acumular los registros validos de varios archivos durante la ejecucion.
- Mostrar todos los registros cargados.
- Buscar registros por coincidencia exacta de direccion IP.
- Validar el formato de cada registro y avisar cuando se descarta una linea invalida.

Los registros se mantienen en memoria mientras el programa esta abierto; al salir, se pierden. Si se carga varias veces el mismo archivo, sus registros se vuelven a anadir.

## Compilar y ejecutar

Desde PowerShell, abre la carpeta del proyecto y ejecuta:

```powershell
g++ main.cpp archivos.cpp log.cpp -std=c++11 -o analizador.exe
.\analizador.exe
```

Se necesita tener `g++` instalado y disponible en el `PATH`.

## Uso

El menu ofrece estas opciones:

1. **Cargar registros:** introduce la ruta del archivo, por ejemplo `logs_ejemplo.txt`. La carga agrega los registros validos a los que ya estaban en memoria e informa cuántos se añadieron y el total.
2. **Mostrar registros:** muestra todos los registros cargados.
3. **Buscar registros por IP:** introduce la IP completa, por ejemplo `192.168.1.10`. La busqueda es exacta.
0. **Salir.**

Hay archivos de muestra en `logs_ejemplo.txt` y `logs_pruebas.txt`.

## Formato de los archivos

Cada linea debe tener cinco campos separados por punto y coma:

```text
AAAA-MM-DD;HH:MM:SS;IP;usuario;evento
```

Ejemplo:

```text
2026-12-01;10:00:01;192.168.1.10;admin;LOGIN_FAILED
```

Se validan la fecha, la hora, la direccion IPv4 y que usuario y evento no esten vacios. Las lineas invalidas se descartan; las demas se cargan.

## Pendiente

CRUD de registros, deteccion de alertas, estadisticas e informes.
