# Buscaminas con OpenGL

Juego de Buscaminas escrito en C++ con una interfaz gráfica implementada con
OpenGL y GLUT. Antes de abrir la ventana, el jugador configura el tamaño del
tablero y la cantidad de minas desde la terminal. Es compatible con macOS y
Linux.

## Requisitos

- **macOS:** `clang++` (herramientas de línea de comandos de Xcode), OpenGL,
  GLUT y AudioToolbox del sistema.
- **Linux:** `g++`, FreeGLUT, OpenGL/GLU y ALSA. En Debian o Ubuntu se instalan
  con `sudo apt install build-essential freeglut3-dev libasound2-dev`.

## Compilar y ejecutar

En macOS, desde el directorio del proyecto:

```bash
clang++ -std=c++11 -Wall -Wextra main.cpp juego.cpp tablero.cpp \
  sonidos.cpp -framework OpenGL -framework GLUT -framework AudioToolbox \
  -framework CoreFoundation \
  -o busca_minas
./busca_minas
```

En Linux:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp juego.cpp tablero.cpp sonidos.cpp \
  -lglut -lGLU -lGL -lasound -o busca_minas
./busca_minas
```

En Linux, los efectos se sintetizan como tonos usando la salida ALSA
predeterminada. En macOS se reproducen los sonidos del sistema.

El programa solicita los siguientes valores en la terminal:

1. **Filas:** entre 1 y 20.
2. **Columnas:** entre 1 y 20.
3. **Minas:** entre 0 y una menos que el total de celdas.

La entrada se valida antes de crear la ventana. Si se introduce un valor no
válido, el programa vuelve a solicitarlo.

## Controles

- **Clic izquierdo:** revelar una celda.
- **Clic derecho:** colocar o quitar una bandera en una celda cerrada.
- **R:** reiniciar la partida con una nueva distribución de minas.
- **Esc:** cerrar el juego.
- **Sonidos:** se reproduce un sonido distinto al alternar una bandera,
  descubrir un número, perder al revelar una mina o ganar la partida.

Al revelar una celda vacía, también se revelan las celdas seguras vecinas. Los
números indican cuántas minas hay alrededor. Se gana al revelar todas las
celdas que no contienen minas; revelar una mina termina la partida y muestra
las minas restantes.

## Archivos

- `main.cpp`: solicita la configuración e inicia la ventana.
- `juego.h` y `juego.cpp`: controlan el estado de la partida, los eventos y el
  renderizado OpenGL.
- `sonidos.h` y `sonidos.cpp`: reproducen los sonidos del sistema para los
  eventos del juego.
- `tablero.h` y `tablero.cpp`: almacenan las celdas, distribuyen las minas y
  aplican las reglas del tablero.
