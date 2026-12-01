#include "sonidos.h"

#ifdef __APPLE__
#include <AudioToolbox/AudioToolbox.h>
#include <cstddef>
#include <iostream>
#include <string>

void reproducirSonido(EventoSonido evento)
{
    static SystemSoundID sonidos[4] = {};
    static bool cargados[4] = {};

    std::size_t indice;
    const char *nombre;
    switch (evento)
    {
    case EventoSonido::BANDERA:
        indice = 0;
        nombre = "Pop";
        break;
    case EventoSonido::NUMERO:
        indice = 1;
        nombre = "Tink";
        break;
    case EventoSonido::MINA:
        indice = 2;
        nombre = "Basso";
        break;
    case EventoSonido::GANAR:
        indice = 3;
        nombre = "Glass";
        break;
    default:
        std::cerr << "Evento de sonido desconocido.\n";
        return;
    }

    if (!cargados[indice])
    {
        const std::string ruta = std::string("/System/Library/Sounds/") +
                                 nombre + ".aiff";
        CFURLRef url = CFURLCreateFromFileSystemRepresentation(
            kCFAllocatorDefault,
            reinterpret_cast<const UInt8 *>(ruta.c_str()),
            ruta.length(),
            false);
        if (url == nullptr)
        {
            std::cerr << "No se pudo crear la URL del sonido: " << ruta << '\n';
            return;
        }

        const OSStatus resultado = AudioServicesCreateSystemSoundID(url, &sonidos[indice]);
        CFRelease(url);
        if (resultado != noErr)
        {
            std::cerr << "No se pudo cargar el sonido " << ruta
                      << " (AudioServices: " << resultado << ").\n";
            return;
        }
        cargados[indice] = true;
    }

    AudioServicesPlayAlertSound(sonidos[indice]);
}
#elif defined(__linux__)
#include <alsa/asoundlib.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

namespace
{
    struct Nota
    {
        double frecuencia;
        int duracionMs;
    };

    void reproducirNotas(const Nota *notas, std::size_t cantidad)
    {
        constexpr unsigned int frecuenciaMuestreo = 44100;
        constexpr std::size_t pausaFrames = frecuenciaMuestreo / 40;
        std::vector<std::int16_t> muestras;

        for (std::size_t nota = 0; nota < cantidad; ++nota)
        {
            const std::size_t frames =
                frecuenciaMuestreo * static_cast<std::size_t>(notas[nota].duracionMs) / 1000;
            const std::size_t inicio = muestras.size();
            muestras.resize(inicio + frames + (nota + 1 < cantidad ? pausaFrames : 0));

            for (std::size_t frame = 0; frame < frames; ++frame)
            {
                const double rampa = frecuenciaMuestreo * 0.008;
                const double ataque = std::min(1.0, frame / rampa);
                const double salida = std::min(1.0, (frames - frame - 1) / rampa);
                const double envolvente = std::min(ataque, salida);
                const double fase = 2.0 * 3.14159265358979323846 *
                                    notas[nota].frecuencia * frame / frecuenciaMuestreo;
                muestras[inicio + frame] = static_cast<std::int16_t>(
                    std::sin(fase) * envolvente * 0.2 *
                    std::numeric_limits<std::int16_t>::max());
            }
            std::fill(muestras.begin() + inicio + frames, muestras.end(), 0);
        }

        snd_pcm_t *pcm = nullptr;
        int resultado = snd_pcm_open(&pcm, "default", SND_PCM_STREAM_PLAYBACK, 0);
        if (resultado < 0)
        {
            std::cerr << "No se pudo abrir la salida de audio ALSA: "
                      << snd_strerror(resultado) << '\n';
            return;
        }

        resultado = snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE,
                                       SND_PCM_ACCESS_RW_INTERLEAVED, 1,
                                       frecuenciaMuestreo, 1, 100000);
        if (resultado < 0)
        {
            std::cerr << "No se pudo configurar la salida de audio ALSA: "
                      << snd_strerror(resultado) << '\n';
            snd_pcm_close(pcm);
            return;
        }

        std::size_t escrito = 0;
        while (escrito < muestras.size())
        {
            const snd_pcm_sframes_t frames = snd_pcm_writei(
                pcm, muestras.data() + escrito, muestras.size() - escrito);
            if (frames < 0)
            {
                resultado = snd_pcm_recover(pcm, static_cast<int>(frames), 1);
                if (resultado < 0)
                {
                    std::cerr << "Error al reproducir audio ALSA: "
                              << snd_strerror(resultado) << '\n';
                    break;
                }
            }
            else
            {
                escrito += static_cast<std::size_t>(frames);
            }
        }

        snd_pcm_drain(pcm);
        snd_pcm_close(pcm);
    }
}

void reproducirSonido(EventoSonido evento)
{
    static const Nota bandera[] = {{660.0, 80}};
    static const Nota numero[] = {{880.0, 80}};
    static const Nota mina[] = {{220.0, 130}, {110.0, 180}};
    static const Nota ganar[] = {{523.25, 100}, {659.25, 100}, {783.99, 160}};

    switch (evento)
    {
    case EventoSonido::BANDERA:
        reproducirNotas(bandera, sizeof(bandera) / sizeof(bandera[0]));
        break;
    case EventoSonido::NUMERO:
        reproducirNotas(numero, sizeof(numero) / sizeof(numero[0]));
        break;
    case EventoSonido::MINA:
        reproducirNotas(mina, sizeof(mina) / sizeof(mina[0]));
        break;
    case EventoSonido::GANAR:
        reproducirNotas(ganar, sizeof(ganar) / sizeof(ganar[0]));
        break;
    default:
        std::cerr << "Evento de sonido desconocido.\n";
        break;
    }
}
#else
#error "La reproducción de sonido solo está configurada para macOS y Linux."
#endif
