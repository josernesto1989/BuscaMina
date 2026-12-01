#ifndef JUEGO_H
#define JUEGO_H

#include "tablero.h"

/**
 * @brief Coordina las reglas del buscaminas y su interfaz OpenGL.
 *
 * La instancia de @p Tablero recibida por el constructor no es propiedad
 * de Juego; debe permanecer viva durante toda la partida.
 */
class Juego
{
public:
    /**
     * @brief Crea una partida asociada al tablero indicado.
     * @param tablero Tablero que contiene el estado de las celdas.
     */
    Juego(Tablero *tablero);

    /** @brief Destruye el controlador sin liberar el tablero asociado. */
    ~Juego();

    /**
     * @brief Registra los eventos gráficos y ejecuta el ciclo principal GLUT.
     *
     * GLUT debe haberse inicializado y debe existir una ventana OpenGL antes
     * de llamar a este método.
     */
    void iniciar();

    /** @brief Actualiza el estado de la partida y comprueba si se ganó. */
    void actualizar();

    /** @brief Dibuja el tablero y los indicadores de la partida. */
    void renderizar();

    /**
     * @brief Abre una celda o alterna una bandera.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     * @param abrirCelda Si es falso, alterna la bandera en lugar de revelar.
     */
    void jugar(int fila, int columna, bool abrirCelda = true);

    /** @brief Restablece el tablero y devuelve la partida al estado inicial. */
    void reiniciar();

    /**
     * @brief Indica si la partida terminó.
     * @return true si se ganó o se perdió; false si sigue en curso.
     */
    bool terminado() const;

    /** @brief Obtiene la cantidad de filas del tablero. */
    int obtenerFilas() const;

    /** @brief Obtiene la cantidad de columnas del tablero. */
    int obtenerColumnas() const;

private:
    Tablero *_tablero; ///< Tablero asociado; Juego no administra su memoria.

    /** @brief Estados posibles de la partida. */
    enum class EstadoJuego
    {
        JUGANDO, ///< La partida acepta movimientos.
        GANADO,  ///< Se revelaron todas las celdas que no contienen minas.
        PERDIDO  ///< Se reveló una celda que contiene una mina.
    } _estado;   ///< Estado actual de la partida.

    void dibujarBandera(int x, int y, int celda);
};

#endif // JUEGO_H