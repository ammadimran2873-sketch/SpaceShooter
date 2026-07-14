#pragma once

#include <SFML/Graphics.hpp>
#include<iostream>
#include "Bullet.h"
using namespace std;
using namespace sf;
class Player
{
private:
	Texture texture;
	int xIndex, yIndex;
	RectangleShape boundingRectangle;
	Vector2f scale;
	Vector2i dimension;
	float timeGap;

	Font font;
	Text healthText;
	Text pointsText;
	Text gameOver;
	RectangleShape healthBar;
public:
	Sprite sprite;
	float width, height;
	int health;
	Vector2f healthBarSize;
	int points;
public:
	Player();
	void initialize();
	void load();
	void initialPosition(unsigned windowWidth, unsigned windowHeight);
	void update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Bullet& bullet, vector<Sprite>& enemySprites, bool& gameEnd);
	void reduceHealth();
	void draw(RenderWindow& window, Bullet& bullet);
};

