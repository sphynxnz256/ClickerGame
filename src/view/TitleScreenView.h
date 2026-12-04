#pragma once

#include "view/ButtonGroup.h"
#include "view/MenuTheme.h"

//the title screen: the game title and a centred list of buttons
class TitleScreenView
{
private:
	enum class Target { Resume, Games, Exit };

	const MenuTheme& m_theme;

	std::string m_titleText;
	std::vector<std::pair<Target, std::string>> m_buttonList; //in display order

	float m_titleGap; //space between the title and the first button

	float m_windowWidth;
	float m_windowHeight;

	ButtonGroup m_buttons;

	void initVariables();
	void initButtons();

	sf::FloatRect getButtonRect(std::size_t index) const;
	void setResumeEnabled(bool enabled);

public:
	//what the game should do after a button fires
	enum class Action { None, Resume, Games, Exit };

	TitleScreenView(const MenuTheme& theme, const sf::Vector2u& windowSize);

	void handlePress(sf::Vector2f pos, bool resumeEnabled);
	Action handleRelease(sf::Vector2f pos);
	//forget a press that started before leaving the title screen
	void cancelPress();
	void update(const sf::Vector2f& mousePos, bool resumeEnabled);
	void render(sf::RenderTarget& target) const;
};
