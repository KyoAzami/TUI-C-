#include "casilla.hpp"

const int MAX_FILAS = 5;
const int MAX_COLUMNAS = 5;

class Tablero {
private:
    Casilla matriz[MAX_FILAS][MAX_COLUMNAS];
    int limiteActual; // Define si jugamos en 3x3, 4x4 o 5x5

public:
    Tablero();
    // inicializar ahora devuelve cuántos pares se crearon para que el Juego sepa cuándo ganar
    int inicializar(int dificultad); 
    
    void dibujar(bool mostrarValores, int cursorFila = -1, int cursorCol = -1) const;
    Casilla& getCasilla(int f, int c);
    
    bool esPosicionValida(int f, int c) const;
    int obtenerLimite() const; // Getter para el cursor
};
