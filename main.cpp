#include "juego.h"

#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <iostream>
#include <sstream>
#include <string>

/**
 * @brief Solicita un entero dentro de un intervalo y valida la entrada.
 * @param mensaje Texto que explica el dato solicitado.
 * @param minimo Valor mínimo permitido, inclusive.
 * @param maximo Valor máximo permitido, inclusive.
 * @param valor Recibe el dato leído.
 * @return true si se leyó un valor válido; false si se cerró la entrada.
 */
bool leerEnteroEnRango(const char* mensaje, int minimo, int maximo, int& valor)
{
    while (true)
    {
        std::cout << mensaje << " [" << minimo << "-" << maximo << "]: ";
        std::string linea;
        if (!std::getline(std::cin, linea))
        {
            std::cerr << "\nNo se recibio un valor. Se cancela el inicio del juego.\n";
            return false;
        }

        std::istringstream entrada(linea);
        int candidato;
        char sobrante;
        if (!(entrada >> candidato) || (entrada >> sobrante))
        {
            std::cout << "Entrada no valida; escribe un numero entero.\n";
            continue;
        }

        if (candidato < minimo || candidato > maximo)
        {
            std::cout << "El valor debe estar entre " << minimo << " y " << maximo << ".\n";
            continue;
        }

        valor = candidato;
        return true;
    }
}

/**
 * @brief Solicita la configuración, inicializa GLUT y lanza la partida.
 * @param argc Cantidad de argumentos recibidos por el proceso.
 * @param argv Argumentos recibidos por el proceso.
 * @return Código de salida del programa cuando termina el ciclo gráfico.
 */
int main(int argc, char** argv)
{
    int filas =10;
    int columnas=10;
    int minas=15;

    std::cout << "Configura tu partida de Buscaminas.\n";
    // if (!leerEnteroEnRango("Filas", 1, 20, filas) ||
    //     !leerEnteroEnRango("Columnas", 1, 20, columnas) ||
    //     !leerEnteroEnRango("Cantidad de minas", 0, filas * columnas - 1, minas))
    // {
    //     return 1;
    // }

    if(argc >3) {
        filas = std::stoi(argv[1]);
        columnas = std::stoi(argv[2]);
        minas = std::stoi(argv[3]);
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(640, 720);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Buscaminas");

    Tablero tablero(filas, columnas, minas);
    Juego juego(&tablero);
    juego.iniciar();
    return 0;
}
