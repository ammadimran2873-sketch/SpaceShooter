#pragma once

#include<iostream>
#include <SFML/Graphics.hpp>
#include<ctime>

#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"

using namespace std;
using namespace sf;
class Game
{
private:
	ContextSettings settings;
	RectangleShape playButton;
	RectangleShape exitButton;
	Vector2f buttonsSize;
	float buttonsOutlineThickness;
	Font font;
	Text spaceShooter;
	Text play;
	Text exit;
	Sprite background;
	Texture backgroundTexture;

	Player player;
	Bullet bullet;
	Enemy enemy;
	Clock clock;
	Time timer;
	bool end;

public:
	unsigned int windowWidth, windowHeight;
	float deltaTime;

public:
	Game();
	void initialize();
	void initializeScreenObjects();
	void screen();
	void load();
	void initializeLoopObjects();
	void loop(RenderWindow & window);
};

