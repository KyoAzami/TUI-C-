#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>

enum Tecla {
    ARRIBA = 65, ABAJO = 66, DERECHA = 67, IZQUIERDA = 68,
    ENTER = 10, ESCAPE = 27, NINGUNA = 0
};

class Terminal {
private:
    struct termios orig_termios;
public:
    Terminal() { tcgetattr(STDIN_FILENO, &orig_termios); }
    ~Terminal() { deshabilitarRawMode(); }

    void habilitarRawMode() {
        struct termios raw = orig_termios;
        raw.c_lflag &= ~(ECHO | ICANON);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }

    void deshabilitarRawMode() {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    }

    int leerTecla() {
        char c;
        if (read(STDIN_FILENO, &c, 1) <= 0) return NINGUNA;

        if (c == 27) {
            int bytesEsperando;
            
            ioctl(STDIN_FILENO, FIONREAD, &bytesEsperando);

            if (bytesEsperando == 0) return ESCAPE;

            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 0) return ESCAPE;
            if (read(STDIN_FILENO, &seq[1], 1) == 0) return ESCAPE;

            if (seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': return ARRIBA;
                    case 'B': return ABAJO;
                    case 'C': return DERECHA;
                    case 'D': return IZQUIERDA;
                }
            }
        } else if (c == 10) {
            return ENTER;
        }
        return c;
    }

    void limpiarPantalla() { std::cout << "\033[2J\033[H"; }
    void ocultarCursor() { std::cout << "\033[?25l"; }
    void mostrarCursor() { std::cout << "\033[?25h"; }
};
