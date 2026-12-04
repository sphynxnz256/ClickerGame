#pragma once

#include "view/ButtonGroup.h"
#include "view/MenuTheme.h"

//the games screen: a title, a message while there are no saved games and a column of buttons
class GamesScreenView
{
private:
	enum class Target { NewGame, Back };

	const MenuTheme& m_theme;

	std::string m_titleText;
	std::string m_messageText;
	std::vector<std::pair<Target, std::string>> m_buttonList; //in display order

	unsigned m_messageSize;
	float m_bottomMargin; //space between the last button and the bottom of the window

	float m_windowWidth;
	float m_windowHeight;

	ButtonGroup m_buttons;

	void initVariables();
	void initButtons();

	sf::FloatRect getButtonRect(std::size_t index) const;
	void renderMessage(sf::RenderTarget& target) const;

public:
	//what the game should do after a button fires
	enum class Action { None, NewGame, Back };

	GamesScreenView(const MenuTheme& theme, const sf::Vector2u& windowSize);

	void handlePress(sf::Vector2f pos);
	Action handleRelease(sf::Vector2f pos);
	//forget a press that started before leaving the games screen
	void cancelPress();
	void update(const sf::Vector2f& mousePos);
	void render(sf::RenderTarget& target) const;
};
