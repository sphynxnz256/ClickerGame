#include "stdafx.h"
#include "view/ButtonGroup.h"

//private functions
std::optional<std::size_t> ButtonGroup::getButtonAt(const sf::Vector2f& pos) const
{
	for (std::size_t i = 0; i < m_buttons.size(); i++)
	{
		if (m_buttons[i].isMouseOver(pos))
		{
			return i;
		}
	}
	return std::nullopt;
}

//constructors
ButtonGroup::ButtonGroup(const MenuTheme& theme)
	: m_theme(theme)
{
}

//public functions
void ButtonGroup::add(const sf::FloatRect& rect, const std::string& label)
{
	m_buttons.emplace_back(rect.position.x, rect.position.y, rect.size.x, rect.size.y,
		m_theme.getButtonCornerRadius(), m_theme.getButtonShadowOffset(), label,
		m_theme.getRegularFont(), m_theme.getButtonTextSize());
	m_enabled.push_back(true);
}

void ButtonGroup::setEnabled(std::size_t index, bool enabled)
{
	m_enabled.at(index) = enabled; //throws on a button that doesn't exist
}

void ButtonGroup::handlePress(sf::Vector2f pos)
{
	m_pressed = getButtonAt(pos);

	//a disabled button can't be pressed
	if (m_pressed.has_value() && !m_enabled[*m_pressed])
	{
		m_pressed.reset();
	}
}

std::optional<std::size_t> ButtonGroup::handleRelease(sf::Vector2f pos)
{
	//a button fires only if released over the same one that was pressed, and still enabled
	const std::optional<std::size_t> released = getButtonAt(pos);
	const bool fired = m_pressed.has_value() && released == m_pressed && m_enabled[*m_pressed];
	m_pressed.reset();

	if (fired)
	{
		return released;
	}
	return std::nullopt;
}

void ButtonGroup::cancelPress()
{
	m_pressed.reset();
}

void ButtonGroup::update(const sf::Vector2f& mousePos)
{
	for (std::size_t i = 0; i < m_buttons.size(); i++)
	{
		const bool held = m_pressed.has_value() && *m_pressed == i;
		m_buttons[i].update(mousePos, m_enabled[i], held);
	}
}

void ButtonGroup::render(sf::RenderTarget& target) const
{
	for (const Button& button : m_buttons)
	{
		button.render(target);
	}
}
