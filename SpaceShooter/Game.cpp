#include "Game.h"
#include "Math.h"

Game::Game()
	: end(0), windowWidth(0), windowHeight(0), background(backgroundTexture)
	,buttonsOutlineThickness(0), spaceShooter(font), play(font)
	, exit(font), deltaTime(0)
{
}

void Game::initialize()
{
	srand(time(0));
	settings.antiAliasingLevel = 8;
	windowWidth = 800, windowHeight = 800;
	
	if (!backgroundMusic.openFromFile("Audio/BackgroundMusic.mp3"))
	{
		cout << "Error in opening Background music";
		return;
	}
	backgroundMusic.play();

	initializeScreenObjects();
}

void Game::initializeScreenObjects()
{
	buttonsSize = Vector2f(230,50);
	buttonsOutlineThickness = 5.0f;

	playButton.setFillColor(Color::Blue);
	playButton.setOutlineColor(Color::White);
	playButton.setOutlineThickness(buttonsOutlineThickness);
	playButton.setSize(buttonsSize);
	playButton.setPosition(Vector2f(static_cast<float>(windowWidth) / 2 - buttonsSize.x / 2, static_cast<float>(windowHeight) / 2 - buttonsSize.y / 2));

	exitButton.setFillColor(Color::Red);
	exitButton.setOutlineColor(Color::White);
	exitButton.setOutlineThickness(buttonsOutlineThickness);
	exitButton.setSize(buttonsSize);
	exitButton.setPosition(Vector2f(playButton.getPosition().x, playButton.getPosition().y + buttonsSize.y + 40.f));
	load();
}

void Game::load()
{
	// Texture
	if (!backgroundTexture.loadFromFile("Assets/Background.png"))
	{
		cout << "Erro in loading the Background Image";
		return;
	}
	background.setTextureRect(IntRect({ 0,0 }, { static_cast<int>(windowWidth), static_cast<int>(windowHeight) }));
	// Text
	if (!font.openFromFile("Font/Times New Romance.otf"))
	{
		cout << "Erro in loading the Game font";
		return;
	}
	play.setString("Play");
	play.setStyle(Text::Bold);
	play.setCharacterSize(30);
	play.setPosition(Vector2f((playButton.getPosition().x + buttonsSize.x / 2 ) - play.getGlobalBounds().size.x/2, (playButton.getPosition().y + buttonsSize.y / 2) - play.getGlobalBounds().size.y/2));

	exit.setString("Exit");
	exit.setStyle(Text::Bold);
	exit.setCharacterSize(30);
	exit.setPosition(Vector2f((exitButton.getPosition().x + buttonsSize.x / 2) - exit.getGlobalBounds().size.x/2, (exitButton.getPosition().y + buttonsSize.y / 2) - exit.getGlobalBounds().size.y/2));

	spaceShooter.setString("Space Shooter");
	spaceShooter.setStyle(Text::Bold);
	spaceShooter.setCharacterSize(80);
	spaceShooter.setPosition(Vector2f((playButton.getPosition().x - buttonsSize.x/2), (playButton.getPosition().y - buttonsSize.y) - spaceShooter.getGlobalBounds().size.y * 2.5f));
}


void Game::screen()
{
	RenderWindow window(VideoMode({ windowWidth, windowHeight }), "SpaceShooter", Style::Default, State::Windowed, settings);
	while (window.isOpen())
	{
		
		while (const optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
				window.close();
			if (const auto mouse = event->getIf<Event::MouseMoved>())
			{
				if (Math::isContaining(mouse->position, playButton))
				{
					playButton.setOutlineThickness(buttonsOutlineThickness *2);
					if (Mouse::isButtonPressed(Mouse::Button::Left) || Mouse::isButtonPressed(Mouse::Button::Right))
					{
						initializeLoopObjects();
						loop(window);
						play.setString("Play Again");
						play.setPosition(Vector2f((playButton.getPosition().x + buttonsSize.x / 2) - play.getGlobalBounds().size.x / 2, (playButton.getPosition().y + buttonsSize.y / 2) - play.getGlobalBounds().size.y / 2));
					}
				}
				else
				{
					playButton.setOutlineThickness(buttonsOutlineThickness);
				}
				if (Math::isContaining(mouse->position, exitButton))
				{
					exitButton.setOutlineThickness(buttonsOutlineThickness * 2);
					if (Mouse::isButtonPressed(Mouse::Button::Left) || Mouse::isButtonPressed(Mouse::Button::Right))
						window.close();
				}
				else
				{
					exitButton.setOutlineThickness(buttonsOutlineThickness);
				}
			}
		}

		//---------------------------Update------------------------------------

		//----------------------------Draw-------------------------------------
		window.clear(Color::Black);
		window.draw(background);
		window.draw(spaceShooter);
		window.draw(playButton);
		window.draw(play);
		window.draw(exitButton);
		window.draw(exit);
		window.display();
		
	}

}

void Game::initializeLoopObjects()
{
	player.initialize();
	bullet.initialize();
	enemy.initialize();

	player.load();
	bullet.load();
	enemy.load();

	player.initialPosition(windowWidth, windowHeight);
	enemy.create(windowWidth, windowHeight);
}

void Game::loop(RenderWindow& window)
{
	float startTimer = 0, gaveOverTimer = 0;
	end = 0;
	while (window.isOpen())
	{
		while (const optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
				window.close();
		}
		timer = clock.restart();
		deltaTime = timer.asMicroseconds() / 1000.f;
		if (startTimer > 5000.0f)
		{
			if (!end)
			{
				player.update(windowWidth, windowHeight, deltaTime, bullet, enemy.enemies, end);
				enemy.update(windowWidth, windowHeight, deltaTime, player.sprite, player.health, player.healthBarSize.x);
			}
			//---------------------------Update------------------------------------

			//----------------------------Draw-------------------------------------
			window.draw(background);
			enemy.draw(window);
			player.draw(window, bullet, end);
			window.display();
			window.clear(Color::Black);
			if (end)
			{
				gaveOverTimer += deltaTime;
				if (gaveOverTimer > 5000.0f)
				{
					return;
				}
			}
		}
		else
			startTimer += deltaTime;
	}
}