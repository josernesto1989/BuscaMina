#include "juego.h"
#include "sonidos.h"

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#include <GL/glu.h>
#endif
#include <algorithm>
#include <cstdlib>
#include <string>

namespace
{
    /** @brief Instancia que reciben los callbacks estáticos de GLUT. */
    Juego *juegoActual = nullptr;

    /** @brief Dimensiones actuales de la ventana, en píxeles. */
    int anchoVentana = 640;
    int altoVentana = 720;

    /** @brief Separación horizontal mínima entre el tablero y la ventana. */
    const int margenTablero = 48;

    /**
     * @brief Calcula el tamaño de celda que cabe en la ventana actual.
     * @return Lado de una celda en píxeles, limitado a un máximo de 52.
     */
    int tamanoCelda()
    {
        const int filas = juegoActual->obtenerFilas();
        const int columnas = juegoActual->obtenerColumnas();
        const int anchoDisponible = std::max(1, anchoVentana - margenTablero * 2);
        const int altoDisponible = std::max(1, altoVentana - 190);
        return std::max(1, std::min(52, std::min(anchoDisponible / columnas, altoDisponible / filas)));
    }

    /** @brief Calcula la coordenada horizontal del borde izquierdo del tablero. */
    int inicioTableroX()
    {
        return (anchoVentana - juegoActual->obtenerColumnas() * tamanoCelda()) / 2;
    }

    /** @brief Devuelve la coordenada vertical inferior del tablero. */
    int inicioTableroY()
    {
        return 54;
    }

    /** @brief Establece el color RGB usado por las primitivas OpenGL. */
    void color(float rojo, float verde, float azul)
    {
        glColor3f(rojo, verde, azul);
    }

    /** @brief Dibuja un rectángulo relleno desde su esquina inferior izquierda. */
    void rectangulo(float x, float y, float ancho, float alto)
    {
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + ancho, y);
        glVertex2f(x + ancho, y + alto);
        glVertex2f(x, y + alto);
        glEnd();
    }

    /** @brief Dibuja una cadena con una fuente bitmap de GLUT. */
    void texto(float x, float y, const std::string &contenido, void *fuente = GLUT_BITMAP_HELVETICA_18)
    {
        glRasterPos2f(x, y);
        for (unsigned char caracter : contenido)
        {
            glutBitmapCharacter(fuente, caracter);
        }
    }

    /** @brief Callback de GLUT que redibuja el contenido de la ventana. */
    void mostrar()
    {
        glClear(GL_COLOR_BUFFER_BIT);
        juegoActual->renderizar();
        glutSwapBuffers();
    }

    /**
     * @brief Ajusta la proyección ortográfica al tamaño nuevo de la ventana.
     * @param ancho Nuevo ancho en píxeles.
     * @param alto Nuevo alto en píxeles.
     */
    void cambiarTamano(int ancho, int alto)
    {
        anchoVentana = std::max(1, ancho);
        altoVentana = std::max(1, alto);
        glViewport(0, 0, anchoVentana, altoVentana);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, anchoVentana, 0, altoVentana);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glutPostRedisplay();
    }

    /**
     * @brief Traduce los clics del ratón a movimientos sobre el tablero.
     *
     * Las filas dibujadas desde abajo se convierten al orden lógico del tablero,
     * donde la fila cero está en la parte superior.
     */
    void raton(int boton, int estado, int x, int y)
    {
        if (estado != GLUT_DOWN || juegoActual->terminado())
        {
            return;
        }

        const int celda = tamanoCelda();
        const int coordenadaX = x - inicioTableroX();
        const int coordenadaY = altoVentana - y - inicioTableroY();
        if (coordenadaX < 0 ||
            coordenadaX >= juegoActual->obtenerColumnas() * celda ||
            coordenadaY < 0 ||
            coordenadaY >= juegoActual->obtenerFilas() * celda)
        {
            return;
        }

        const int columna = coordenadaX / celda;
        const int filaDesdeAbajo = coordenadaY / celda;
        const int fila = juegoActual->obtenerFilas() - 1 - filaDesdeAbajo;

        if (boton == GLUT_LEFT_BUTTON)
        {
            juegoActual->jugar(fila, columna);
        }
        else if (boton == GLUT_RIGHT_BUTTON)
        {
            juegoActual->jugar(fila, columna, false);
        }
        glutPostRedisplay();
    }

    /**
     * @brief Procesa los atajos de teclado.
     * @param tecla Tecla ASCII recibida por GLUT.
     */
    void teclado(unsigned char tecla, int, int)
    {
        if (tecla == 'r' || tecla == 'R')
        {
            juegoActual->reiniciar();
            glutPostRedisplay();
        }
        else if (tecla == 27)
        {
            std::exit(0);
        }
    }
}

