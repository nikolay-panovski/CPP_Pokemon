

#include "TextObject.hpp"

TextObject::TextObject(Vec2f startPosition, sf::Font& startFont, std::string startText) :
	GameObject(), font(startFont), text(startText, font) {
	this->setPosition(startPosition);
	this->setString(startText);
	this->text.setFont(this->font);
	this->text.setCharacterSize(24);
	this->text.setFillColor(sf::Color::White);
}

TextObject::~TextObject() {
	//printf("destroyed a text");
}

std::string TextObject::getString(void) const {
	return this->textString;
}

void TextObject::setString(std::string newText) {
	this->textString = newText;
	this->text.setString(textString);
}

Vec2f TextObject::getPosition(void) const {
	return this->text.getPosition();
}

void TextObject::setPosition(Vec2f newPosition) {
	this->text.setPosition(newPosition);
}


void TextObject::Render(sf::RenderWindow& window) {
	window.draw(this->text);
}