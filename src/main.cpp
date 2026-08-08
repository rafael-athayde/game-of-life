#include "Grid.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <cstring>

#if defined(_WIN32)
#include <windows.h>
#endif

struct Options {
    int width = 35;
    int height = 18;
    int delayMs = 150;
    long long maxGenerations = -1; // -1 = infinito
    double density = 0.3;
    std::string patternFile;
};

void printUsage(const char* progName) {
    std::cout << "Uso: " << progName << " [opcoes]\n"
              << "  -w <n>        Largura do grid (padrao: 40)\n"
              << "  -h <n>        Altura do grid (padrao: 20)\n"
              << "  -d <ms>       Delay entre geracoes em ms (padrao: 150)\n"
              << "  -g <n>        Numero maximo de geracoes (padrao: infinito)\n"
              << "  -p <arquivo>  Carrega padrao inicial de um arquivo\n"
              << "  -r <0.0-1.0>  Probabilidade de celula viva no random (padrao: 0.3)\n"
              << "  --help        Mostra esta mensagem\n";
}

Options parseArgs(int argc, char* argv[]) {
    Options opt;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help") {
            printUsage(argv[0]);
            std::exit(0);
        } else if (arg == "-w" && i + 1 < argc) {
            opt.width = std::stoi(argv[++i]);
        } else if (arg == "-h" && i + 1 < argc) {
            opt.height = std::stoi(argv[++i]);
        } else if (arg == "-d" && i + 1 < argc) {
            opt.delayMs = std::stoi(argv[++i]);
        } else if (arg == "-g" && i + 1 < argc) {
            opt.maxGenerations = std::stoll(argv[++i]);
        } else if (arg == "-p" && i + 1 < argc) {
            opt.patternFile = argv[++i];
        } else if (arg == "-r" && i + 1 < argc) {
            opt.density = std::stod(argv[++i]);
        }
    }
    return opt;
}

int main(int argc, char* argv[]) {
#if defined(_WIN32)
    // Habilita sequencias ANSI no console do Windows (funciona no cmd/PowerShell modernos)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    Options opt = parseArgs(argc, argv);

    Grid grid(opt.width, opt.height);

    if (!opt.patternFile.empty()) {
        grid.loadFromFile(opt.patternFile);
    } else {
        grid.randomize(opt.density);
    }

    std::cout << "\x1b[2J"; // limpa a tela uma vez no inicio

    long long gen = 0;
    while (opt.maxGenerations < 0 || gen < opt.maxGenerations) {
        grid.render();

        if (grid.countAliveCells() == 0) {
            std::cout << "\nTodas as celulas morreram. Simulacao encerrada.\n";
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(opt.delayMs));
        grid.step();
        ++gen;
    }

    return 0;
}
