#pragma once

//the look of the title screen: colours, sizes and how the buttons are drawn
struct TitleStyle
{
	sf::Color backgroundColor;
	sf::Color titleColor;
	unsigned titleSize;
	float buttonWidth;
	float buttonHeight;
	float buttonGap; //space between buttons
	float titleGap; //space between the title and the first button
	float cornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	sf::Color fillColor;
	sf::Color hoverFillColor;
	sf::Color pressedFillColor;
	sf::Color disabledFillColor;
	sf::Color textColor;
	sf::Color disabledTextColor;
	unsigned textSize;
	float shadowOffset; //pixels below the button, 0 for no shadow
	int shadowLayers; //1 is a hard shadow, 2 or more a soft one
	sf::Color shadowColor;
	float hoverLift; //pixels the button rises on hover
	float pressSink; //pixels the button sinks while pressed
};
