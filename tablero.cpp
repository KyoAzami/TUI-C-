#include "tablero.hpp"
#include <algorithm>
#include <random>
#include <chrono>
#include <iostream>
#include <vector>
using namespace std;

Tablero::Tablero() : limiteActual(5) {}

int Tablero::inicializar(int dificultad) {
    limiteActual = dificultad; 

    int totalCasillas = limiteActual * limiteActual;
    int numPares = totalCasillas / 2;

    const string bancoCaracteres = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@%$&";
    
    vector<char> valores;
    
    for (int i = 0; i < numPares; ++i) {
        char caracter = bancoCaracteres[i];
        valores.push_back(caracter);
        valores.push_back(caracter);
    }

    if (totalCasillas % 2 != 0) {
        valores.push_back('X');
    }

    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(valores.begin(), valores.end(), default_random_engine(seed));

    int k = 0;
    for (int i = 0; i < MAX_FILAS; ++i) {
        for (int j = 0; j < MAX_COLUMNAS; ++j) {

            matriz[i][j].emparejada = false;
            matriz[i][j].visible = false;
            
            if (i < limiteActual && j < limiteActual) {
                matriz[i][j].valor = valores[k];
                k++;
            } else {
                matriz[i][j].valor = ' ';
                matriz[i][j].emparejada = true;
            }
        }
    }
    
    return numPares;
}

Casilla& Tablero::getCasilla(int f, int c) { return matriz[f][c]; }

bool Tablero::esPosicionValida(int f, int c) const {

    if (f < 0 || f >= limiteActual || c < 0 || c >= limiteActual) return false;
    
    return !matriz[f][c].emparejada;
}

int Tablero::obtenerLimite() const {
    return limiteActual;
}

void Tablero::dibujar(bool mostrarValores, int cursorFila, int cursorCol) const {
    cout << "\n    ";

    for(int k=0; k < limiteActual; k++) cout << "  " << k << " ";
    cout << "\n    ";
    for(int k=0; k < limiteActual; k++) cout << "----";
    cout << "\n";

    for (int i = 0; i < limiteActual; ++i) {
        cout << " " << i << " | ";
        for (int j = 0; j < limiteActual; ++j) {
            bool seleccionado = (i == cursorFila && j == cursorCol);
            
            if (seleccionado) cout << "\033[7m";

            char val = matriz[i][j].valor;
            if (matriz[i][j].emparejada || matriz[i][j].visible || mostrarValores) {

                cout << " " << val << " ";
            } else {
                cout << " ? ";
            }

            if (seleccionado) cout << "\033[0m"; 
            cout << "|";
        }
        cout << "\n    ";
        for(int k=0; k < limiteActual; k++) cout << "----";
        cout << "\n";
    }
}
