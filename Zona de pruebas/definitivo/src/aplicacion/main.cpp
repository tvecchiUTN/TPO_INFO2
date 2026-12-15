#include <cr_section_macros.h>
#include "main.h"

#include "MdE_Ascensor.h"
#include "MdE_Comunicacion.h"

extern DfPlayer reproductor;

void initMusic()
{
	reproductor.specify_pbTrack_inFolder(1, 2);
}

Timer tiempoCancion(initMusic, Timer::DEC);

int main( void )
{
    // ── Inicialización — NO modificar ────────────────────────────────────
    inicializacion();
    tiempoCancion.TimerStart(100);
    // ── Loop principal ───────────────────────────────────────────────────
    while( 1 ) 
    {

        MdE_Ascensor(); //Maquina de estados del ascensor
        MdE_Comunicacion(); //Maquina de estados para la comunicacion
        tiempoCancion.TmrEvent();
    }

    return 0;
}
