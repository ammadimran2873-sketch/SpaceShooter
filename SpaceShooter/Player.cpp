#include "Player.h"

Player::Player()
	:sprite(texture),width(0),height(0),xIndex(0),yIndex(0),timeGap(0)
{
}

void Player::initialize()
{
	scale = Vector2f(0.175f, 0.175f);
	dimension = Vector2i(1024, 1024);
	width = scale.x * dimension.x, height = scale.y * dimension.y;
	boundingRectangle.setSize(Vector2f(width, height));
	boundingRectangle.setFillColor(Color::Transparent);
	boundingRectangle.setOutlineThickness(1.f);
	boundingRectangle.setOutlineColor(Color::Blue);
}

void Player::load()
{
	if (!texture.loadFromFile("Assets/SpaceShip.png"))
	{
		cout << "Error in loading the Player Image";
		return;
	}
	xIndex = 0;
	yIndex = 0;
	sprite.setTextureRect(IntRect({ xIndex * dimension.x, yIndex * dimension.y }, {dimension.x, dimension.y}));
	sprite.setScale(scale);
}

void Player::initialPosition(unsigned windowWidth, unsigned windowHeight)
{
	sprite.setPosition(Vector2f(static_cast<float>(windowWidth) / 2 - width/2, static_cast<float>(windowHeight)- height));
	boundingRectangle.setPosition(sprite.getPosition());
}

void Player::update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Bullet& bullet)
{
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
	if (timeGap >= 200.0f)
	{
		if (Keyboard::isKeyPressed(Keyboard::Scancode::F))
		{
			bullet.create(sprite, width);
			timeGap = 0;
		}
	}
	bullet.update(deltaTime);
	boundingRectangle.setPosition(sprite.getPosition());
}

void Player::draw(RenderWindow& window, Bullet& bullet)
{
	window.draw(sprite);
	window.draw(boundingRectangle);
	bullet.draw(window);
}
