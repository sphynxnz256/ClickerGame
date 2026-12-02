#pragma once

#include "view/Button.h"

//the title screen: the game title and a centred list of buttons
class TitleScreenView
{
private:
	enum class Target { Resume, Games, Exit };

	sf::Font m_regularFont;
	sf::Font m_boldFont;

	std::string m_titleText;
	std::vector<std::string> m_buttonLabels;
	std::optional<Target> m_pressed;

	sf::Color m_backgroundColor;
	sf::Color m_titleColor;
	unsigned m_titleSize;
	float m_buttonWidth;
	float m_buttonHeight;
	float m_buttonGap; //space between buttons
	float m_titleGap; //space between the title and the first button
	unsigned m_buttonTextSize;
	float m_buttonCornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	float m_buttonShadowOffset; //pixels below the button, 0 for no shadow

	float m_windowWidth;
	float m_windowHeight;
	float m_titleTop;

	std::vector<Button> m_buttons;

	void initVariables();
	void initButtons();

	sf::FloatRect getButtonRect(std::size_t index) const;
	std::optional<Target> getTargetAt(const sf::Vector2f& pos) const;

public:
	//what the game should do after a button fires
	enum class Action { None, Resume, Games, Exit };

	TitleScreenView(const sf::Vector2u& windowSize);

	sf::Color getBackgroundColor() const;

	void handlePress(sf::Vector2f pos, bool resumeEnabled);
	Action handleRelease(sf::Vector2f pos);
	//forget a press that started before leaving the title screen
	void cancelPress();
	void update(const sf::Vector2f& mousePos, bool resumeEnabled);
	void render(sf::RenderTarget& target) const;
};
