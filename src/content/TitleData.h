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
		26,                       //buttonTextSize
		16.f,                     //buttonCornerRadius
		8.f };                    //buttonShadowOffset
}
