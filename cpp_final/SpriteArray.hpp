#pragma once

#include "GameObject.hpp"
#include <initializer_list>

class SpriteArray : public GameObject {
	private:
		std::vector<sf::Sprite*> sprites;
		sf::Sprite** activeSprite;

	public:
		SpriteArray(Vec2f newPosition, std::initializer_list<std::string> il);
		~SpriteArray();

		void SetActiveSprite(sf::Sprite** sprite);
		Vec2f GetPosition(void) const override;
		void SetPosition(Vec2f newPosition) override;

		void IncrementActiveSprite(void);
		void DecrementActiveSprite(void);

		void Render(sf::RenderWindow& window) override;
};