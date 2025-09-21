#pragma once

#include "SpriteArray.hpp"

void SpriteArray::InsertSprite(std::unique_ptr<sf::Sprite> sprite) {
	// no better place to do this than here. doing this outside the function means tripling the lines for named variables, setOrigin, and std::move calls.
	sprite->setOrigin(sprite->getLocalBounds().width / 2, sprite->getLocalBounds().height / 2);

	// for some reason, push_back won't move an obviously intended-to-move object (whether with or without &&)
	// unless it is explicitly std::move'd into the call itself. (lvalues still need an std::move of their own "outside".)
	// this makes this function feel like a burden.
	sprites.push_back(std::move(sprite));
}

void SpriteArray::IncrementActiveSprite(void) {
	if (activeSpriteId == sprites.size() - 1)
		activeSpriteId = 0;
	else activeSpriteId++;
}

void SpriteArray::DecrementActiveSprite(void) {
	if (activeSpriteId == 0)
		activeSpriteId = sprites.size() - 1;
	else activeSpriteId--;
}

int SpriteArray::GetActiveSpriteId(void) const {
	return activeSpriteId;
}

void SpriteArray::SetActiveSpriteId(int idx) {
	if (idx < 0 || idx > sprites.size() - 1)
		throw std::out_of_range("Trying to set sprite idx outside range of available sprites! Check savefile for corrupt values and assets for bad loads!");
		// FIXME: instead of throwing the entire program, ensure that a default sprite is used
		// (if bad load of assets, should already have happened, set idx to 0; if bad idx from file, need to create first)
	activeSpriteId = idx;
}

Vec2f SpriteArray::getPosition(void) const {
	return (*sprites[activeSpriteId]).getPosition();
}

void SpriteArray::setPosition(Vec2f newPosition) {
	// FIXME: in a hierarchy with parents and children compounding transforms, this should turn into "just set own position"
	for (unsigned int i = 0; i < sprites.size(); i++) {
		sprites[i]->setPosition(newPosition);
	}
}

void SpriteArray::Render(sf::RenderWindow& window) {
	window.draw(*sprites[activeSpriteId]);
}