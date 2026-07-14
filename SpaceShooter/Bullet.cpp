#include "Bullet.h"
#include "Math.h"
Bullet::Bullet()
	:sprite(texture), xIndex(0), yIndex(0),width(0),height(0)
{
}

void Bullet::initialize()
{
	scale = Vector2f(0.085f, 0.045f);
	dimension = Vector2i(1024, 1536);
	width = scale.x * dimension.x;
	height = scale.y * dimension.y;
	boundingRectangle.setSize(Vector2f(width, height));
	boundingRectangle.setFillColor(Color::Transparent);
	boundingRectangle.setOutlineThickness(1.f);
	boundingRectangle.setOutlineColor(Color::Blue);
}

void Bullet::load()
{
	if (!texture.loadFromFile("Assets/Bullet2.png"))
	{
		cout << "Error in loading the Bullet Image";
		return;
	}
	sprite.setTextureRect(IntRect({xIndex*dimension.x ,yIndex *dimension.y }, {dimension.x ,dimension.y }));
	sprite.setScale(scale);
}

void Bullet::create(Sprite player, float playerWidth)
{
	sprite.setPosition(Vector2f(player.getPosition().x + playerWidth/2 - width/2, player.getPosition().y));
	bullets.push_back(sprite);
	boundingRectangle.setPosition(sprite.getPosition());
}

void Bullet::update(float deltaTime, vector<Sprite>& enemySprites, int& points)
{
	int cnt = enemySprites.size();
	for (size_t i = 0; i < bullets.size(); i++)
	{
		if (cnt > 0 && Math::isCollided(bullets[i].getGlobalBounds(), enemySprites[i].getGlobalBounds()))
		{
			enemySprites.erase(enemySprites.begin() + i);
			bullets.erase(bullets.begin() + i);
			points += 1;
		}
		else if (bullets[i].getPosition().y >= 0)
			bullets[i].move(Vector2f(0, -1) * deltaTime);
		else
			bullets.erase(bullets.begin() + i);
		cnt = cnt - 1;
	}

}

void Bullet::draw(RenderWindow& window)
{
	for (size_t i = 0; i < bullets.size(); i++)
	{
		window.draw(bullets[i]);
	}
	window.draw(boundingRectangle);
}
