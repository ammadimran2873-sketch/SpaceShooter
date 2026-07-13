#pragma once

#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;
class Enemy
{
private:
	Texture texture;
	Sprite sprite;
	int xIndex, yIndex;
	Vector2f scale;
	Vector2i dimension;
	vector <Sprite> enemies;

	float timeGap;
	float width, height;
public:
	Enemy();
	void initialize();
	void load();
	void create(unsigned windowWidth, unsigned windowHeight);
	void update(unsigned windowWidth, unsigned windowHeight, float deltaTime);
	void draw(RenderWindow& window);
};

