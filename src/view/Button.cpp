#include "stdafx.h"
#include "view/Button.h"
#include "view/RoundedRectangleShape.h"

//private init functions
void Button::initVariables()
{
	m_shadowLayerGrow = 1.f;
	m_pressStarted = false;
	m_wasHeld = false;
	m_wasEnabled = true;
}

//constructors
Button::Button(float positionX, float positionY, float width, float height,
	float cornerRadius, float shadowOffset, std::string text, const sf::Font& font,
	unsigned characterSize)
	: m_rect({positionX, positionY}, {width, height}), m_label(font, text, characterSize),
	m_cornerRadius(cornerRadius), m_shadowOffset(shadowOffset)
{
	initVariables();

	//centre the label's origin so it can be placed at the middle of the button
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

void Button::render(sf::RenderTarget& target, const sf::Vector2f& mousePos, bool enabled,
	bool held)
{
	const ButtonStyle& style = content::buttonStyle;

	//state: a press starts on a fresh mouse down over an enabled button and lasts
	//until release, so it still looks pressed if the click just disabled the button
	const bool over = isMouseOver(mousePos);
	if (held && !m_wasHeld && over && m_wasEnabled)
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

	//shadow stays at the rest position, soft shadows stack layers that grow a little
	if (m_shadowOffset > 0.f)
	{
		sf::Color shadowColor = style.shadowColor;
		shadowColor.a = static_cast<std::uint8_t>(shadowColor.a / style.shadowLayers);
		for (int layer = 0; layer < style.shadowLayers; layer++)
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
	float lift = 0.f;
	sf::Color fill = style.fillColor;
	sf::Color textColor = style.textColor;
	if (pressed)
	{
		lift = -style.pressSink;
		fill = style.pressedFillColor;
	}
	else if (disabled)
	{
		fill = style.disabledFillColor;
		textColor = style.disabledTextColor;
	}
	else if (hovered)
	{
		lift = style.hoverLift;
		fill = style.hoverFillColor;
	}
	const sf::Vector2f position(m_rect.position.x, m_rect.position.y - lift);

	RoundedRectangleShape body(m_rect.size, m_cornerRadius);
	body.setPosition(position);
	body.setFillColor(fill);
	target.draw(body);

	//label centred in the button
	m_label.setFillColor(textColor);
	m_label.setPosition(position + m_rect.size / 2.f);
	target.draw(m_label);

	m_wasHeld = held;
	m_wasEnabled = enabled;
}
