#include <QTest>
#include <QSignalSpy>
#include "live.h"

class LiveTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() {
        qDebug() << "=== Тестирование Live ===";
    }

    void testConstructor() {
        Live game(10, 15);
        QCOMPARE(game.getRows(), 10);
        QCOMPARE(game.getCols(), 15);
    }

    void testSetGetCell() {
        Live game(5, 5);

        game.setCell(2, 2, true);
        QVERIFY(game.getCell(2, 2));

        game.setCell(2, 2, false);
        QVERIFY(!game.getCell(2, 2));
    }

    void testClear() {
        Live game(3, 3);

        game.setCell(0, 0, true);
        game.setCell(1, 1, true);

        game.clear();

        QVERIFY(!game.getCell(0, 0));
        QVERIFY(!game.getCell(1, 1));
    }

    void testRandomize() {
        Live game(10, 10);
        game.randomize();

        // Проверяем что хоть одна клетка живая
        bool hasAlive = false;
        for (int i = 0; i < 10; ++i) {
            for (int j = 0; j < 10; ++j) {
                if (game.getCell(i, j)) {
                    hasAlive = true;
                    break;
                }
            }
            if (hasAlive) break;
        }
        QVERIFY(hasAlive);
    }

    void testGameRules() {
        // Правило: одиночная клетка умирает
        Live game(3, 3);
        game.setCell(1, 1, true);
        game.nextGeneration();
        QVERIFY(!game.getCell(1, 1));
    }

    void testSignals() {
        Live game(5, 5);
        QSignalSpy spy(&game, &Live::generationChanged);

        game.nextGeneration();
        QCOMPARE(spy.count(), 1);
    }

    void cleanupTestCase() {
        qDebug() << "=== Тестирование завершено ===";
    }
};

QTEST_APPLESS_MAIN(LiveTest)
#include "test_live.moc"
