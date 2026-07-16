#include "Math.h"

const bool Math::isIntersected(FloatRect sprite1, FloatRect sprite2)
{
	if (sprite1.findIntersection(sprite2))
		return true;
	return false;
}

bool Math::isContaining(Vector2i source, RectangleShape target)
{
	if (((source.x >= target.getPosition().x) && (source.x <= target.getPosition().x + target.getSize().x))
		&& ((source.y >= target.getPosition().y) && (source.y <= target.getPosition().y + target.getSize().y)))
	{
		return true;
	}
	return false;
}

