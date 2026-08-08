#include "Grid.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

Grid::Grid(int width, int height)
    : width(width), height(height), generation(0),
      cells(height, std::vector<bool>(width, false)),
      nextCells(height, std::vector<bool>(width, false)) {}

void Grid::randomize(double aliveProbability) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double r = static_cast<double>(std::rand()) / RAND_MAX;
            cells[y][x] = (r < aliveProbability);
        }
    }
    generation = 0;
}

void Grid::loadFromFile(const std::string& path) {
    // Formato simples: cada linha é uma linha do grid,
    // '#' ou 'O' = viva, qualquer outro char (ex: '.') = morta.
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Nao foi possivel abrir o arquivo de padrao: " << path << "\n";
        return;
    }

    std::string line;
    int y = 0;
    while (std::getline(file, line) && y < height) {
        for (int x = 0; x < static_cast<int>(line.size()) && x < width; ++x) {
            char c = line[x];
            cells[y][x] = (c == '#' || c == 'O' || c == '1');
        }
        ++y;
    }
    generation = 0;
}

bool Grid::isAlive(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    return cells[y][x];
}

void Grid::setAlive(int x, int y, bool alive) {
    if (x < 0 || x >= width || y < 0 || y >= height) return;
    cells[y][x] = alive;
}

int Grid::countNeighbors(int x, int y) const {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            if (isAlive(x + dx, y + dy)) ++count;
        }
    }
    return count;
}

void Grid::step() {
    // Regras de Conway:
    // 1. Celula viva com < 2 vizinhos vivos morre (subpopulacao)
    // 2. Celula viva com 2 ou 3 vizinhos vivos sobrevive
    // 3. Celula viva com > 3 vizinhos vivos morre (superpopulacao)
    // 4. Celula morta com exatamente 3 vizinhos vivos nasce (reproducao)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int neighbors = countNeighbors(x, y);
            bool alive = cells[y][x];

            if (alive && (neighbors == 2 || neighbors == 3)) {
                nextCells[y][x] = true;
            } else if (!alive && neighbors == 3) {
                nextCells[y][x] = true;
            } else {
                nextCells[y][x] = false;
            }
        }
    }

    std::swap(cells, nextCells);
    ++generation;
}

int Grid::countAliveCells() const {
    int count = 0;
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            if (cells[y][x]) ++count;
    return count;
}

void Grid::render() const {
    // \x1b[2J limpa a tela e \x1b[H move o cursor para o topo.
    // Limpar a cada frame evita "sujeira" residual se o terminal for
    // menor que o grid (linhas quebram e o \x1b[H sozinho nao apaga tudo).
    std::cout << "\x1b[2J\x1b[H";

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::cout << (cells[y][x] ? "[]" : "  ");
        }
        std::cout << "\n";
    }

    std::cout << "Geracao: " << generation
               << " | Celulas vivas: " << countAliveCells()
               << "   \n";
}
