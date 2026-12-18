#include "FuzzyGame.h"
#include "Utilidades.h"
#include "Enemy.h"
#include <algorithm>
#include "Player.h"

FuzzyGame::FuzzyGame(void)
{
	pWnd= new RenderWindow(VideoMode(800,600),"Fuzzy");
	CreateEnemiesRegions();
	player = new Player();
	player->SetPos(50.0f,50.0f);

}


FuzzyGame::~FuzzyGame(void)
{
}

FuzzyGame* FuzzyGame::Instance(){

		static FuzzyGame instance;
		return &instance;
}

RenderWindow* FuzzyGame::GetWindow(){
	return pWnd;
}

void FuzzyGame::DoEvents(){
	Event evt;
	while(pWnd->pollEvent(evt)){
		switch(evt.type){
		case Event::Closed:
			pWnd->close();
			break;

		}
	}
}


void FuzzyGame::Loop(){

	pWnd->setFramerateLimit(60);

	while(pWnd->isOpen()){
		
		DoEvents();

		pWnd->clear();
		vector<Character*>::iterator it;

		for(it=characters.begin();it!=characters.end();++it)
			(*it)->Update(1.0f/60.0f);
		player->Update(1.0f/60.0f);
		for(it=characters.begin();it!=characters.end();++it)
			(*it)->Draw(pWnd);
		player->Draw(pWnd);
		
		pWnd->display();
	
	}

}

int FuzzyGame::GetEnemiesInRadius(Vector2f center,float rad){

	vector<Character*>::iterator it;
	int count=0;
	for(it=characters.begin();it!=characters.end();++it){
		if( VDistance((*it)->GetPos(),center)<rad)
			count++;
		}
	return count;
}

void FuzzyGame::CreateEnemiesRegions(){

	//arriba a la izquierda
	SpreadEnemiesCuad(0,0,100,100,20);
		
	SpreadEnemiesCuad(150,0,350,50,5);

	//abajo al medio
	SpreadEnemiesCuad(300,500,450,600,40);

	SpreadEnemiesCuad(400,250,500,300,10);

	SpreadEnemiesCuad(0,250,200,300,5);

	SpreadEnemiesCuad(750,80,800,600,20);


}
void FuzzyGame::SpreadEnemiesCuad(int minx,int miny, int maxx,int maxy, int cant){

	int dx=maxx-minx;
	int dy=maxy-miny;
	float x,y;
	srand(time(NULL));
	//obtenemos la posicion del enemigo
	for(int i=0;i<cant;++i){
		x=rand()%dx;
		y=rand()%dy;
		Character * c= new Enemy();
		c->SetPos(x+minx,y+miny);
		characters.push_back(c);
	}


}
