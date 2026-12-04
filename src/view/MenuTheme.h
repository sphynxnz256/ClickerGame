#pragma once

//what the menu screens share: fonts, colours, the title and the menu button sizes
class MenuTheme
{
private:
	sf::Font m_regularFont;
	sf::Font m_boldFont;

	sf::Color m_backgroundColor;
	sf::Color m_titleColor;
	unsigned m_titleSize;
	float m_titleTop;
	float m_buttonWidth;
	float m_buttonHeight;
	float m_buttonGap; //space between buttons
	unsigned m_buttonTextSize;
	float m_buttonCornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	float m_buttonShadowOffset; //pixels below the button, 0 for no shadow

	void initVariables();

public:
	//constructors
	MenuTheme();

	//getters
	const sf::Font& getRegularFont() const;
	sf::Color getBackgroundColor() const;
	sf::Color getTitleColor() const;
	unsigned getTitleSize() const;
	float getTitleTop() const;
	float getButtonWidth() const;
	float getButtonHeight() const;
	float getButtonGap() const;
	unsigned getButtonTextSize() const;
	float getButtonCornerRadius() const;
	float getButtonShadowOffset() const;

	//public functions
	void drawTitle(sf::RenderTarget& target, const std::string& text, float windowWidth) const;
};
