#pragma once

#include <SFML/Graphics.hpp>
using namespace sf;
class Math
{
public:
	static bool isIntersected(FloatRect sprite1, FloatRect sprite2);
	static bool isCollided(FloatRect sprite1, FloatRect sprite2);
};

