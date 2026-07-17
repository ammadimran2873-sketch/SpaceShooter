#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include<iostream>

#include "Bullet.h"

using namespace std;
using namespace sf;
class Player
{
private:
	Texture texture;
	int xIndex, yIndex;
	Vector2f scale;
	Vector2i dimension;
	float timeGap;

	Font font;
	float width, height;
	Text healthText;
	Text pointsText;
	Text gameOver;
	unsigned int points;
	RectangleShape healthBar;
	RectangleShape boundingRectangle;

	// Sound
	SoundBuffer buffer;
	Sound gunShot;
	
public:
	Sprite sprite;
	int health;
	Vector2f healthBarSize;

public:
	Player();
	void initialize();
	void load();
	void initialPosition(unsigned windowWidth, unsigned windowHeight);
	void update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Bullet& bullet, vector<Sprite>& enemySprites, bool& gameEnd);
	void draw(RenderWindow& window, Bullet& bullet, bool& gameEnd);
};

