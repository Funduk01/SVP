#ifndef LIVE_H
#define LIVE_H

#include <QObject>
#include <vector>

class Live : public QObject
{
    Q_OBJECT

public:
    explicit Live(int rows = 30, int cols = 40, QObject *parent = nullptr);

    void setCell(int row, int col, bool alive);
    bool getCell(int row, int col) const;
    void randomize();
    void clear();
    void nextGeneration();

    int getRows() const { return rows_; }
    int getCols() const { return cols_; }
    int getGenerationCount() const { return generationCount_; }

signals:
    void gridCleared();
    void gridRandomized();
    void generationChanged(int generation);

private:
    int rows_, cols_;
    int generationCount_ = 0;
    std::vector<std::vector<bool>> grid_;
    std::vector<std::vector<bool>> nextGrid_;

    int countNeighbors(int row, int col) const;
};

#endif // LIVE_H
