#include "juego.hpp"
#include <thread>
#include <chrono>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

Juego::Juego() : dificultad(4), paresRestantes(4), juegoActivo(false) {}

int Juego::menuPrincipal() {
    vector<string> opciones = {
        "1. Iniciar juego", 
        "2. Mostrar instrucciones", 
        "3. Configurar dificultad", 
        "4. Acerca de", 
        "5. Salir del programa"
    };
    int seleccion = 0;

    while(true) {
        term.limpiarPantalla();
        // TU ARTE ASCII AQUÍ
        cout << endl;
        cout << "##########################################################################" << endl;
        cout << R"(███╗   ███╗███████╗███╗   ███╗ ██████╗ ██████╗  █████╗ ███╗   ███╗ █████╗ 
████╗ ████║██╔════╝████╗ ████║██╔═══██╗██╔══██╗██╔══██╗████╗ ████║██╔══██╗
██╔████╔██║█████╗  ██╔████╔██║██║   ██║██████╔╝███████║██╔████╔██║███████║
██║╚██╔╝██║██╔══╝  ██║╚██╔╝██║██║   ██║██╔══██╗██╔══██║██║╚██╔╝██║██╔══██║
██║ ╚═╝ ██║███████╗██║ ╚═╝ ██║╚██████╔╝██║  ██║██║  ██║██║ ╚═╝ ██║██║  ██║
╚═╝     ╚═╝╚══════╝╚═╝     ╚═╝ ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝╚═╝  ╚═╝)" << endl;
        cout << "##########################################################################" << endl;
        cout << "      Usa las FLECHAS para moverte y ENTER para seleccionar" << endl;
        cout << "##########################################################################" << endl;

        for (size_t i = 0; i < opciones.size(); ++i) {
            if (i == seleccion) cout << "\033[7m > " << opciones[i] << " \033[0m\n";
            else cout << "   " << opciones[i] << "\n";
        }

        int tecla = term.leerTecla();
        if (tecla == ARRIBA) { seleccion--; if (seleccion < 0) seleccion = 4; }
        if (tecla == ABAJO) { seleccion++; if (seleccion > 4) seleccion = 0; }
        if (tecla == ENTER) return seleccion + 1;
    }
}

void Juego::iniciarPartida() {
    term.habilitarRawMode();
    term.ocultarCursor();
    
    juegoActivo = true;
    
    paresRestantes = tablero.inicializar(dificultad);
    
    int limite = tablero.obtenerLimite();
    term.limpiarPantalla();
    cout << "¡MEMORIZALO! (" << limite << "x" << limite << " - " << paresRestantes << " pares)...\n";
    tablero.dibujar(true);
    cout.flush();
    this_thread::sleep_for(chrono::seconds(5));

    int cF = 0, cC = 0;
    int f1 = -1, c1 = -1;
    bool seleccionandoSegunda = false;

    while (juegoActivo && paresRestantes > 0) {
        term.limpiarPantalla();
        cout << "Pares restantes: " << paresRestantes << "\n";
        cout << "[FLECHAS]: Mover | [ENTER]: Seleccionar | [ESC]: Salir\n";
        
        if (seleccionandoSegunda) cout << ">> Selecciona la SEGUNDA carta <<\n";
        else cout << ">> Selecciona la PRIMERA carta <<\n";

        tablero.dibujar(false, cF, cC);

        int tecla = term.leerTecla();

        if (tecla == ARRIBA && cF > 0) cF--;
        if (tecla == ABAJO && cF < limite - 1) cF++;
        if (tecla == IZQUIERDA && cC > 0) cC--;
        if (tecla == DERECHA && cC < limite - 1) cC++;
        
        if (tecla == ESCAPE) {
            juegoActivo = false;
            term.limpiarPantalla();
            cout << "Partida cancelada.\n";
            this_thread::sleep_for(chrono::seconds(1));
        }

        if (tecla == ENTER) {
            if (!tablero.esPosicionValida(cF, cC)) continue;

            if (!seleccionandoSegunda) {
                f1 = cF; c1 = cC;
                tablero.getCasilla(f1, c1).visible = true;
                
                if (tablero.getCasilla(f1, c1).valor == 'X') {
                    term.limpiarPantalla();
                    tablero.dibujar(false, f1, c1);
                    cout << "\n¡Es una casilla vacía (X)! No tiene par.\n";
                    this_thread::sleep_for(chrono::seconds(1));
                    tablero.getCasilla(f1, c1).visible = false;

                    f1 = -1; c1 = -1;
                } else {
                    seleccionandoSegunda = true;
                }

            } else {
                if (cF == f1 && cC == c1) continue; 
                
                int f2 = cF; int c2 = cC;
                tablero.getCasilla(f2, c2).visible = true;
                
                if (tablero.getCasilla(f2, c2).valor == 'X') {
                     term.limpiarPantalla();
                     tablero.dibujar(false, f2, c2);
                     cout << "\n¡Es una casilla vacía (X)!\n";
                     this_thread::sleep_for(chrono::seconds(1));
                     tablero.getCasilla(f1, c1).visible = false;
                     tablero.getCasilla(f2, c2).visible = false;
                     seleccionandoSegunda = false;
                     continue;
                }

                term.limpiarPantalla();
                tablero.dibujar(false, f2, c2);
                this_thread::sleep_for(chrono::seconds(1));

                char v1 = tablero.getCasilla(f1, c1).valor;
                char v2 = tablero.getCasilla(f2, c2).valor;

                if (v1 == v2) {
                    tablero.getCasilla(f1, c1).emparejada = true;
                    tablero.getCasilla(f2, c2).emparejada = true;
                    paresRestantes--;
                } else {
                    tablero.getCasilla(f1, c1).visible = false;
                    tablero.getCasilla(f2, c2).visible = false;
                }
                seleccionandoSegunda = false;
            }
        }
        
        if (paresRestantes == 0) {
            term.limpiarPantalla();
            tablero.dibujar(false);
            cout << "\n¡FELICIDADES! ¡Has limpiado el tablero completo!\n";
            term.leerTecla();
            juegoActivo = false;
        }
    }
    term.deshabilitarRawMode();
    term.mostrarCursor();
}

