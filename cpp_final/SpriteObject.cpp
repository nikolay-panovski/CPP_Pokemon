#pragma once

#include "SpriteObject.hpp"

SpriteObject::SpriteObject(Vec2f startPosition, std::string textureFilename) :
	GameObject() {
	this->spriteFilename = textureFilename;
	this->texture.loadFromFile(spriteFilename);
	this->sprite.setTexture(texture);

	this->setPosition(startPosition);
}

SpriteObject::~SpriteObject() {
	/**
	printf("SpriteObject at address %p destroyed.\n", this);
	// line below returns 344. smallest (but not only) difference between array SpriteObjects is 188, though.
	printf("Size of this SpriteObject: %u\n", sizeof(SpriteObject));
	/**/
}

std::string SpriteObject::GetSpriteFilename(void) const {
	return this->spriteFilename;
}

Vec2f SpriteObject::getPosition(void) const {
	return this->sprite.getPosition();
}

void SpriteObject::setPosition(Vec2f newPosition) {
	this->sprite.setPosition(newPosition);
}

void SpriteObject::Render(sf::RenderWindow& window) {
	window.draw(this->sprite);
}