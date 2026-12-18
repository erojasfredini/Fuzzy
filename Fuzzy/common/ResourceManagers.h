#pragma once
#include <SFML\Audio.hpp>
#include <SFML\Graphics.hpp>


#include <hash_map>

using namespace std;
using namespace sf;

class ImageManager{

	map<string,Texture*> images;

public:

	static ImageManager* Instance();
	Texture* GetImage(string name);


};


class FontManager{

	map<string,Font*> fonts;

public:

	static FontManager* Instance();
	Font* GetFont(string name);


};




class SoundBufferManager{

	map<string,SoundBuffer*> buffers;

public:

	static SoundBufferManager* Instance();
	SoundBuffer* GetBuffer(string name);

};

