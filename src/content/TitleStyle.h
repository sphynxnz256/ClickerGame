#pragma once

//the look of the title screen: colours and sizes of the title and the button list
struct TitleStyle
{
	sf::Color backgroundColor;
	sf::Color titleColor;
	unsigned titleSize;
	float buttonWidth;
	float buttonHeight;
	float buttonGap; //space between buttons
	float titleGap; //space between the title and the first button
	unsigned buttonTextSize;
	float buttonCornerRadius; //height / 2 gives a pill, 0 a plain rectangle
	float buttonShadowOffset; //pixels below the button, 0 for no shadow
};
