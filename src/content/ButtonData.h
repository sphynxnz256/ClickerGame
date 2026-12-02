#pragma once

#include "content/ButtonStyle.h"

namespace content
{
	inline const ButtonStyle buttonStyle{
		sf::Color(64, 72, 84),    //fillColor
		sf::Color(88, 98, 112),   //hoverFillColor
		sf::Color(46, 52, 62),    //pressedFillColor
		sf::Color(58, 61, 66),    //disabledFillColor
		sf::Color(230, 235, 242), //textColor
		sf::Color(112, 116, 124), //disabledTextColor
		4,                        //shadowLayers
		sf::Color(0, 0, 0, 140),  //shadowColor
		1.f,                      //hoverLift
		2.f };                    //pressSink
}
