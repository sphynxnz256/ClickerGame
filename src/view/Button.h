#pragma once

//a rounded button with a shadow, drawn by state: normal, hovered, pressed or disabled
class Button
{
private:
	//private variables
	sf::FloatRect m_rect; //at rest, not lifted or sunk
	sf::Text m_label;
	sf::Color m_fillColor;
	sf::Color m_hoverFillColor;
	sf::Color m_pressedFillColor;
	sf::Color m_disabledFillColor;
	sf::Color m_textColor;
	sf::Color m_disabledTextColor;
	int m_shadowLayers; //1 is a hard shadow, 2 or more a soft one
	sf::Color m_shadowColor;
	float m_hoverLift; //pixels the button rises on hover
	float m_pressSink; //pixels the button sinks while pressed
	float m_cornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	float m_shadowOffset; //pixels below the button, 0 for no shadow
	float m_shadowLayerGrow; //pixels each extra shadow layer grows on every side
	bool m_pressStarted; //a press started on this button and has not been released
	bool m_held; //held value of the previous update
	bool m_enabled; //enabled value of the previous update
	sf::Color m_currentFillColor; //body colour chosen by the last update
	float m_currentLift; //pixels the body is raised by the last update, negative when sunk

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

	//forget any press and go back to the resting, enabled look
	void resetState();

	//held means the mouse button is down; the button works out if the press began on it
	void update(const sf::Vector2f& mousePos, bool enabled, bool held);
	void render(sf::RenderTarget& target) const;
};
