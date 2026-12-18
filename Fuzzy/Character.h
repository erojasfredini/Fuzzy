#pragma once
#include "SFML\Graphics.hpp"
#include "common\ResourceManagers.h"


using namespace sf;
class Character{

protected:
	Sprite spr;
	Vector2f pos;
	

public:

	Character(char *filename){
		spr.setTexture(*ImageManager::Instance()->GetImage(filename));
		spr.setOrigin(spr.getTexture()->getSize().y/2.0f, spr.getTexture()->getSize().x/2.0f);
		pos.x=0;
		pos.y=0;
	}

	void SetPos(float x, float y){ pos.x=x;pos.y=y; spr.setPosition(pos);}
	Vector2f GetPos(){return pos;}
	Sprite* GetSprite(){return &spr;}
	
	virtual void Draw(RenderWindow* pWnd){
		pWnd->draw(spr);
	}
	virtual void Update(float dt)=0;

	~Character(){}


};
