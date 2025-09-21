#pragma once

#include <SFML/Graphics.hpp>
#include <cstdio>
#include <memory>
#include <random>

typedef sf::Vector2f Vec2f;
typedef sf::Vector2i Vec2i;

#include "Character.hpp"
#include "HighscoreList.hpp"
#include "Scene.hpp"
#include "SceneHandler.hpp"
#include "TextObject.hpp"
#include "SpriteObject.hpp"
#include "SpriteArray.hpp"
#include "Button.hpp"


constexpr const char* window_name = "Pokeys";
constexpr int default_width = 1280;
constexpr int default_height = 720;
const Vec2f default_btn_size = Vec2f(200.0f, 50.0f);
constexpr int padding_big = 50;
constexpr int padding_small = 25;
//#define START_SCENE mainMenu


constexpr int percent_atk = 30;
constexpr int percent_prepare = 25;
constexpr int percent_recover = 5;
constexpr int percent_castmagic = 25;
constexpr int percent_nothing = 15;


int main(int argCount, char* argVals[]) {
    // ---- GLOBAL VARS - FONT ----
    sf::Font font;
    font.loadFromFile("Assets/Lato-Regular.ttf");
    // ---- END GLOBAL VARS ----

    // ---- WINDOW CREATION ----
	sf::RenderWindow window;

    // FIXME: game assets don't scale with custom sizes
    // FIXME: no validation/erroring in case of cmd args not being valid ints
    /**
    if (argCount > 2) {
        window.create(sf::VideoMode(std::stoi(argVals[1]), std::stoi(argVals[2])), window_name);
    }
    else if (argCount > 1) {
        window.create(sf::VideoMode(std::stoi(argVals[1]), default_height), window_name);
    }
    else {
        window.create(sf::VideoMode(default_width, default_height), window_name);
    }
    /**/
    window.create(sf::VideoMode(default_width, default_height), window_name);
    // ---- END WINDOW CREATION ----

    // ---- IMPORTANT GLOBAL OBJECTS (SCENES ETC.) ----

    int score = 0;
    bool isFightActive = false;
    bool hasPlayerWon = false;

    std::unique_ptr<SceneHandler> handler = std::make_unique<SceneHandler>();

    std::unique_ptr<SpriteObject> background = std::make_unique<SpriteObject>(Vec2f(0.0f, 0.0f), "Assets/battle-background-sunny-hillsx4.png");

    // ---- CHAR SPRITES (for SpriteArray) ----
    std::unique_ptr<SpriteArray> charSprites = std::make_unique<SpriteArray>();
    std::unique_ptr<sf::Texture> charsTexture = std::make_unique<sf::Texture>();
    if (!charsTexture->loadFromFile("Assets/rpgcritters2.png")) {
        std::unique_ptr<sf::Image> charErrorImageColor = std::make_unique<sf::Image>();
        charErrorImageColor->create(50, 50, sf::Color(255, 0, 255));
        // XXX: assume the solid-color image can always be created, don't check this second load.
        charsTexture->loadFromImage(*charErrorImageColor);
        std::unique_ptr<sf::Sprite> charSpriteErrorDefault = std::make_unique<sf::Sprite>(*charsTexture);

        // !! move semantics! which require an rvalue reference, which a named variable is NOT (lvalue), so signal the intent via std::move.
        // I spent a sweaty day to learn how and why to do this (basically, vector of unique_ptrs), and it might even still not be a good idea, IDK.
        // it *should* be as intended as long as ownership is taken immediately (which this function->vector does).
        // do not refer to charSpriteErrorDefault after this.
        // ...
        charSprites->InsertSprite(std::move(charSpriteErrorDefault));
    }
    else {
        // ... compare: temporaries immediately sent to the function ARE rvalues (xvalues)
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(0, 0, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(50, 0, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(0, 50, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(50, 50, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(0, 100, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(50, 100, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(0, 150, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(50, 150, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(0, 200, 50, 50)));
        charSprites->InsertSprite(std::make_unique<sf::Sprite>(*charsTexture, sf::IntRect(50, 200, 50, 50)));
    }
    charSprites->setPosition(Vec2f(100.0f, 100.0f)); // TODO: instead of hardcoded, fit relative to player on char select
    // ---- END CHAR SPRITES ----
    
    std::unique_ptr<Scene> mainMenu = std::make_unique<Scene>("menuScene");
    std::unique_ptr<Scene> charMenu = std::make_unique<Scene>("charCreateScene");
    std::unique_ptr<Scene> fightScreen = std::make_unique<Scene>("fightScene");

    std::unique_ptr<Character> player = std::make_unique<Character>(Vec2f(padding_big * 2, window.getSize().y * 0.5f - padding_big),
                    font, "Main", "Assets/rpgcritters2_1.png", 8, true);
    std::unique_ptr<Character> enemy = std::make_unique<Character>(Vec2f(window.getSize().x - padding_big * 4, window.getSize().y * 0.5f - padding_big),
                    font, "Enemy", "Assets/rpgcritters2_4.png", 6, false);
    // ---- END GLOBAL OBJECTS ----

    // ---- SCENE 1 OBJECTS ----
    std::unique_ptr<HighscoreList> scores = std::make_unique<HighscoreList>(Vec2f(window.getSize().x * 0.125f, window.getSize().y * 0.5f), font);

    std::unique_ptr<Button> playButton = std::make_unique<Button>
        (Vec2f(window.getSize().x - default_btn_size.x - padding_big,
               window.getSize().y * 0.5f - default_btn_size.y - padding_small),
               font, "Play", "Assets/blue_button00.png");

    playButton->SetButtonAction([&playButton, &charMenu, &handler]() {
        handler->AddScene(charMenu.get());
        });

    std::unique_ptr<Button> loadButton = std::make_unique<Button>
        (Vec2f(playButton->getPosition().x, playButton->getPosition().y + default_btn_size.y + padding_big),
               font, "Load Game", "Assets/blue_button00.png");

    loadButton->SetButtonAction([&scores]() {
        
        });

    std::unique_ptr<Button> eraseButton = std::make_unique<Button>
        (Vec2f(loadButton->getPosition().x, loadButton->getPosition().y + default_btn_size.y + padding_big),
               font, "Erase Data", "Assets/blue_button00.png");

    eraseButton->SetButtonAction([&scores]() {
        remove("highscore.cmgt");
        scores->ResetList();
        scores->GenerateRankList();
        });

    std::unique_ptr<Button> quitButton = std::make_unique<Button>
        (Vec2f(eraseButton->getPosition().x, eraseButton->getPosition().y + default_btn_size.y + padding_big),
               font, "Quit", "Assets/blue_button00.png");

    quitButton->SetButtonAction([&window]() {
        window.close();
        });
    // ---- END SCENE 1 ----


    // ---- SCENE 2 OBJECTS + SCENE 3 INFOS UPDATED ON FIGHT ENTER ----
    std::unique_ptr<Button> sprArrayDecButton = std::make_unique<Button>
        (Vec2f(charSprites->getPosition().x - padding_big, charSprites->getPosition().y),
               font, "", "Assets/grey_arrowDownGrey.png");

    sprArrayDecButton->SetButtonAction([&charSprites]() {
        charSprites->DecrementActiveSprite();
        });

    std::unique_ptr<Button> sprArrayIncButton = std::make_unique<Button>
        (Vec2f(charSprites->getPosition().x + padding_big, charSprites->getPosition().y),
               font, "", "Assets/grey_arrowUpGrey.png");

    sprArrayIncButton->SetButtonAction([&charSprites]() {
        charSprites->IncrementActiveSprite();
        });

    std::unique_ptr<TextObject> totalPoints = std::make_unique<TextObject>
        (Vec2f(window.getSize().x * 0.5f, window.getSize().y * 0.5f - padding_big),
               font, "Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));

    std::unique_ptr<TextObject> strPoints = std::make_unique<TextObject>
        (Vec2f(totalPoints->getPosition().x - padding_big * 4, totalPoints->getPosition().y + padding_big),
               font, std::to_string(player->GetStat(Character::CharStat::StrPts)));

    std::unique_ptr<TextObject> strLabel = std::make_unique<TextObject>
        (Vec2f(strPoints->getPosition().x - padding_big, strPoints->getPosition().y + padding_big),
            font, "Strength");

    std::unique_ptr<Button> strDecButton = std::make_unique<Button>
        (Vec2f(strPoints->getPosition().x - padding_big, strPoints->getPosition().y),
               font, "", "Assets/grey_arrowDownGrey.png");

    strDecButton->SetButtonAction([&player, &totalPoints, &strPoints]() {
        player->DecrementStat(Character::CharStat::StrPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        strPoints->setString(std::to_string(player->GetStat(Character::CharStat::StrPts)));
        });

    std::unique_ptr<Button> strIncButton = std::make_unique<Button>
        (Vec2f(strPoints->getPosition().x + padding_big, strPoints->getPosition().y),
               font, "", "Assets/grey_arrowUpGrey.png");

    strIncButton->SetButtonAction([&player, &totalPoints, &strPoints]() {
        player->IncrementStat(Character::CharStat::StrPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        strPoints->setString(std::to_string(player->GetStat(Character::CharStat::StrPts)));
        });

    std::unique_ptr<TextObject> agilPoints = std::make_unique<TextObject>
        (Vec2f(totalPoints->getPosition().x, totalPoints->getPosition().y + padding_big),
               font, std::to_string(player->GetStat(Character::CharStat::AgilPts)));

    std::unique_ptr<TextObject> agilLabel = std::make_unique<TextObject>
        (Vec2f(agilPoints->getPosition().x - padding_big, agilPoints->getPosition().y + padding_big),
            font, "Agility");

    std::unique_ptr<Button> agilDecButton = std::make_unique<Button>
        (Vec2f(agilPoints->getPosition().x - padding_big, agilPoints->getPosition().y),
               font, "", "Assets/grey_arrowDownGrey.png");

    agilDecButton->SetButtonAction([&player, &totalPoints, &agilPoints]() {
        player->DecrementStat(Character::CharStat::AgilPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        agilPoints->setString(std::to_string(player->GetStat(Character::CharStat::AgilPts)));
        });

    std::unique_ptr<Button> agilIncButton = std::make_unique<Button>
        (Vec2f(agilPoints->getPosition().x + padding_big, agilPoints->getPosition().y),
               font, "", "Assets/grey_arrowUpGrey.png");

    agilIncButton->SetButtonAction([&player, &totalPoints, &agilPoints]() {
        player->IncrementStat(Character::CharStat::AgilPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        agilPoints->setString(std::to_string(player->GetStat(Character::CharStat::AgilPts)));
        });

    std::unique_ptr<TextObject> witsPoints = std::make_unique<TextObject>
        (Vec2f(totalPoints->getPosition().x + padding_big * 4, totalPoints->getPosition().y + padding_big),
               font, std::to_string(player->GetStat(Character::CharStat::WitsPts)));

    std::unique_ptr<TextObject> witsLabel = std::make_unique<TextObject>
        (Vec2f(witsPoints->getPosition().x - padding_big, witsPoints->getPosition().y + padding_big),
            font, "Wits");

    std::unique_ptr<Button> witsDecButton = std::make_unique<Button>
        (Vec2f(witsPoints->getPosition().x - padding_big, witsPoints->getPosition().y),
               font, "", "Assets/grey_arrowDownGrey.png");

    witsDecButton->SetButtonAction([&player, &totalPoints, &witsPoints]() {
        player->DecrementStat(Character::CharStat::WitsPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        witsPoints->setString(std::to_string(player->GetStat(Character::CharStat::WitsPts)));
        });

    std::unique_ptr<Button> witsIncButton = std::make_unique<Button>
        (Vec2f(witsPoints->getPosition().x + padding_big, witsPoints->getPosition().y),
               font, "", "Assets/grey_arrowUpGrey.png");

    witsIncButton->SetButtonAction([&player, &totalPoints, &witsPoints]() {
        player->IncrementStat(Character::CharStat::WitsPts);
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        witsPoints->setString(std::to_string(player->GetStat(Character::CharStat::WitsPts)));
        });

    std::unique_ptr<Button> randButton = std::make_unique<Button>
        (Vec2f(window.getSize().x - default_btn_size.x - padding_big,
               default_btn_size.y - padding_small),
               font, "Randomize", "Assets/blue_button00.png");

    randButton->SetButtonAction([&player, &totalPoints, &strPoints, &agilPoints, &witsPoints]() {
        player->ResetStats();
        player->RandomizeStats();
        totalPoints->setString("Total points: " + std::to_string(player->GetStat(Character::CharStat::SkillPts)));
        strPoints->setString(std::to_string(player->GetStat(Character::CharStat::StrPts)));
        agilPoints->setString(std::to_string(player->GetStat(Character::CharStat::AgilPts)));
        witsPoints->setString(std::to_string(player->GetStat(Character::CharStat::WitsPts)));
        });

    std::unique_ptr<TextObject> errorText = std::make_unique<TextObject>
        (Vec2f(window.getSize().x * 0.5f, window.getSize().y * 0.5f + padding_big * 4),
               font, "");

    std::unique_ptr<Button> cancelButton = std::make_unique<Button>
        (Vec2f(default_btn_size.x + padding_big,
            window.getSize().y - default_btn_size.y - padding_small),
            font, "Cancel", "Assets/blue_button00.png");

    cancelButton->SetButtonAction([&handler]() {
        handler->PopCurrentScene();
        });

    std::unique_ptr<Button> fightButton = std::make_unique<Button>
        (Vec2f(window.getSize().x - default_btn_size.x - padding_big,
               window.getSize().y - default_btn_size.y - padding_small),
               font, "Fight", "Assets/blue_button00.png");

    fightButton->SetButtonAction([&playButton, &player, &enemy, &charMenu, &handler, &errorText, &fightScreen,
                                  &isFightActive]() {
        if (player->VerifyMinStats()) {
            charMenu->RemoveGameObject(*errorText);
            handler->AddScene(fightScreen.get());
            player->CompareFightStartAgil(*enemy);
            player->VerifyStatsFromCharPts();
            enemy->VerifyStatsFromCharPts();

            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));
            player->hpLabel.setString("HP: " + std::to_string(player->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxHP)));
            enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));
            player->sanityLabel.setString("Sanity: " + std::to_string(player->GetStat(Character::CharStat::CurSanity))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxSanity)));
            enemy->sanityLabel.setString("Sanity: " + std::to_string(enemy->GetStat(Character::CharStat::CurSanity))
                + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxSanity)));

            isFightActive = true;

        }
        else {
            charMenu->AddGameObject(*errorText);
            errorText->setString("Strength and Wits points cannot be 0, redistribute!");
        }
        
        });

    // ---- END SCENE 2 + SCENE 3 INFOS ----

    // ---- SCENE 3 (UNIQUE) BUTTONS ----
    std::unique_ptr<SpriteObject> textArea = std::make_unique<SpriteObject>
        (Vec2f(window.getSize().x * 0.25f, window.getSize().y * 0.5f), "Assets/blue_area_large.png");

    std::unique_ptr<TextObject> textAreaText = std::make_unique<TextObject>
        (Vec2f(window.getSize().x * 0.25f + padding_small, window.getSize().y * 0.5f + padding_small),
            font, "Ready to start battle!");

    std::unique_ptr<Button> updateActiveInfoButton = std::make_unique<Button>
        (Vec2f(default_btn_size.x,
            default_btn_size.y + padding_big * 2),
            font, "UpdateActiveText", "Assets/blue_button00.png");

    updateActiveInfoButton->SetButtonAction([&player, &enemy]() {
        player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
        enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));
        });

    std::unique_ptr<Button> attackButton = std::make_unique<Button>
        (Vec2f(default_btn_size.x,
            window.getSize().y - default_btn_size.y - padding_big * 2),
            font, "Attack", "Assets/blue_button00.png");

    attackButton->SetButtonAction([&player, &enemy, &textAreaText,
                                   &isFightActive, &hasPlayerWon]() {
            if (isFightActive == false && hasPlayerWon == true) {
                enemy->ResetStats();
                enemy->RandomizeStats();
                enemy->VerifyStatsFromCharPts();
                player->CompareFightStartAgil(*enemy);

                enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));
                enemy->sanityLabel.setString("Sanity: " + std::to_string(enemy->GetStat(Character::CharStat::CurSanity))
                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxSanity)));

                isFightActive = true;
                hasPlayerWon = false;

                textAreaText->setString("Ready to start battle!");
            }

        else if (isFightActive == true && player->hasCurrentTurn) {
            int dmg = player->Attack(*enemy);
            enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));

            player->ToggleActiveTurn();
            enemy->ToggleActiveTurn();
            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));

            if (dmg > 0) {
                textAreaText->setString(player->GetName() + " attacked for " + std::to_string(dmg) + " damage.");
            }
            else textAreaText->setString(player->GetName() + "'s attack missed!");
        }
        });

    std::unique_ptr<Button> healButton = std::make_unique<Button>
        (Vec2f(attackButton->getPosition().x + padding_big * 4, attackButton->getPosition().y),
            font, "Heal", "Assets/blue_button00.png");

    healButton->SetButtonAction([&player, &enemy, &textAreaText, &isFightActive]() {
        if (isFightActive == true && player->hasCurrentTurn) {
            Vec2i heals = player->Heal();
            enemy->wasAttackedLastTurn = false;
            player->hpLabel.setString("HP: " + std::to_string(player->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxHP)));
            player->sanityLabel.setString("Sanity: " + std::to_string(player->GetStat(Character::CharStat::CurSanity))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxSanity)));

            player->ToggleActiveTurn();
            enemy->ToggleActiveTurn();
            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));

            if (heals.x > 0 && heals.y > 0) {
                textAreaText->setString(player->GetName() + " healed for " + std::to_string(heals.x) + " HP and "
                    + std::to_string(heals.y) + " sanity.");
            }
            else textAreaText->setString(player->GetName() + " tried to heal but failed.");
        }
        });

    std::unique_ptr<Button> prepareButton = std::make_unique<Button>
        (Vec2f(healButton->getPosition().x + padding_big * 4, healButton->getPosition().y),
            font, "Prepare", "Assets/blue_button00.png");

    prepareButton->SetButtonAction([&player, &enemy, &textAreaText, &isFightActive]() {
        if (isFightActive == true && player->hasCurrentTurn) {
            player->Prepare(*enemy);
            player->ToggleActiveTurn();
            enemy->ToggleActiveTurn();
            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));

            textAreaText->setString(player->GetName() + " retreats and prepares for the next move!");
        }
        });

    std::unique_ptr<Button> castMagicButton = std::make_unique<Button>
        (Vec2f(prepareButton->getPosition().x + padding_big * 4, prepareButton->getPosition().y),
            font, "Cast Magic", "Assets/blue_button00.png");

    castMagicButton->SetButtonAction([&player, &enemy, &textAreaText, &isFightActive]() {
        if (isFightActive == true && player->hasCurrentTurn) {
            int dmg = player->CastMagic(*enemy);
            player->ToggleActiveTurn();
            enemy->ToggleActiveTurn();
            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));
            player->hpLabel.setString("HP: " + std::to_string(player->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxHP)));
            player->sanityLabel.setString("Sanity: " + std::to_string(player->GetStat(Character::CharStat::CurSanity))
                + "/" + std::to_string(player->GetStat(Character::CharStat::MaxSanity)));
            enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));
            enemy->sanityLabel.setString("Sanity: " + std::to_string(enemy->GetStat(Character::CharStat::CurSanity))
                + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxSanity)));

            if (dmg >= 0) textAreaText->setString(player->GetName() + " cast magic for " + std::to_string(dmg) + " damage.");
            else textAreaText->setString(player->GetName() + " cast magic but failed!\nSanity reduced by 1!");
        }
        });

    std::unique_ptr<Button> quitBattleButton = std::make_unique<Button>
        (Vec2f(window.getSize().x - padding_big * 4, window.getSize().y - padding_small * 4),
            font, "Quit Battle", "Assets/blue_button00.png");


    quitBattleButton->SetButtonAction([&handler, &isFightActive, &hasPlayerWon, &player, &scores, &score]() {
        if (isFightActive == false && hasPlayerWon == false) {
            scores->TryAddHighscore(score, player->GetName());
            score = 0;
            scores->ExportScores();
        }

        player->activeLabel.setString("");
        player->hpLabel.setString("");
        player->sanityLabel.setString("");

        hasPlayerWon = false;

        // TODO: replace this hack with state management/transitioning
        handler->PopCurrentScene();
        handler->PopCurrentScene();
        });
 
    // ---- END SCENE 3 ----


    // ---- ADD SCENES TO HANDLER / OBJECTS TO SCENE ----
    handler->AddScene(mainMenu.get());

    
    mainMenu->AddGameObject(*background);

    mainMenu->AddGameObject(*scores);
    mainMenu->AddGameObject(*playButton);
    mainMenu->AddGameObject(*loadButton);
    mainMenu->AddGameObject(*eraseButton);
    mainMenu->AddGameObject(*quitButton);

    charMenu->AddGameObject(*background);
    charMenu->AddGameObject(*sprArrayDecButton);
    charMenu->AddGameObject(*sprArrayIncButton);
    charMenu->AddGameObject(*player);
    charMenu->AddGameObject(*charSprites);
    charMenu->AddGameObject(*totalPoints);
    charMenu->AddGameObject(*strPoints);
    charMenu->AddGameObject(*strLabel);
    charMenu->AddGameObject(*strDecButton);
    charMenu->AddGameObject(*strIncButton);
    charMenu->AddGameObject(*agilPoints);
    charMenu->AddGameObject(*agilLabel);
    charMenu->AddGameObject(*agilDecButton);
    charMenu->AddGameObject(*agilIncButton);
    charMenu->AddGameObject(*witsPoints);
    charMenu->AddGameObject(*witsLabel);
    charMenu->AddGameObject(*witsDecButton);
    charMenu->AddGameObject(*witsIncButton);
    charMenu->AddGameObject(*randButton);
    charMenu->AddGameObject(*errorText);    // DON'T! don't add this early and add it again in the duplicate function!
    charMenu->AddGameObject(*cancelButton);
    charMenu->AddGameObject(*fightButton);

    fightScreen->AddGameObject(*background);
    fightScreen->AddGameObject(*textArea);
    fightScreen->AddGameObject(*textAreaText);
    fightScreen->AddGameObject(*player);
    fightScreen->AddGameObject(*enemy);
    fightScreen->AddGameObject(*updateActiveInfoButton);       // "debug" aka "this SHOULD work without this button, but maybe it didn't"
    fightScreen->AddGameObject(*attackButton);
    fightScreen->AddGameObject(*healButton);
    fightScreen->AddGameObject(*prepareButton);
    fightScreen->AddGameObject(*castMagicButton);
    fightScreen->AddGameObject(*quitBattleButton);

    // ---- END ADD ----


    // ---- WINDOW LOOP (MAIN "UPDATE") ----
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (isFightActive == true) {
                int playerHP = player->GetStat(Character::CharStat::CurHP);
                if (playerHP <= 0) {
                    // hack to set stat to 0 (funnily, it doesn't care)
                    player->IncrementStat(Character::CharStat::CurHP, playerHP);

                    textAreaText->setString(player->GetName() + " died! Game Over!\nScore: " + std::to_string(score));
                    isFightActive = false;
                    hasPlayerWon = false;
                }

                int enemyHP = enemy->GetStat(Character::CharStat::CurHP);
                if (enemyHP <= 0) {
                    enemy->IncrementStat(Character::CharStat::CurHP, enemyHP);

                    score++;
                    textAreaText->setString(enemy->GetName() + " died! Score: " + std::to_string(score) + 
                        "\nProceed to next battle by pressing 'Attack'. ");
                    isFightActive = false;
                    hasPlayerWon = true;
                }

                /** ENEMY RANDOMIZED/AUTOMATIC ACTIONS HANDLE **/
                if (handler->currentScene().GetIdentifier() == (*fightScreen.get()).GetIdentifier()
                    && enemy->hasCurrentTurn == true) {
                    if (event.type == sf::Event::MouseButtonPressed &&
                        event.mouseButton.button == sf::Mouse::Button::Left) {

                        sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                        sf::Vector2u position = window.getSize();

                        if (mousePosition.x >= 0 && mousePosition.x <= position.x &&
                            mousePosition.y >= 0 && mousePosition.y <= position.y) {
                            int d100 = rand() % 100;
                            printf("\nD100: %i", d100);

                            if (d100 < percent_atk) {
                                int dmg = enemy->Attack(*player);
                                player->hpLabel.setString("HP: " + std::to_string(player->GetStat(Character::CharStat::CurHP))
                                    + "/" + std::to_string(player->GetStat(Character::CharStat::MaxHP)));

                                if (dmg > 0) {
                                    textAreaText->setString(enemy->GetName() + " attacked for " + std::to_string(dmg) + " damage.");
                                }
                                else textAreaText->setString(enemy->GetName() + "'s attack missed!");
                            }
                            else if (d100 >= percent_atk && d100 < percent_atk + percent_prepare) {
                                enemy->Prepare(*player);

                                textAreaText->setString(enemy->GetName() + " retreats and prepares for the next move!");
                            }
                            else if (d100 >= percent_atk + percent_prepare
                                && d100 < percent_atk + percent_prepare + percent_recover) {
                                Vec2i heals = enemy->Heal();
                                enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));
                                enemy->sanityLabel.setString("Sanity: " + std::to_string(enemy->GetStat(Character::CharStat::CurSanity))
                                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxSanity)));

                                if (heals.x > 0 && heals.y > 0) {
                                    textAreaText->setString(enemy->GetName() + " healed for " + std::to_string(heals.x) + " HP and "
                                        + std::to_string(heals.y) + " sanity.");
                                }
                                else textAreaText->setString(enemy->GetName() + " tried to heal but failed.");
                            }
                            else if (d100 >= percent_atk + percent_prepare + percent_recover
                                && d100 < percent_atk + percent_prepare + percent_recover + percent_castmagic) {
                                int dmg = enemy->CastMagic(*player);
                                player->hpLabel.setString("HP: " + std::to_string(player->GetStat(Character::CharStat::CurHP))
                                    + "/" + std::to_string(player->GetStat(Character::CharStat::MaxHP)));
                                player->sanityLabel.setString("Sanity: " + std::to_string(player->GetStat(Character::CharStat::CurSanity))
                                    + "/" + std::to_string(player->GetStat(Character::CharStat::MaxSanity)));
                                enemy->hpLabel.setString("HP: " + std::to_string(enemy->GetStat(Character::CharStat::CurHP))
                                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxHP)));
                                enemy->sanityLabel.setString("Sanity: " + std::to_string(enemy->GetStat(Character::CharStat::CurSanity))
                                    + "/" + std::to_string(enemy->GetStat(Character::CharStat::MaxSanity)));

                                if (dmg >= 0) textAreaText->setString(enemy->GetName() + " cast magic for " + std::to_string(dmg) + " damage.");
                                else textAreaText->setString(enemy->GetName() + " cast magic but failed!\nSanity reduced by 1!");
                            }
                            else {
                                textAreaText->setString(enemy->GetName() + " trembles in fear, losing its turn!");
                            }

                            player->hasCurrentTurn = true;
                            enemy->hasCurrentTurn = false;
                            player->activeLabel.setString("Active: " + std::to_string(player->hasCurrentTurn));
                            enemy->activeLabel.setString("Active: " + std::to_string(enemy->hasCurrentTurn));
                        }
                    }
                }
            }

            handler->currentScene().HandleEvent(event, window);
        }

        window.clear();
        handler->RenderCurrentScene(window);
        window.display();
    }

	return 0;
}
