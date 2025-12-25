#include "walls.h"
#include <QDebug>

Walls::Walls(QWidget *parent) : parentWidget(parent) {}

// Generate fixed walls
void Walls::generateWalls(int level)
{
    // Always clear geometry lists first
    wallRects.clear();
    specialRects.clear();

    // Clear existing QLabel widgets
    for (auto w : walls) {
        if (w) w->deleteLater();
    }
    walls.clear();

    for (auto w : specialWalls) {
        if (w) w->deleteLater();
    }
    specialWalls.clear();

    // Wall definition
    struct WallDef { int x, y, w, h; };

    // Edge walls (always present)
    QVector<WallDef> edgeWalls = {
        {0, 0, 10, 400}, {0, 550, 10, 450}, // Left
        {990, 0, 10, 400}, {990, 550, 10, 450}, // Right
        {0, 0, 425, 10}, {575, 0, 425, 10}, // Top
        {0, 940, 425, 10}, {575, 940, 425, 10} // Bottom
    };

    // special purple walls
    QVector<WallDef> specialWallDefs = {
        {425, 0, 150, 10},
        {990, 400, 10, 150},
        {0, 400, 10, 150},
        {425, 940, 150, 10}
    };

    // store special rects (always)
    for (const auto &wd : specialWallDefs) {
        specialRects.append(QRect(wd.x, wd.y, wd.w, wd.h));
    }

    // Level-specific walls
    QVector<WallDef> levelWalls;
    switch(level) {
        case 1:
            levelWalls = {
                {10, 200, 550, 10},
                {550, 200, 10, 310},
                {200, 500, 350, 10},
                {750, 310, 10, 400},
                {200, 700, 550, 10}
            };
            break;

        case 2:
            levelWalls = {
                {160, 250, 10, 450},
                {450, 250, 10, 460},
                {160, 700, 290, 10},
                {800, 250, 10, 460},
                {625, 250, 175, 10}
            };
            break;

        case 3:
            levelWalls = {
                {160, 200, 680, 10},
                {500, 200, 10, 350},
                {160, 725, 680, 10},
                {325, 375, 10, 350},
                {675, 375, 10, 350},
                {160, 200, 10, 350},
                {830, 200, 10, 350}
            };
            break;

        case 4:
            levelWalls = {
                {140, 390, 690, 10},
                {140, 750, 690, 10},
                {200, 200, 10, 400},
                {500, 200, 10, 400},
                {750, 200, 10, 400}
            };
            break;
    }

    // Combine edge + level walls
    QVector<WallDef> allWalls = edgeWalls + levelWalls;

    // Always store rects
    for (const auto &wd : allWalls) {
        wallRects.append(QRect(wd.x, wd.y, wd.w, wd.h));
    }

    // If we have a parent widget (client UI), create visible QLabel walls as before.
    if (parentWidget) {
        // create special wall widgets
        for (const QRect &r : specialRects) {
            QLabel* wall = new QLabel(parentWidget);
            wall->setGeometry(r);
            wall->setStyleSheet("background-color: purple;");
            wall->show();
            specialWalls.append(wall);
        }

        // create visual wall widgets
        for (const QRect &r : wallRects) {
            QLabel* wall = new QLabel(parentWidget);
            wall->setGeometry(r);
            wall->setStyleSheet("background-color: blue;");
            wall->show();
            walls.append(wall);
        }
    }
}

// Collision detection
bool Walls::collidesWithWall(const QRect &rect) const
{
    for (const QRect &r : wallRects) {
        if (r.intersects(rect)) return true;
    }
    return false;
}

bool Walls::bulletHitsWall(QLabel *bulletLabel)
{
    if (!bulletLabel) return false;
    QRect bulletRect = bulletLabel->geometry();
    return collidesWithWall(bulletRect);
}

bool Walls::playerTouchesSpecialWall(const QRect &playerRect) const {
    for (const QRect &r : specialRects) {
        if (r.intersects(playerRect)) return true;
    }
    return false;
}

void Walls::clearAllWalls()
{
    // delete normal walls
    for (auto w : walls) {
        if (w) w->deleteLater();
    }
    walls.clear();

    // delete special walls
    for (auto w : specialWalls) {
        if (w) w->deleteLater();
    }
    specialWalls.clear();

    // clear stored geometry
    wallRects.clear();
    specialRects.clear();
}

