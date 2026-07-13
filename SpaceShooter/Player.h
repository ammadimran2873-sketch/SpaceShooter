#pragma once

#include<iostream>
#include <SFML/Graphics.hpp>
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
public:
	Sprite sprite;
	float width, height;
public:
	Player();
	void initialize();
	void load();
	void initialPosition(unsigned windowWidth, unsigned windowHeight);
	void update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Bullet& bullet);
	void draw(RenderWindow& window, Bullet& bullet);
};

