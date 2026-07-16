#pragma once

#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;
class Bullet
{
private:
	Texture texture;
	Sprite sprite;
	RectangleShape boundingRectangle;
	int xIndex, yIndex;
	Vector2f scale;
	Vector2i dimension;
	float width, height;
	vector<Sprite> bullets;

public:
	Bullet();
	void initialize();
	void load();
	void create(Sprite player, float playerWIdth);
	void update(float deltaTime, vector<Sprite>& enemySprites, unsigned int& points);
	void draw(RenderWindow& window);
};

