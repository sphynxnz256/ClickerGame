#include "stdafx.h"
#include "view/Button.h"
#include "view/RoundedRectangleShape.h"

//private init functions
void Button::initVariables()
{
	m_fillColor = sf::Color(64, 72, 84);
	m_hoverFillColor = sf::Color(88, 98, 112);
	m_pressedFillColor = sf::Color(46, 52, 62);
	m_disabledFillColor = sf::Color(58, 61, 66);
	m_textColor = sf::Color(230, 235, 242);
	m_disabledTextColor = sf::Color(112, 116, 124);
	m_shadowLayers = 4;
	m_shadowColor = sf::Color(0, 0, 0, 140);
	m_hoverLift = 1.f;
	m_pressSink = 2.f;
	m_shadowLayerGrow = 1.f;
	resetState();
}

//constructors
Button::Button(float positionX, float positionY, float width, float height,
	float cornerRadius, float shadowOffset, std::string text, const sf::Font& font,
	unsigned characterSize)
	: m_rect({positionX, positionY}, {width, height}), m_label(font, text, characterSize),
	m_cornerRadius(cornerRadius), m_shadowOffset(shadowOffset)
{
	initVariables();

	//centre the label's origin so its position is the middle of the button
	const sf::FloatRect textBounds = m_label.getLocalBounds();
	m_label.setOrigin(textBounds.position + textBounds.size / 2.f);
}

//getters
sf::FloatRect Button::getGlobalBounds() const
{
	return m_rect;
}

sf::Vector2f Button::getPosition() const
{
	return m_rect.position;
}

//public functions
bool Button::isMouseOver(const sf::Vector2f& mousePos) const
{
	return m_rect.contains(mousePos);
}

void Button::resetState()
{
	m_pressStarted = false;
	m_held = false;
	m_enabled = true;
	m_currentFillColor = m_fillColor;
	m_currentLift = 0.f;
	m_label.setFillColor(m_textColor);
	m_label.setPosition(m_rect.position + m_rect.size / 2.f);
}

void Button::update(const sf::Vector2f& mousePos, bool enabled, bool held)
{
	//a press starts on a fresh mouse down over an enabled button and lasts
	//until release, so it still looks pressed if the click just disabled the button
	const bool over = isMouseOver(mousePos);
	if (held && !m_held && over && m_enabled)
	{
		m_pressStarted = true;
	}
	else if (!held)
	{
		m_pressStarted = false;
	}
	const bool disabled = !enabled;
	const bool hovered = enabled && over;
	const bool pressed = m_pressStarted && held && over;

	//look, chosen by state
	m_currentLift = 0.f;
	m_currentFillColor = m_fillColor;
	sf::Color textColor = m_textColor;
	if (pressed)
	{
		m_currentLift = -m_pressSink;
		m_currentFillColor = m_pressedFillColor;
	}
	else if (disabled)
	{
		m_currentFillColor = m_disabledFillColor;
		textColor = m_disabledTextColor;
	}
	else if (hovered)
	{
		m_currentLift = m_hoverLift;
		m_currentFillColor = m_hoverFillColor;
	}

	//label centred in the button
	m_label.setFillColor(textColor);
	m_label.setPosition({m_rect.position.x + m_rect.size.x / 2.f,
		m_rect.position.y - m_currentLift + m_rect.size.y / 2.f});

	m_held = held;
	m_enabled = enabled;
}

void Button::render(sf::RenderTarget& target) const
{
	//shadow stays at the rest position, soft shadows stack layers that grow a little
	if (m_shadowOffset > 0.f && m_shadowLayers > 0)
	{
		sf::Color shadowColor = m_shadowColor;
		shadowColor.a = static_cast<std::uint8_t>(shadowColor.a / m_shadowLayers);
		for (int layer = 0; layer < m_shadowLayers; layer++)
		{
			const float grow = static_cast<float>(layer) * m_shadowLayerGrow;
			RoundedRectangleShape shadow(m_rect.size + sf::Vector2f(grow * 2.f, grow * 2.f),
				m_cornerRadius + grow);
			shadow.setPosition({m_rect.position.x - grow,
				m_rect.position.y + m_shadowOffset - grow});
			shadow.setFillColor(shadowColor);
			target.draw(shadow);
		}
	}

	//body, moved by state
	RoundedRectangleShape body(m_rect.size, m_cornerRadius);
	body.setPosition({m_rect.position.x, m_rect.position.y - m_currentLift});
	body.setFillColor(m_currentFillColor);
	target.draw(body);

	target.draw(m_label);
}
