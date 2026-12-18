#pragma once
#include "Character.h"

class Enemy:public Character{

public:
	Enemy():Character("redDot.png"){
	spr.setScale(0.2f,0.2f);
	}
	virtual void Update(float dt){
	
	}
};
