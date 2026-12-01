#ifndef TABLERO_H
#define TABLERO_H

/**
 * @brief Almacena las minas, los números adyacentes y el estado visible.
 */
class Tablero {
public:
    /**
     * @brief Construye un tablero y distribuye sus minas aleatoriamente.
     * @param filas Número de filas; debe ser mayor que cero.
     * @param columnas Número de columnas; debe ser mayor que cero.
     * @param minas Número de minas; debe ser menor que el total de celdas.
     * @throws std::invalid_argument Si las dimensiones o la cantidad de minas
     *         no son válidas.
     */
    Tablero(int filas, int columnas, int minas);

    /** @brief Libera la memoria reservada para las celdas del tablero. */
    ~Tablero();

    /** @brief Imprime en la consola las celdas reveladas. */
    void mostrar();

    /** @brief Genera una nueva distribución y oculta todas las celdas. */
    void reiniciar();

    /** @brief Devuelve el número de filas. */
    int obtenerFilas() const;

    /** @brief Devuelve el número de columnas. */
    int obtenerColumnas() const;

    /** @brief Devuelve el número de minas configuradas. */
    int obtenerMinas() const;

    /**
     * @brief Consulta el contenido de una celda.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     * @return -1 si contiene una mina; de lo contrario, minas vecinas.
     */
    int obtenerValor(int fila, int columna) const;

    /**
     * @brief Indica si la celda ya fue revelada.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     */
    bool estaAbierta(int fila, int columna) const;

    /**
     * @brief Indica si la celda tiene una bandera.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     */
    bool tieneBandera(int fila, int columna) const;

    /**
     * @brief Alterna una bandera en una celda cerrada.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     * @return true si la bandera cambió; false si la coordenada no es válida
     *         o la celda ya está abierta.
     */
    bool alternarBandera(int fila, int columna);

    /**
     * @brief Revela una celda y expande las celdas vecinas si está vacía.
     * @param fila Fila de la celda, comenzando en cero.
     * @param columna Columna de la celda, comenzando en cero.
     * @return false si se reveló una mina; true si es segura o la coordenada
     *         está fuera del tablero.
     */
    bool revelarCelda(int fila, int columna);

private:
    int _filas; ///< Número de filas del tablero.
    int _columnas; ///< Número de columnas del tablero.
    int _minas; ///< Cantidad total de minas.
    int** _celdas; ///< -1 representa una mina; otros valores cuentan vecinas.
    bool** _abierto; ///< Indica qué celdas se han revelado.
    bool** _bandera; ///< Indica qué celdas están marcadas por el jugador.

    /** @brief Coloca las minas y calcula los números de las celdas seguras. */
    void inicializarCeldas();

    /** @brief Cuenta las minas vecinas de una celda. */
    int contarMinasAlrededor(int fila, int columna);

    /** @brief Busca coordenadas aleatorias que todavía no tengan una mina. */
    void coordenadasAleatoriasMina(int& fila, int& columna);

    /** @brief Imprime el tablero; puede revelar todo para depuración. */
    void print(bool mostrarTodo = false) const;

    /**
     * @brief Implementación recursiva del revelado de celdas vacías.
     * @return false si la celda contiene una mina; true en otro caso.
     */
    bool revealCell(int fila, int columna);
};

#endif // TABLERO_H