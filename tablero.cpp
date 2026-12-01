#include "tablero.h"
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <stdexcept>

using namespace std;

/**
 * @brief Reserva las estructuras del tablero y genera su distribución inicial.
 * @throws invalid_argument Si las dimensiones o la cantidad de minas son inválidas.
 */
Tablero::Tablero(int filas, int columnas, int minas) : _filas(filas), _columnas(columnas), _minas(minas)
{
    if (filas <= 0 || columnas <= 0 || minas < 0 || minas >= filas * columnas)
    {
        throw invalid_argument("El tablero debe tener dimensiones positivas y menos minas que celdas.");
    }

    _celdas = new int *[_filas];
    _abierto = new bool *[_filas];
    _bandera = new bool *[_filas];
    for (int i = 0; i < _filas; ++i)
    {
        _celdas[i] = new int[_columnas];
        _abierto[i] = new bool[_columnas];
        _bandera[i] = new bool[_columnas];
        for (int j = 0; j < _columnas; ++j)
        {
            _celdas[i][j] = 0;
            _abierto[i][j] = false;
            _bandera[i][j] = false;
        }
    }

    inicializarCeldas();
}

/** @brief Libera cada fila y las matrices dinámicas del tablero. */
Tablero::~Tablero()
{
    for (int i = 0; i < _filas; ++i)
    {
        delete[] _celdas[i];
        delete[] _abierto[i];
        delete[] _bandera[i];
    }
    delete[] _celdas;
    delete[] _abierto;
    delete[] _bandera;
}

/**
 * @brief Reinicializa los valores y genera una nueva ubicación para las minas.
 *
 * La semilla del generador aleatorio se establece una sola vez por proceso,
 * mientras que cada llamada continúa con una nueva secuencia de posiciones.
 */
void Tablero::inicializarCeldas()
{
    for (int i = 0; i < _filas; ++i)
    {
        for (int j = 0; j < _columnas; ++j)
        {
            _celdas[i][j] = 0;
        }
    }

    static bool semillaInicializada = (srand(static_cast<unsigned int>(time(NULL))), true);
    (void)semillaInicializada;
    for (int i = 0; i < _minas; ++i)
    {
        int fila, columna;
        coordenadasAleatoriasMina(fila, columna);
        _celdas[fila][columna] = -1;
    }

    for (int i = 0; i < _filas; ++i)
    {
        for (int j = 0; j < _columnas; ++j)
        {
            if (_celdas[i][j] != -1)
            {
                _celdas[i][j] = contarMinasAlrededor(i, j);
            }
        }
    }
}

/**
 * @brief Cuenta las minas en las ocho posiciones vecinas disponibles.
 * @param fila Fila de la celda que se está calculando.
 * @param columna Columna de la celda que se está calculando.
 * @return Cantidad de minas adyacentes, entre cero y ocho.
 */
int Tablero::contarMinasAlrededor(int fila, int columna)
{
    int minas = 0;
    for (int desplazamientoFila = -1; desplazamientoFila <= 1; ++desplazamientoFila)
    {
        for (int desplazamientoColumna = -1; desplazamientoColumna <= 1; ++desplazamientoColumna)
        {
            const int filaVecina = fila + desplazamientoFila;
            const int columnaVecina = columna + desplazamientoColumna;
            if (filaVecina >= 0 && filaVecina < _filas &&
                columnaVecina >= 0 && columnaVecina < _columnas &&
                _celdas[filaVecina][columnaVecina] == -1)
            {
                ++minas;
            }
        }
    }
    return minas;
}

/**
 * @brief Obtiene al azar una celda que todavía no contiene una mina.
 * @param fila Recibe la fila seleccionada.
 * @param columna Recibe la columna seleccionada.
 */
void Tablero::coordenadasAleatoriasMina(int &fila, int &columna)
{
    do
    {
        fila = rand() % _filas;
        columna = rand() % _columnas;
    } while (_celdas[fila][columna] == -1);
}

/**
 * @brief Imprime el tablero en consola.
 * @param mostrarTodo Si es true, imprime también el contenido de celdas cerradas.
 */
void Tablero::print(bool mostrarTodo) const
{
    for (int i = 0; i < _filas; ++i)
    {
        for (int j = 0; j < _columnas; ++j)
        {
            if (_abierto[i][j] || mostrarTodo)
            {
                if (_celdas[i][j] == -1)
                {
                    cout << "*";
                }
                else
                {
                    cout << ((_celdas[i][j] == 0) ? " " : to_string(_celdas[i][j]));
                }
            }
            else
            {
                cout << "# ";
            }
        }
        cout << endl;
    }
}

/** @brief Muestra en consola únicamente las celdas reveladas. */
void Tablero::mostrar()
{
    print();
}

/** @brief Oculta las celdas y genera una distribución nueva de minas. */
void Tablero::reiniciar()
{
    for (int i = 0; i < _filas; ++i)
    {
        for (int j = 0; j < _columnas; ++j)
        {
            _abierto[i][j] = false;
            _bandera[i][j] = false;
        }
    }
    inicializarCeldas();
}

/** @brief Devuelve la cantidad de filas. */
int Tablero::obtenerFilas() const { return _filas; }

/** @brief Devuelve la cantidad de columnas. */
int Tablero::obtenerColumnas() const { return _columnas; }

/** @brief Devuelve la cantidad de minas configuradas. */
int Tablero::obtenerMinas() const { return _minas; }

/**
 * @brief Consulta el valor interno de una celda.
 * @return -1 para una mina o el número de minas vecinas.
 */
int Tablero::obtenerValor(int fila, int columna) const
{
    return _celdas[fila][columna];
}

/** @brief Indica si la celda ya fue revelada. */
bool Tablero::estaAbierta(int fila, int columna) const
{
    return _abierto[fila][columna];
}

/** @brief Indica si la celda tiene una bandera. */
bool Tablero::tieneBandera(int fila, int columna) const
{
    return _bandera[fila][columna];
}

/**
 * @brief Alterna una bandera cuando la celda está cerrada y dentro del tablero.
 * @return true si se modificó la bandera; false si no se pudo modificar.
 */
bool Tablero::alternarBandera(int fila, int columna)
{
    if (fila < 0 || fila >= _filas || columna < 0 || columna >= _columnas ||
        _abierto[fila][columna])
    {
        return false;
    }
    _bandera[fila][columna] = !_bandera[fila][columna];
    return true;
}

/**
 * @brief Revela una celda y expande recursivamente las celdas vacías vecinas.
 *
 * Las coordenadas fuera del tablero, las celdas ya abiertas y las celdas con
 * bandera se ignoran. Al revelar una celda vacía se intenta abrir cada vecina.
 * @return false si se encontró una mina; true si la celda es segura o no aplica.
 */
bool Tablero::revealCell(int fila, int columna)
{
    if (fila < 0 || fila >= _filas || columna < 0 || columna >= _columnas)
    {
        return true;
    }

    if (_abierto[fila][columna] || _bandera[fila][columna])
    {
        return true;
    }

    _abierto[fila][columna] = true;

    if (_celdas[fila][columna] == -1)
    {
        return false;
    }

    if (_celdas[fila][columna] == 0)
    {
        for (int i = -1; i <= 1; ++i)
        {
            for (int j = -1; j <= 1; ++j)
            {
                if (i != 0 || j != 0)
                {
                    revealCell(fila + i, columna + j);
                }
            }
        }
    }

    return true;
}

/** @brief Interfaz pública para revelar una celda del tablero. */
bool Tablero::revelarCelda(int fila, int columna)
{
    return revealCell(fila, columna);
}