/**
 * @brief Crea el controlador de una partida.
 * @param tablero Tablero existente que permanece bajo propiedad del llamador.
 */
Juego::Juego(Tablero *tablero) : _tablero(tablero), _estado(EstadoJuego::JUGANDO)
{
}

/** @brief No libera el tablero porque pertenece al código llamador. */
Juego::~Juego() = default;

/** @brief Conecta los callbacks de GLUT y comienza el ciclo de eventos. */
void Juego::iniciar()
{
    juegoActual = this;
    glClearColor(0.08f, 0.11f, 0.16f, 1.0f);
    glutDisplayFunc(mostrar);
    glutReshapeFunc(cambiarTamano);
    glutMouseFunc(raton);
    glutKeyboardFunc(teclado);
    glutMainLoop();
}

/**
 * @brief Comprueba si todas las celdas seguras ya fueron reveladas.
 *
 * Las celdas con bandera no cuentan como reveladas; solo se gana al descubrir
 * todas las celdas que no contienen minas.
 */
void Juego::actualizar()
{
    int celdasSegurasAbiertas = 0;
    for (int fila = 0; fila < _tablero->obtenerFilas(); ++fila)
    {
        for (int columna = 0; columna < _tablero->obtenerColumnas(); ++columna)
        {
            if (_tablero->estaAbierta(fila, columna) &&
                _tablero->obtenerValor(fila, columna) != -1)
            {
                ++celdasSegurasAbiertas;
            }
        }
    }

    if (celdasSegurasAbiertas == _tablero->obtenerFilas() * _tablero->obtenerColumnas() -
                                     _tablero->obtenerMinas())
    {
        if (_estado != EstadoJuego::GANADO)
        {
            _estado = EstadoJuego::GANADO;
            reproducirSonido(EventoSonido::GANAR);
        }
    }
}

/**
 * @brief Aplica una acción del jugador si la partida sigue activa.
 * @param fila Fila de la celda seleccionada.
 * @param columna Columna de la celda seleccionada.
 * @param abrirCelda Si es falso, la acción alterna una bandera.
 */
void Juego::jugar(int fila, int columna, bool abrirCelda)
{
    if (_estado != EstadoJuego::JUGANDO)
    {
        return;
    }

    if (fila < 0 || fila >= _tablero->obtenerFilas() ||
        columna < 0 || columna >= _tablero->obtenerColumnas())
    {
        return;
    }

    if (!abrirCelda)
    {
        if (_tablero->alternarBandera(fila, columna))
        {
            reproducirSonido(EventoSonido::BANDERA);
        }
        return;
    }

    if (_tablero->estaAbierta(fila, columna) ||
        _tablero->tieneBandera(fila, columna))
    {
        return;
    }

    if (!_tablero->revelarCelda(fila, columna))
    {
        _estado = EstadoJuego::PERDIDO;
        reproducirSonido(EventoSonido::MINA);
        return;
    }

    if (_tablero->obtenerValor(fila, columna) > -1)
    {
        reproducirSonido(EventoSonido::NUMERO);
    }
    actualizar();
}

/** @brief Restablece el modelo y el estado de la partida. */
void Juego::reiniciar()
{
    _tablero->reiniciar();
    _estado = EstadoJuego::JUGANDO;
}

/** @brief Indica si el estado actual es victoria o derrota. */
bool Juego::terminado() const
{
    return _estado != EstadoJuego::JUGANDO;
}

/** @brief Delega al tablero la consulta de sus filas. */
int Juego::obtenerFilas() const
{
    return _tablero->obtenerFilas();
}

/** @brief Delega al tablero la consulta de sus columnas. */
int Juego::obtenerColumnas() const
{
    return _tablero->obtenerColumnas();
}

