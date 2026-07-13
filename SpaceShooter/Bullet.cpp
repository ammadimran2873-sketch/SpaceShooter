#include "Bullet.h"

Bullet::Bullet()
	:sprite(texture), xIndex(0), yIndex(0),width(0),height(0)
{
}

void Bullet::initialize()
{
	scale = Vector2f(0.125, 0.125);
	dimension = Vector2i(1024, 1536);
	width = scale.x * dimension.x;
	height = scale.y * dimension.y;
}

void Bullet::load()
{
	if (!texture.loadFromFile("Assets/Bullet.png"))
	{
		cout << "Error in loading the Bullet Image";
	}
	sprite.setTextureRect(IntRect({xIndex*dimension.x ,yIndex *dimension.y }, {dimension.x ,dimension.y }));
	sprite.setScale(scale);
}

void Bullet::create(Sprite player, float playerWidth)
{
	sprite.setPosition(Vector2f(player.getPosition().x + playerWidth/2 - width/2, player.getPosition().y));
	bullets.push_back(sprite);
}

void Bullet::update(float deltaTime)
{
	for (size_t i = 0; i < bullets.size(); i++)
	{
		if (bullets[i].getPosition().y >= 0)
			bullets[i].move(Vector2f(0, -1) * deltaTime*2.0f);
		else
			bullets.erase(bullets.begin() + i);
	}
}

void Bullet::draw(RenderWindow& window)
{
	for (size_t i = 0; i < bullets.size(); i++)
	{
		window.draw(bullets[i]);
	}
}
