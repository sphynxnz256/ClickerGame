#pragma once

#include "view/Button.h"
#include "view/MenuTheme.h"

//the buttons on one menu screen: tracks the press and reports which button fired
class ButtonGroup
{
private:
	const MenuTheme& m_theme;

	std::vector<Button> m_buttons;
	std::vector<bool> m_enabled; //one per button, same order
	std::optional<std::size_t> m_pressed;

	std::optional<std::size_t> getButtonAt(const sf::Vector2f& pos) const;

public:
	//constructors
	ButtonGroup(const MenuTheme& theme);

	//public functions
	//buttons are indexed in the order they are added and start enabled
	void add(const sf::FloatRect& rect, const std::string& label);
	void setEnabled(std::size_t index, bool enabled);

	void handlePress(sf::Vector2f pos);
	//the index of the button that fired, if any
	std::optional<std::size_t> handleRelease(sf::Vector2f pos);
	//forget the current press
	void cancelPress();
	void update(const sf::Vector2f& mousePos);
	void render(sf::RenderTarget& target) const;
};
