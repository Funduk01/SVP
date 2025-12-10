#include "live.h"
#include <cstdlib>
#include <ctime>

Live::Live(int rows, int cols, QObject *parent)
    : QObject(parent), rows_(rows), cols_(cols)
{
    grid_.resize(rows_, std::vector<bool>(cols_, false));
    nextGrid_.resize(rows_, std::vector<bool>(cols_, false));
    std::srand(std::time(nullptr));
}

void Live::setCell(int row, int col, bool alive) {
    if (row >= 0 && row < rows_ && col >= 0 && col < cols_)
        grid_[row][col] = alive;
}

bool Live::getCell(int row, int col) const {
    if (row >= 0 && row < rows_ && col >= 0 && col < cols_)
        return grid_[row][col];
    return false;
}

void Live::randomize() {
    for (int i = 0; i < rows_; ++i)
        for (int j = 0; j < cols_; ++j)
            grid_[i][j] = (std::rand() % 2 == 0);
    generationCount_ = 0;
    emit gridRandomized();
    emit generationChanged(generationCount_);
}

void Live::clear() {
    for (int i = 0; i < rows_; ++i)
        for (int j = 0; j < cols_; ++j)
            grid_[i][j] = false;
    generationCount_ = 0;
    emit gridCleared();
    emit generationChanged(generationCount_);
}

int Live::countNeighbors(int row, int col) const {
    int count = 0;
    for (int i = -1; i <= 1; ++i)
        for (int j = -1; j <= 1; ++j)
            if (i != 0 || j != 0) {
                int ni = row + i;
                int nj = col + j;
                if (ni >= 0 && ni < rows_ && nj >= 0 && nj < cols_ && grid_[ni][nj])
                    count++;
            }
    return count;
}

void Live::nextGeneration() {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            int neighbors = countNeighbors(i, j);
            if (grid_[i][j]) {
                nextGrid_[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                nextGrid_[i][j] = (neighbors == 3);
            }
        }
    }
    std::swap(grid_, nextGrid_);
    generationCount_++;
    emit generationChanged(generationCount_);
}
