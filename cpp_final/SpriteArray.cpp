#pragma once

#include "SpriteArray.hpp"

SpriteArray::SpriteArray(Vec2f newPosition, std::initializer_list<std::string> il)
	: GameObject() {
	for (const std::string* it = begin(il); it != end(il); it++) {
		// TODO: fix positioning definition
		sf::Sprite* sprFromFilename = new sf::Sprite(/*new sf::Texture()->loadFromFile(*it)*/, /*newPosition*/);
		sprites.push_back(sprFromFilename);
	}
	activeSprite = &sprites[0];
	this->SetPosition(newPosition);
}

SpriteArray::~SpriteArray() {
	for (unsigned int i = 0; i < sprites.size(); i++) {
		delete sprites[i];
	}
	sprites.clear();
}

void SpriteArray::SetActiveSprite(sf::Sprite** sprite) {
	activeSprite = sprite;
}

Vec2f SpriteArray::GetPosition(void) const {
	return (**activeSprite).getPosition();
}

void SpriteArray::SetPosition(Vec2f newPosition) {
	for (unsigned int i = 0; i < sprites.size(); i++) {
		sprites[i]->setPosition(newPosition);
	}
}

void SpriteArray::IncrementActiveSprite(void) {
	if (activeSprite == &sprites[sprites.size() - 1]) {
		this->SetActiveSprite(&sprites[0]);
	}
	else this->activeSprite++;
}

void SpriteArray::DecrementActiveSprite(void) {
	if (activeSprite == &sprites[0]) {
		this->SetActiveSprite(&sprites[sprites.size() - 1]);
	}
	else this->activeSprite--;
}

void SpriteArray::Render(sf::RenderWindow& window) {
	window.draw(**activeSprite);
}