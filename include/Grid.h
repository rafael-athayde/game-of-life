#ifndef GRID_H
#define GRID_H

#include <vector>
#include <string>

class Grid {
public:
    Grid(int width, int height);

    void randomize(double aliveProbability = 0.3);
    void loadFromFile(const std::string& path);
    void step();                 // avança uma geração aplicando as regras
    void render() const;         // desenha o grid no terminal

    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool alive);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    long long getGeneration() const { return generation; }
    int countAliveCells() const;

private:
    int width;
    int height;
    long long generation;
    std::vector<std::vector<bool>> cells;
    std::vector<std::vector<bool>> nextCells;

    int countNeighbors(int x, int y) const;
};

#endif