void Juego::mostrarInstrucciones() {
    term.limpiarPantalla();
    cout << "########################################" << endl;
    cout << "         INSTRUCCIONES DEL JUEGO" << endl;
    cout << "########################################" << endl;
    cout << "* Objetivo: Encontrar pares en el tablero de 5x5." << endl;
    cout << "* Controles: Usa FLECHAS para moverte y ENTER para voltear." << endl;
    cout << "* Para salir de la partida presiona ESC." << endl;
    cout << "\nPresiona cualquier tecla para regresar...";
    term.habilitarRawMode();
    term.leerTecla();
    term.deshabilitarRawMode();
}

void Juego::configurarDificultad() {
    term.habilitarRawMode();
    while (true) {
        term.limpiarPantalla();
        cout << "#############################################" << endl;
        cout << "         CONFIGURAR DIFICULTAD" << endl;
        cout << "#############################################" << endl;
        cout << "Dificultad actual: " << dificultad << " pares." << endl;
        cout << "Usa IZQUIERDA/DERECHA para cambiar. ENTER para confirmar." << endl;

        int tecla = term.leerTecla();
        if (tecla == IZQUIERDA && dificultad > 3) dificultad--;
        if (tecla == DERECHA && dificultad < 5) dificultad++;
        if (tecla == ENTER) break;
    }
    term.deshabilitarRawMode();
}

void Juego::mostrarAcercaDe() {
    term.limpiarPantalla();
    cout << "########################################" << endl;
    cout << "              ACERCA DE" << endl;
    cout << "########################################" << endl;
    cout << "Este proyecto fue desarrollado por:" << endl;
    cout << "- [Ceron Zamudio Jose Angel]" << endl; 
    cout << "- [Garcia Rodriguez Amando Rafael]" << endl;
    cout << "- [Vazquez Lugo Carlos Enrique]" << endl;
    cout << "\nMateria: Introduccion a la programacion" << endl;
    cout << "Licenciatura en Ingenieria de Ciberseguridad e Infraestructura de Computo (LICIC)" << endl;
    cout << "Universidad Veracruzana" << endl;
    cout << "\nPresiona cualquier tecla para regresar...";
    term.habilitarRawMode();
    term.leerTecla();
    term.deshabilitarRawMode();
}

void Juego::salir() const {
    system("cls || clear");
    cout << "¡Gracias por jugar!" << endl; 
}
