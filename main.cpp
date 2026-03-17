#include "juego.hpp"
int main() {
    Juego juego;
    Terminal term;
    bool salir = false;

    while (!salir) {
        term.habilitarRawMode();
        term.ocultarCursor();
        
        int opcion = juego.menuPrincipal();
        
        term.deshabilitarRawMode();
        term.mostrarCursor();

        switch (opcion) {
            case 1: juego.iniciarPartida(); break;
            case 2: juego.mostrarInstrucciones(); break;
            case 3: juego.configurarDificultad(); break;
            case 4: juego.mostrarAcercaDe(); break;
            case 5: juego.salir(); salir = true; break;
        }
    }
    return 0;
}
