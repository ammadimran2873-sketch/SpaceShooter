#include "Enemy.h"
#include "Math.h"
#include<ctime>

Enemy::Enemy()
	:sprite(texture), xIndex(0), yIndex(0), width(0), height(0),timeGap(0)
{
}

void Enemy::initialize()
{
	scale = Vector2f(0.75f, 0.75f);
	dimension = Vector2i(200, 200);
	width = scale.x * dimension.x, height = scale.y * dimension.y;
}

void Enemy::load()
{
	if (!texture.loadFromFile("Assets/Enemies.png"))
	{
		cout << "Error in loading the Enemy Image";
		return;
	}
	sprite.setScale(scale);
}
void Enemy::create(unsigned windowWidth, unsigned windowHeight)
{
	xIndex = rand() % 5;
	yIndex = rand() % 3;
	sprite.setTextureRect(IntRect({ xIndex * dimension.x, yIndex * dimension.y }, { dimension.x,dimension.y }));
	float random = static_cast<float>(rand() % (windowWidth + 1));
	if(random <= width)
		sprite.setPosition(Vector2f(random, 0));
	else
		sprite.setPosition(Vector2f(random - width, 0));
	enemies.push_back(sprite);

}

void Enemy::update(unsigned windowWidth, unsigned windowHeight, float deltaTime, Sprite playerSprite, int& playerHealth, float& playerHealthBar)
{
	for (size_t i = 0; i < enemies.size(); i++)
	{
		if (Math::isIntersected(enemies[i].getGlobalBounds(), playerSprite.getGlobalBounds()))
		{
			enemies.erase(enemies.begin() + i);
			playerHealth -= 10;
			playerHealthBar -= 20;
			if (playerHealth <= 0)
			{
				playerHealth = 0;
				playerHealthBar = 0;
			}
		}
		else if (enemies[i].getPosition().y + height <= windowHeight)
				enemies[i].move(Vector2f(0, 0.25f)*deltaTime);
		else
		{
				enemies.erase(enemies.begin() + i);
				playerHealth -= 5;
				playerHealthBar -= 10;
				if (playerHealth <= 0)
				{
					playerHealth = 0;
					playerHealthBar = 0;
				}
		}
	}
	
	timeGap += deltaTime;
	if (timeGap >= 700.0f)
	{
		create(windowWidth, windowHeight);
		timeGap = 0;
	}
}

void Enemy::draw(RenderWindow& window)
{
	for (size_t i = 0; i < enemies.size(); i++)
	{
		window.draw(enemies[i]);

	}
}
