#pragma once

#include "content/TitleData.h"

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

	float m_windowWidth;
	float m_windowHeight;
	float m_titleTop;
	float m_shadowLayerGrow; //pixels each extra shadow layer grows on every side

	void initVariables();

	sf::FloatRect getButtonRect(std::size_t index) const;
	std::optional<Target> getTargetAt(const sf::Vector2f& pos) const;

	void drawButton(sf::RenderTarget& target, std::size_t index, const sf::Vector2f& mousePos,
		bool resumeEnabled) const;

public:
	//what the game should do after a button fires
	enum class Action { None, Resume, Games, Exit };

	TitleScreenView(const sf::Vector2u& windowSize);

	sf::Color getBackgroundColor() const;

	void handlePress(sf::Vector2f pos, bool resumeEnabled);
	Action handleRelease(sf::Vector2f pos);
	//forget a press that started before leaving the title screen
	void cancelPress();
	void render(sf::RenderTarget& target, const sf::Vector2f& mousePos,
		bool resumeEnabled);
};
