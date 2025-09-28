#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string RESET = "\033[0m";

#ifdef _WIN32
void enableVirtualTerminalProcessing() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#endif

bool supports256Colors() {
#ifdef _WIN32
    return true;
#else
    const char* term = getenv("TERM");
    if (!term) return false;
    string t(term);
    return (t.find("256color") != string::npos);
#endif
}

bool isDarkBackground(int color) {
    if (color < 16 || color > 231) return true;
    int c = color - 16;
    int r = c / 36;
    int g = (c % 36) / 6;
    int b = c % 6;
    double lum = 0.299*r + 0.587*g + 0.114*b;
    return lum < 3.0;
}

void printColoredText(const string& text, int startBgColor = 196) {
    int colorRange = 231 - startBgColor + 1;
    for (size_t i = 0; i < text.size(); ++i) {
        int bg = startBgColor + (i % colorRange);
        string fg = isDarkBackground(bg) ? "\033[97m" : "\033[30m";
        cout << "\033[48;5;" << bg << "m" << fg << text[i] << RESET;
    }
    cout << endl;
}

int main() {
#ifdef _WIN32
    enableVirtualTerminalProcessing();
#endif

    if (!supports256Colors()) {
        cout << "Terminal no soporta 256 colores." << endl;
        cout << "Mostrando texto sin colores:" << endl;
        cout << " - W E L C O M E - T O - T H E - C Y B E R P U N K - C H E S S - " << endl;
        return 0;
    }

    string text = " - W E L C O M E - T O - T H E - C Y B E R P U N K - C H E S S - ";
    printColoredText(text);

    return 0;
}
