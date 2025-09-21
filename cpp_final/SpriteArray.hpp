#pragma once

#include "GameObject.hpp"

class SpriteArray : public GameObject {
	private:
		std::vector<std::unique_ptr<sf::Sprite> > sprites;
		int activeSpriteId = 0;

	public:
		// sort of "init" function. this is intended to be static after said init, thus no removal function.
		void InsertSprite(std::unique_ptr<sf::Sprite> sprite);

		void IncrementActiveSprite(void);
		void DecrementActiveSprite(void);

		// for file save/load, randomization (game is expected to only inc/dec via buttons, like a carousel)
		int GetActiveSpriteId(void) const;
		void SetActiveSpriteId(int idx);

		Vec2f getPosition(void) const override;
		void setPosition(Vec2f newPosition) override;

		void Render(sf::RenderWindow& window) override;
};