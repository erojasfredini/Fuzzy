#pragma once
#include "SFML\Graphics.hpp"

using namespace sf;
inline float VDistance(const Vector2f &first, const Vector2f &second){

	return sqrtf((first.x-second.x)*(first.x-second.x)+(first.y-second.y)*(first.y-second.y));
	
}
