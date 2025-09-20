#pragma once

#include "SpriteArray.hpp"

SpriteArray::SpriteArray(Vec2f newPosition, std::initializer_list<std::string> il)
	: GameObject() {
	for (const std::string* it = begin(il); it != end(il); it++) {
		// TODO: fix positioning definition
		SpriteObject* sprFromFilename = new SpriteObject(/*this->getPosition()*/ Vec2f(0.0f, 0.0f), *it);
		sprites.push_back(sprFromFilename);
	}
	activeSprite = &sprites[0];
	this->setPosition(newPosition);
}

SpriteArray::~SpriteArray() {
	for (unsigned int i = 0; i < sprites.size(); i++) {
		delete sprites[i];
	}
	sprites.clear();
}

std::string SpriteArray::GetActiveSpriteFilename(void) const {
	return (**activeSprite).GetSpriteFilename();
}

void SpriteArray::SetActiveSprite(SpriteObject** sprite) {
	activeSprite = sprite;
}

Vec2f SpriteArray::getPosition(void) const {
	return (**activeSprite).getPosition();
}

void SpriteArray::setPosition(Vec2f newPosition) {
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
	(**activeSprite).Render(window);
}