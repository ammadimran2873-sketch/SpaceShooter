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

	float timeGap;
public:
	vector <Sprite> enemies;
	float width, height;

public:
	Enemy();
	void initialize();
	void load();
	void create(unsigned windowWidth, unsigned windowHeight);
	void update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Sprite playerSprite, int& playerHealth, float& playerHealthBar);
	void draw(RenderWindow& window);
};

