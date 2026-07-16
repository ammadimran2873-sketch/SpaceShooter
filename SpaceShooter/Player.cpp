#include "Player.h"

Player::Player()
	:sprite(texture), width(0), height(0), xIndex(0), yIndex(0)
	,healthText(font), pointsText(font)
	, gameOver(font), timeGap(0), gunShot(buffer)
{
}

void Player::initialize()
{
	scale = Vector2f(0.2f, 0.2f);
	dimension = Vector2i(1024, 1024);
	width = scale.x * dimension.x, height = scale.y * dimension.y;
	// Points
	points = 0;
	// Health
	health = 100;
	healthBarSize = Vector2f(200.0f, 30.0f);
	healthBar.setSize(healthBarSize);
	healthBar.setFillColor(Color::Blue);
	boundingRectangle.setSize(healthBarSize);
	boundingRectangle.setFillColor(Color::Black);
	boundingRectangle.setOutlineThickness(2.f);
	boundingRectangle.setOutlineColor(Color::White);
}

void Player::load()
{
	// Texture
	if (!texture.loadFromFile("Assets/SpaceShip2.png"))
	{
		cout << "Error in loading the Player Image";
		return;
	}
	xIndex = 0;
	yIndex = 0;
	sprite.setTextureRect(IntRect({ xIndex * dimension.x, yIndex * dimension.y }, {dimension.x, dimension.y}));
	sprite.setScale(scale);

	// Font
	if (!font.openFromFile("Font/Times New Romance.otf"))
	{
		cout << "Error in loading the Player font";
		return;
	}
	pointsText.setCharacterSize(25);
	pointsText.setString("Points :   " + to_string(points));
	pointsText.setLineSpacing(2);
	
	healthText.setCharacterSize(25);
	healthText.setString("Health :  " + to_string(health));
	healthText.setLineSpacing(2);

	// Sound
	if (!buffer.loadFromFile("Audio/GunShot.wav"))
	{
		cout << "Error in Loading GunShot sound";
		return;
	}
}

void Player::initialPosition(unsigned windowWidth, unsigned windowHeight)
{
	sprite.setPosition(Vector2f(static_cast<float>(windowWidth) / 2 - width/2, static_cast<float>(windowHeight)- height));
	//Text
	pointsText.setPosition(Vector2f(0.0f, 0.0f));
	healthText.setPosition(Vector2f(0.0f , 30.0f));
	healthBar.setPosition(Vector2f(4.0f, 70.0f));
	boundingRectangle.setPosition(healthBar.getPosition());
}

void Player::update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Bullet& bullet, vector<Sprite>& enemySprites, bool& gameEnd)
{
	healthText.setString("Health :  " + to_string(health));
	healthBar.setSize(healthBarSize);
	if (health == 0)
	{
		gameEnd = 1;
		gameOver.setCharacterSize(40);
		gameOver.setString("Game Over !\n Points : "+ to_string(points));
		gameOver.setLineSpacing(1);
		gameOver.setPosition(Vector2f(static_cast<float>(windowWidth / 2) - gameOver.getGlobalBounds().size.x / 2, static_cast<float>(windowHeight / 2 - gameOver.getGlobalBounds().size.y / 2)));
		return;
	}
	//left the else part for sound effect
	if (Keyboard::isKeyPressed(Keyboard::Scancode::Left))
	{
		if (sprite.getPosition().x >= 0)
		{
			sprite.move(Vector2f(-1, 0)*deltaTime);
		}
		else
		{

		}

	}
	if (Keyboard::isKeyPressed(Keyboard::Scancode::Right))
	{
		if (sprite.getPosition().x + width <= windowWidth)
		{
			sprite.move(Vector2f(1, 0) * deltaTime);
		}
		else
		{

		}
	}
	if (Keyboard::isKeyPressed(Keyboard::Scancode::Up))
	{
		if (sprite.getPosition().y >= 0)
		{
			sprite.move(Vector2f(0, -1) * deltaTime);
		}
		else
		{

		}

	}
	if (Keyboard::isKeyPressed(Keyboard::Scancode::Down))
	{
		if (sprite.getPosition().y + height <= windowHeight)
		{
			sprite.move(Vector2f(0, 1) * deltaTime);
		}
		else
		{

		}

	}
	timeGap += deltaTime;
	if (timeGap >= 350.0f)
	{
		if (Keyboard::isKeyPressed(Keyboard::Scancode::F))
		{
			bullet.create(sprite, width);
			gunShot.play();
			timeGap = 0;
		}
	}
	bullet.update(deltaTime, enemySprites, points);
	pointsText.setString("Points :   " + to_string(points));
}

void Player::draw(RenderWindow& window, Bullet& bullet, bool& gameEnd)
{
	window.draw(sprite);
	window.draw(boundingRectangle);
	window.draw(pointsText);
	window.draw(healthText);
	window.draw(healthBar);
	bullet.draw(window);
	if(gameEnd)
	window.draw(gameOver);
}
