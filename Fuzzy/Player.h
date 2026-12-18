#pragma once
#include "Character.h"
#include "FuzzyGame.h"

#include "fuzzy\FuzzyModule.h"
#include <cstdio>
using namespace std;

class Player:public Character{
	
	FuzzyModule fm;
	float radius;
	float Salud;
	Text riesgoTxt;
	Text SaludTxt;
public:

	Player():Character("greenDot.png"){
		//Creamos la variable fuzzy para la cantidad de enemigos
		FuzzyVariable &fvEnemigos= fm.CreateFLV("Enemigos");

		//Creamos los conjuntos fuzzy para la cantidad de enemigos
		//Creamos un conjunto left shoulder para la cantidad de enemigos pocos
		FzSet PocosEnemigos= fvEnemigos.AddLeftShoulderSet("Pocos",0.0,10.0,20.0);
		//Creamos un conjunto triangular para la cantidad de enemigos media
		FzSet VariosEnemigos=fvEnemigos.AddTriangularSet("Varios",10.0,25.0,40.0);
		//Creamos un conjunto right shoulder para cuando hay muchos
		FzSet MuchosEnemigos=fvEnemigos.AddRightShoulderSet("Muchos",30.0,40.0,50.0);

		//Creamos la variable fuzzy para la energía del personaje
		// la misma varia entre 0 y 100 con los siguientes conjuntos
		FuzzyVariable &fvEnergia= fm.CreateFLV("Energia");
		FzSet PocaEnergia= fvEnergia.AddLeftShoulderSet("Poca",0.0,30.0,40.0);
		FzSet BastanteEnergia= fvEnergia.AddTriangularSet("Bastante",30.0,50.0,70.0);
		FzSet MuchaEnergia = fvEnergia.AddRightShoulderSet("Mucha",60.0,70.0,100.0);

		//Ahora creamos el conjunto fuzzy de salida que indica que tan peligrosa es nuestra
		//situación. El nivel de peligro va entre 0(seguros) y 100(al horno)
		FuzzyVariable &fvPeligro=fm.CreateFLV("Peligro");
		FzSet Seguros= fvPeligro.AddLeftShoulderSet("Seguros",0.0,30.0,40.0);
		FzSet Complicados= fvPeligro.AddTriangularSet("Complicados", 30.0,50.0,70.0);
		FzSet AlHorno= fvPeligro.AddRightShoulderSet("AlHorno",60.0,70.0,100.0);

		//Ahora deberiamos definir las reglas de nuestro conjunto difuso
		//si hay pocos enemigos y tenemos poca energia estamos complicados
		fm.AddRule(FzAND(PocaEnergia,PocosEnemigos),Complicados);
		//Si tenemos poca energía y hay bastantes enemigos o muchos entonces
		//estamos al horno
		fm.AddRule(FzAND(PocaEnergia,VariosEnemigos),AlHorno);
		fm.AddRule(FzAND(PocaEnergia,MuchosEnemigos),AlHorno);
		
		//Si tenemos bastante energía entonces podemos estar en los 3 estados
		//dependiendo de la cantidad de enemigos
		fm.AddRule(FzAND(BastanteEnergia,PocosEnemigos),Seguros);
		fm.AddRule(FzAND(BastanteEnergia,VariosEnemigos),Complicados);
		fm.AddRule(FzAND(BastanteEnergia,MuchosEnemigos),AlHorno);

		//Si tenemos mucha energía entonces nos podemos hacer los valientes
		fm.AddRule(FzAND(MuchaEnergia,PocosEnemigos),Seguros);
		fm.AddRule(FzAND(MuchaEnergia,VariosEnemigos),Seguros);
		fm.AddRule(FzAND(MuchaEnergia,MuchosEnemigos),Complicados);
	
		//otras variables
		radius=50.0f;
		Salud=100.0f;
		spr.setScale(0.2f,0.2f);
		riesgoTxt.setFont(*FontManager::Instance()->GetFont("Arial.ttf"));
		riesgoTxt.setColor(Color::White);
		SaludTxt.setFont(*FontManager::Instance()->GetFont("Arial.ttf"));
		SaludTxt.setColor(Color::Green);
	}

	virtual void Update(float dt){
	
		//En el update primero debemos ver cuantos enemigos tenemos cerca
		int enemigosCerca= min(FuzzyGame::Instance()->GetEnemiesInRadius(pos,radius),50);

		//Fuzzyficamos la entrada
		fm.Fuzzify("Enemigos",enemigosCerca);
		fm.Fuzzify("Energia",Salud);

		//Deffuzyficamos
		float pel=fm.DeFuzzify("Peligro",FuzzyModule::centroid);
		//ya tenemos un valor numérico que nos dicen que tanto peligro hay alrededor


		char val[50];
		sprintf(val,"%.2f",pel);
		riesgoTxt.setString(val);
		sprintf(val,"%.0f",Salud);
		SaludTxt.setString(val);

		//Luego procesamos los controles
		if(Keyboard::isKeyPressed(Keyboard::Up))
			SetPos(pos.x,pos.y-5);
		if(Keyboard::isKeyPressed(Keyboard::Down))
			SetPos(pos.x,pos.y+5);
		if(Keyboard::isKeyPressed(Keyboard::Left))
			SetPos(pos.x-5,pos.y);
		if(Keyboard::isKeyPressed(Keyboard::Right))
			SetPos(pos.x+5,pos.y);
		if(Keyboard::isKeyPressed(Keyboard::PageUp))
			radius+=5;
		if(Keyboard::isKeyPressed(Keyboard::PageDown))
			radius-=5;
		if(Keyboard::isKeyPressed(Keyboard::A))
			Salud+=1;
		if(Keyboard::isKeyPressed(Keyboard::S))
			Salud-=1;

		if (radius<5)
			radius=5;
		if(Salud>100)
			Salud=100;
		if(Salud<1)
			Salud=1;
	}


	virtual void Draw(RenderWindow* pWnd){
		//Dibujamos el círculo
		Character::Draw(pWnd);
		sf::CircleShape circle = sf::CircleShape(radius);
		circle.setPosition(pos);
		circle.setOutlineColor(Color::Red);
		circle.setOutlineThickness(1.0f);
		circle.setFillColor(Color(0.0f, 0.0f, 0.0f, 0.0f));
		circle.setOrigin(sf::Vector2f(radius, radius));
		pWnd->draw(circle);
		riesgoTxt.setPosition(pos.x-riesgoTxt.getGlobalBounds().width/2.0f,pos.y);
		pWnd->draw(riesgoTxt);

		SaludTxt.setPosition(pos.x - SaludTxt.getGlobalBounds().width/ 2.0f, pos.y - 50.0f);
		pWnd->draw(SaludTxt);
	}

};
