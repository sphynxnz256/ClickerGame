#pragma once

//the look of every button: state colours, shadow and how it moves
struct ButtonStyle
{
	sf::Color fillColor;
	sf::Color hoverFillColor;
	sf::Color pressedFillColor;
	sf::Color disabledFillColor;
	sf::Color textColor;
	sf::Color disabledTextColor;
	int shadowLayers; //1 is a hard shadow, 2 or more a soft one
	sf::Color shadowColor;
	float hoverLift; //pixels the button rises on hover
	float pressSink; //pixels the button sinks while pressed
};
