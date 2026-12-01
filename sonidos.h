#ifndef SONIDOS_H
#define SONIDOS_H

/** @brief Eventos del juego que tienen un sonido asociado. */
enum class EventoSonido
{
    BANDERA,
    NUMERO,
    MINA,
    GANAR
};

/** @brief Reproduce el sonido del sistema asociado al evento indicado. */
void reproducirSonido(EventoSonido evento);

#endif // SONIDOS_H
