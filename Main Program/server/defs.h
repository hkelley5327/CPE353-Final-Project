#ifndef DEFS_H
#define DEFS_H

// centralized list of parameters
const int DEFAULT_PORT = 5678; // Changeable port number for default
const int MAX_CLIENTS = 4;

const int LEVEL_SELECT = 1; // Levels 1-4
const int NUMBER_ENEMIES = 15; // Number of enemies generated in level
const int CHASE_DELAY = 1000; // delay until enemies start to chase/shoot at player after spawn

const int ENEMY_CHASE_RADIUS = 500; // distance to begin chasing
const int ENEMY_FIRE_RADIUS  = 500; // distance to begin shooting
const double ENEMY_SPEED = 1.1; // enemy movement speed

const int PLAYER_FPS = 25; // Time between player sprite movement in milliseconds
const int PLAYER_STEP = 5; // Number of pixels each player step is
const int BULLET_FPS= 16; // Time between bullet sprite movement in milliseconds

const int PLAYER_BULLET_SPEED = 4; // Speed of player bulet
const double ENEMY_BULLET_SPEED = 2.5; // Speed of enemy bulet
const int ENEMY_FIRE_RATE = 4000; // Enemies fire every X seconds

const int GRACE_PERIOD = 1000; // Time that player is immune after a collision occurs

const int SCREEN_WIDTH = 1000;
const int SCREEN_HEIGHT = 950;

const int PLAYER_WIDTH = 50; // Player dimensions
const int PLAYER_HEIGHT = 50;

const int ENEMY_WIDTH = 50; // Enemy dimensions
const int ENEMY_HEIGHT = 50;

const int PLAYER_BULLET_WIDTH = 20; // Bullet dimensions
const int PLAYER_BULLET_HEIGHT = 20;

const int ENEMY_BULLET_WIDTH = 15; // Bullet dimensions
const int ENEMY_BULLET_HEIGHT = 15;

const int WALL_THICKNESS = 10;

const int SHOOT_COOLDOWN = 10; // ms


#endif // DEFS_H
