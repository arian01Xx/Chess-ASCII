#include <iostream>
#include <iomanip>
using namespace std;

void mostrar_colores_ansi() {
    for (int i = 0; i < 256; i++) {
        // Fondo de color + texto blanco con el número
        cout << "\033[48;5;" << i << "m"    // fondo
             << "\033[38;5;15m"             // texto blanco
             << setw(4) << i                // número del color
             << "\033[0m";                  // reset

        if ((i + 1) % 16 == 0) cout << endl;
    }
}


int main(){
    mostrar_colores_ansi();
    return 0;
}