/**
 * @brief Dibuja la información de estado y cada celda del tablero.
 *
 * Las celdas se dibujan de arriba hacia abajo para conservar el mismo orden
 * de filas que usa la lógica del juego. En cada celda se representa su
 * contenido, el estado revelado y la posible bandera.
 */
void Juego::renderizar()
{
    const int celda = tamanoCelda();
    const int origenX = inicioTableroX();
    const int origenY = inicioTableroY();
    int banderas = 0;

    color(0.93f, 0.95f, 0.98f);
    texto(32, altoVentana - 54, "BUSCAMINAS", GLUT_BITMAP_HELVETICA_18);
    color(0.64f, 0.70f, 0.78f);
    texto(32, altoVentana - 80, "Click izquierdo: revelar   |   Click derecho: bandera   |   R: reiniciar");

    std::string estado = "Minas: " + std::to_string(_tablero->obtenerMinas());
    if (_estado == EstadoJuego::GANADO)
    {
        estado += "    Ganaste! Pulsa R para jugar de nuevo.";
        color(0.35f, 0.86f, 0.59f);
    }
    else if (_estado == EstadoJuego::PERDIDO)
    {
        estado += "    Mina encontrada. Pulsa R para intentarlo otra vez.";
        color(1.0f, 0.42f, 0.40f);
    }
    else
    {
        color(0.86f, 0.89f, 0.93f);
    }
    texto(32, altoVentana - 116, estado);

    for (int fila = 0; fila < _tablero->obtenerFilas(); ++fila)
    {
        for (int columna = 0; columna < _tablero->obtenerColumnas(); ++columna)
        {
            const int valor = _tablero->obtenerValor(fila, columna);
            const bool abierta = _tablero->estaAbierta(fila, columna);
            const bool bandera = _tablero->tieneBandera(fila, columna);
            const float x = static_cast<float>(origenX + columna * celda);
            const float y = static_cast<float>(origenY +
                                               (_tablero->obtenerFilas() - 1 - fila) * celda);

            if (bandera)
            {
                ++banderas;
            }

            if (abierta || (_estado == EstadoJuego::PERDIDO && valor == -1))
            {
                color(valor == -1 ? 0.76f : 0.82f,
                      valor == -1 ? 0.24f : 0.85f,
                      valor == -1 ? 0.25f : 0.89f);
                dibujarBandera(static_cast<int>(x), static_cast<int>(y), celda);
            }
            else
            {
                color(0.19f, 0.25f, 0.34f);
            }
            rectangulo(x + 1, y + 1, celda - 2, celda - 2);

            if (bandera)
            {
                dibujarBandera(static_cast<int>(x), static_cast<int>(y), celda);
            }
            else if ((abierta || (_estado == EstadoJuego::PERDIDO && valor == -1)) &&
                     valor == -1)
            {
                dibujarBandera(static_cast<int>(x), static_cast<int>(y), celda);
            }
            else if (abierta && valor > 0)
            {
                const float colores[8][3] = {
                    {0.15f, 0.40f, 0.82f}, {0.15f, 0.60f, 0.35f}, {0.84f, 0.24f, 0.22f}, {0.34f, 0.30f, 0.72f}, {0.67f, 0.24f, 0.20f}, {0.15f, 0.62f, 0.63f}, {0.25f, 0.27f, 0.30f}, {0.48f, 0.48f, 0.48f}};
                color(colores[valor - 1][0], colores[valor - 1][1], colores[valor - 1][2]);
                texto(x + celda * 0.36f, y + celda * 0.28f, std::to_string(valor));
            }
        }
    }

    color(0.64f, 0.70f, 0.78f);
    texto(32, 24, "Banderas: " + std::to_string(banderas) + "    Minas restantes: " + std::to_string(_tablero->obtenerMinas() - banderas));
}

void Juego::dibujarBandera(int x, int y, int celda)
{
    color(1.0f, 0.48f, 0.30f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + celda * 0.32f, y + celda * 0.24f);
    glVertex2f(x + celda * 0.32f, y + celda * 0.76f);
    glVertex2f(x + celda * 0.75f, y + celda * 0.62f);
    glEnd();
    color(0.94f, 0.95f, 0.98f);
    rectangulo(x + celda * 0.28f, y + celda * 0.20f, 2, celda * 0.58f);
}