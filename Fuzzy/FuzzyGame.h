#pragma once

#include <SFML\Graphics.hpp>
#include <SFML\System.hpp>
#include <SFML\Window.hpp>
#include "common\ResourceManagers.h"
#include "fuzzy\FuzzyModule.h"
#include "Character.h"
#include <vector>

class Player;

using namespace sf;
using namespace std;

class FuzzyGame
{
private:
	RenderWindow *pWnd;
	vector <Character*> characters;
	Player* player;
	FuzzyGame(void);
	~FuzzyGame(void);

public:
	
	
	void Loop();
	void DoEvents();
	int GetEnemiesInRadius(Vector2f center,float rad);
	void SpreadEnemiesCuad(int minx,int miny,int maxx,int maxy, int cant);
	void CreateEnemiesRegions();
	static FuzzyGame* Instance();
	RenderWindow* GetWindow();
	
};

