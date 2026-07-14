#include "Math.h"

bool Math::isIntersected(FloatRect sprite1, FloatRect sprite2)
{
	if (sprite1.findIntersection(sprite2))
		return true;
	return false;
}

bool Math::isCollided(FloatRect sprite1, FloatRect sprite2)
{
	if (((sprite1.position.x >= sprite2.position.x) || (sprite1.position.x + sprite1.size.x >= sprite2.position.x)) && ((sprite1.position.x <= sprite2.position.x + sprite2.size.x) || (sprite1.position.x + sprite1.size.x <= sprite2.position.x + sprite2.size.x)) && ((sprite1.position.y >= sprite2.position.y + sprite2.size.y)))
		return true;
	return false;
}

