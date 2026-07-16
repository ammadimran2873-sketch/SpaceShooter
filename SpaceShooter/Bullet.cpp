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

void Bullet::update(float deltaTime, vector<Sprite>& enemySprites, unsigned int& points)
{
	for (int i = 0; i < bullets.size(); i++)
	{
		bool collision = 0;
		for (int j = 0; (j < enemySprites.size()) && (!collision); j++)
		{
			if (Math::isIntersected(bullets[i].getGlobalBounds(), enemySprites[j].getGlobalBounds()))
			{
				cout << "inet" << '\n';
				enemySprites.erase(enemySprites.begin() + j);
				bullets.erase(bullets.begin() + i);
				points += 1;
				j -= 1;
				collision = 1;
			}
			else if (bullets[i].getPosition().y >= 0)
			{
				bullets[i].move(Vector2f(0, -1) * deltaTime *1.2f);
			}
			else
			{
				cout << "window" << '\n';
				bullets.erase(bullets.begin() + i);
				j -= 1;
				collision = 1;
			}
		}
		if (!collision && bullets[i].getPosition().y >= 0)
		{
			bullets[i].move(Vector2f(0, -1) * deltaTime* 1.2f);
		}
		else if(!collision)
		{
			bullets.erase(bullets.begin() + i);
			cout << "window NOn" << '\n';
			i -= 1;
			collision = 1;
		}
		else
			i -= 1;
			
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
