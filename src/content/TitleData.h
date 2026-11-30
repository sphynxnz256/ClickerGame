#pragma once

#include "content/TitleStyle.h"

namespace content
{
	inline const TitleStyle titleStyle{
		sf::Color(13, 28, 6),     //backgroundColor
		sf::Color(241, 242, 178), //titleColor
		60,                       //titleSize
		250.f,                    //buttonWidth
		50.f,                     //buttonHeight
		24.f,                     //buttonGap
		50.f,                     //titleGap
		16.f,                     //cornerRadius
		sf::Color(70, 95, 35),    //fillColor
		sf::Color(95, 124, 50),   //hoverFillColor
		sf::Color(49, 70, 26),    //pressedFillColor
		sf::Color(40, 53, 27),    //disabledFillColor
		sf::Color(248, 242, 207), //textColor
		sf::Color(114, 132, 92),  //disabledTextColor
		26,                       //textSize
		8.f,                      //shadowOffset
		4,                        //shadowLayers
		sf::Color(0, 0, 0, 140),  //shadowColor
		1.f,                      //hoverLift
		2.f };                    //pressSink
}
