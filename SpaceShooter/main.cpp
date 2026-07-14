#include <SFML/Graphics.hpp>
#include<iostream>

#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"
using namespace std;
using namespace sf;
int main()
{
	srand(time(0));
	ContextSettings settings;
	settings.antiAliasingLevel = 8;
	unsigned int windowWidth = 800, windowHeight = 800;
	//---------------------------WindowInitialize------------------------------------
	RenderWindow window(VideoMode({ windowWidth, windowHeight }), "SpaceShooter", Style::Default, State::Windowed, settings);
	//---------------------------WindowInitialize------------------------------------

	//---------------------------ObjectsInitialize------------------------------------
	Player player;
	Bullet bullet;
	Enemy enemy;
	player.initialize();
	bullet.initialize();
	enemy.initialize();
	//---------------------------ObjectsInitialize------------------------------------

	//---------------------------ObjectsLoad------------------------------------
	player.load();
	bullet.load();
	enemy.load();

	player.initialPosition(windowWidth,windowHeight);
	enemy.create(windowWidth, windowHeight);
	//---------------------------ObjectsLoad------------------------------------
	
	Clock clock;
	bool gameEnd = 0;
// Main GameLoop
 	 while(window.isOpen())
	 { 
		//---------------------------Update------------------------------------
		 while (const optional event = window.pollEvent())
		 {
			 if (event->is<Event::Closed>())
				 window.close();
			 if (const auto mouse = event->getIf<Event::MouseMoved>())
			 {
				 cout << mouse->position.x << " " << mouse->position.y << '\n';
			 }
		 }
		 if (!gameEnd)
		 {
			 Time time = clock.restart();
			 float deltaTime = time.asMicroseconds() / 1000.f;
			 player.update(windowWidth, windowHeight, deltaTime, bullet, enemy.enemies, gameEnd);
			 enemy.update(windowWidth, windowHeight, deltaTime, player.sprite, player.health, player.healthBarSize.x);
		 }
		//---------------------------Update------------------------------------

		//----------------------------Draw-------------------------------------
		 window.clear(Color::Black);
		 enemy.draw(window);
		 player.draw(window,bullet);
		 window.display();
		//----------------------------Draw-------------------------------------
	 }
	return 0;
}