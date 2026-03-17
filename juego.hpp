#include "tablero.hpp"
#include "terminal.hpp"

class Juego {
private:
    Tablero tablero;
    Terminal term;
    int dificultad;
    int paresRestantes;
    bool juegoActivo;

public:
    Juego();
    void iniciarPartida();
    void mostrarInstrucciones();
    void configurarDificultad();
    void mostrarAcercaDe();
    void salir() const;
    
    int menuPrincipal(); 
};
