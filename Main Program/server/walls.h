#ifndef WALLS_H
#define WALLS_H

#include <QLabel>
#include <QVector>
#include <QPointer>
#include <QWidget>
#include <QRect>

#include "defs.h"

class Walls
{
public:
    Walls(QWidget *parent = nullptr);

        void clearAllWalls();

    // Generate fixed walls at specific positions
    void generateWalls(int level);

    // For UI code (client) returns QLabel widgets (may be empty on server)
    const QVector<QPointer<QLabel>>& getWalls() const { return walls; }
    const QVector<QPointer<QLabel>>& getSpecialWalls() const { return specialWalls; }

    // For server and collision checks always valid geometry lists
    const QVector<QRect>& getWallRects() const { return wallRects; }
    const QVector<QRect>& getSpecialRects() const { return specialRects; }

    // Collision checks (use rect lists internally)
    bool collidesWithWall(const QRect &rect) const;
    bool bulletHitsWall(QLabel *bulletLabel);
    bool playerTouchesSpecialWall(const QRect &playerRect) const;

private:
    QWidget *parentWidget = nullptr;
    QVector<QPointer<QLabel>> walls;
    QVector<QPointer<QLabel>> specialWalls;

    // geometry-only storage used by server and client
    QVector<QRect> wallRects;
    QVector<QRect> specialRects;
};

#endif // WALLS_H
