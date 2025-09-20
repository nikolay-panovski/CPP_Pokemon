#pragma once

#include "GameObject.hpp"
#include "TextObject.hpp"
#include "SpriteObject.hpp"

// split PC/NPC??
class Character : public GameObject {
	private:
		TextObject charName;
		SpriteObject charSprite;
		int totalSkillPoints;

		int strPoints = 0;
		int agilPoints = 0;
		int witsPoints = 0;

		// these stats are initted as 0 and updated later according to other stats
		int maxHP = 0;
		int hp = 0;
		int maxSanity = 0;
		int sanity = 0;

		bool isPlayer;
		

	public:
		bool hasCurrentTurn = false;
		// dirtiest possible way to not apply attack formula bonus at the start of a battle
		bool wasAttackedLastTurn = true;

		enum class CharStat : int {
			SkillPts,
			StrPts,
			AgilPts,
			WitsPts,
			CurHP,
			MaxHP,
			CurSanity,
			MaxSanity
		};

		// ...the following is still way better than keeping the labels in main(). even though public is not cool.
		TextObject activeLabel;
		TextObject hpLabel;
		TextObject sanityLabel;

	public:
		Character(Vec2f startPosition, sf::Font& startFont, std::string nameText, std::string textureFilename,
				  int totalSP, bool isPlayerChar);
		~Character();

		Vec2f getPosition(void) const override;
		void setPosition(Vec2f newPosition) override;
		std::string GetName(void) const;

		int GetStat(Character::CharStat stat) const;
		void IncrementStat(Character::CharStat stat);
		void IncrementStat(Character::CharStat stat, int value);
		void DecrementStat(Character::CharStat stat);
		void DecrementStat(Character::CharStat stat, int value);
		void ResetStats(void);
		void RandomizeStats(void);
		void CompareFightStartAgil(Character& other);
		bool VerifyMinStats(void);
		void VerifyStatsFromCharPts(void);

		void ToggleActiveTurn(void);
		int Attack(Character& other);
		Vec2i Heal(void);
		int CastMagic(Character& other);
		void Prepare(Character& other);

		void ExportCharacter(void);

		void Render(sf::RenderWindow& window) override;
};