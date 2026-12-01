#pragma once

#include "content/TitleStyle.h"

namespace content
{
	inline const TitleStyle titleStyle{
		sf::Color(22, 25, 30),    //backgroundColor
		sf::Color(215, 222, 230), //titleColor
		60,                       //titleSize
		250.f,                    //buttonWidth
		50.f,                     //buttonHeight
		24.f,                     //buttonGap
		50.f,                     //titleGap
		16.f,                     //cornerRadius
		sf::Color(64, 72, 84),    //fillColor
		sf::Color(88, 98, 112),   //hoverFillColor
		sf::Color(46, 52, 62),    //pressedFillColor
		sf::Color(38, 42, 50),    //disabledFillColor
		sf::Color(230, 235, 242), //textColor
		sf::Color(105, 112, 124), //disabledTextColor
		26,                       //textSize
		8.f,                      //shadowOffset
		4,                        //shadowLayers
		sf::Color(0, 0, 0, 140),  //shadowColor
		1.f,                      //hoverLift
		2.f };                    //pressSink
}
