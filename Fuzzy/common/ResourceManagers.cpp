#include "ResourceManagers.h"


ImageManager* ImageManager::Instance(){

		static ImageManager instance;
		return &instance;
}

Texture* ImageManager::GetImage(string name){


	map<string,Texture*>::iterator it = images.find(name);

	if(it!=images.end())
		return it->second;
	else{
		Texture * img = new Texture();
		img->loadFromFile(name);
		images[name]=img;
		return img;
	}



}



FontManager* FontManager::Instance(){

		static FontManager instance;
		return &instance;
}

Font* FontManager::GetFont(string name){


	map<string,Font*>::iterator it=fonts.find(name);

	if(it!=fonts.end())
		return it->second;
	else{
		Font * font= new Font();
		font->loadFromFile(name);
		fonts[name]=font;
		return font;
	}



}


SoundBufferManager* SoundBufferManager::Instance(){

		static SoundBufferManager instance;
		return &instance;
}

SoundBuffer* SoundBufferManager::GetBuffer(string name){


	map<string,SoundBuffer*>::iterator it=buffers.find(name);

	if(it!=buffers.end())
		return it->second;
	else{
		SoundBuffer * buffer= new SoundBuffer();
		buffer->loadFromFile(name);
		buffers[name]=buffer;
		return buffer;
	}



}
