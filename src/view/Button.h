#pragma once

#include "content/ButtonData.h"

//a rounded button with a shadow, drawn by state: normal, hovered, pressed or disabled
class Button
{
private:
	//private variables
	sf::FloatRect m_rect; //at rest, not lifted or sunk
	sf::Text m_label;
	float m_cornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	float m_shadowOffset; //pixels below the button, 0 for no shadow
	float m_shadowLayerGrow; //pixels each extra shadow layer grows on every side
	bool m_pressStarted; //a press started on this button and has not been released
	bool m_wasHeld; //held value of the previous render
	bool m_wasEnabled; //enabled value of the previous render

	void initVariables();

public:
	//constructors
	Button(float positionX, float positionY, float width, float height,
		float cornerRadius, float shadowOffset, std::string text, const sf::Font& font,
		unsigned characterSize);

	//getters
	sf::FloatRect getGlobalBounds() const;
	sf::Vector2f getPosition() const;

	//public functions
	bool isMouseOver(const sf::Vector2f& mousePos) const;

	//held means the current press started on this button
	void render(sf::RenderTarget& target, const sf::Vector2f& mousePos, bool enabled,
		bool held);
};
