#include "stdafx.h"
#include "view/MenuTheme.h"

//private init functions
void MenuTheme::initVariables()
{
	m_titleTop = 40.f;

	m_backgroundColor = sf::Color(22, 25, 30);
	m_titleColor = sf::Color(215, 222, 230);
	m_titleSize = 60;
	m_buttonWidth = 250.f;
	m_buttonHeight = 50.f;
	m_buttonGap = 24.f;
	m_buttonTextSize = 26;
	m_buttonCornerRadius = 16.f;
	m_buttonShadowOffset = 8.f;
}

//constructors
MenuTheme::MenuTheme()
	: m_regularFont("fonts/CrimsonText/CrimsonText-Regular.ttf"),
	m_boldFont("fonts/CrimsonText/CrimsonText-Bold.ttf")
{
	initVariables();
}

//getters
const sf::Font& MenuTheme::getRegularFont() const
{
	return m_regularFont;
}

sf::Color MenuTheme::getBackgroundColor() const
{
	return m_backgroundColor;
}

sf::Color MenuTheme::getTitleColor() const
{
	return m_titleColor;
}

unsigned MenuTheme::getTitleSize() const
{
	return m_titleSize;
}

float MenuTheme::getTitleTop() const
{
	return m_titleTop;
}

float MenuTheme::getButtonWidth() const
{
	return m_buttonWidth;
}

float MenuTheme::getButtonHeight() const
{
	return m_buttonHeight;
}

float MenuTheme::getButtonGap() const
{
	return m_buttonGap;
}

unsigned MenuTheme::getButtonTextSize() const
{
	return m_buttonTextSize;
}

float MenuTheme::getButtonCornerRadius() const
{
	return m_buttonCornerRadius;
}

float MenuTheme::getButtonShadowOffset() const
{
	return m_buttonShadowOffset;
}

//public functions
void MenuTheme::drawTitle(sf::RenderTarget& target, const std::string& text,
	float windowWidth) const
{
	//centred horizontally near the top
	sf::Text title(m_boldFont, text, m_titleSize);
	title.setFillColor(m_titleColor);
	const sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f, titleBounds.position.y});
	title.setPosition({windowWidth / 2.f, m_titleTop});
	target.draw(title);
}
