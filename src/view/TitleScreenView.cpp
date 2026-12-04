#include "stdafx.h"
#include "view/TitleScreenView.h"

//private init functions
void TitleScreenView::initVariables()
{
	m_titleText = "Clicker Game"; //placeholder until the game has a real name
	m_buttonList = {
		{Target::Resume, "Resume"},
		{Target::Games, "Games"},
		{Target::Exit, "Exit"}
	};

	m_titleGap = 50.f;
}

void TitleScreenView::initButtons()
{
	for (std::size_t i = 0; i < m_buttonList.size(); i++)
	{
		m_buttons.add(getButtonRect(i), m_buttonList[i].second);
	}
}

//private functions
//where each button sits at rest, used when the buttons are created
sf::FloatRect TitleScreenView::getButtonRect(std::size_t index) const
{
	const float buttonWidth = m_theme.getButtonWidth();
	const float buttonHeight = m_theme.getButtonHeight();
	const float buttonGap = m_theme.getButtonGap();
	const float count = static_cast<float>(m_buttonList.size());
	const float listHeight = count * buttonHeight + (count - 1.f) * buttonGap;

	//list is centred in the area below the title
	const float areaTop = m_theme.getTitleTop() + static_cast<float>(m_theme.getTitleSize());
	const float areaHeight = m_windowHeight - areaTop;
	const float listTop = std::max(areaTop + m_titleGap / 2.f,
		areaTop + (areaHeight - listHeight) / 2.f);

	const float x = (m_windowWidth - buttonWidth) / 2.f;
	const float y = listTop + static_cast<float>(index) * (buttonHeight + buttonGap);
	return sf::FloatRect({x, y}, {buttonWidth, buttonHeight});
}

void TitleScreenView::setResumeEnabled(bool enabled)
{
	for (std::size_t i = 0; i < m_buttonList.size(); i++)
	{
		if (m_buttonList[i].first == Target::Resume)
		{
			m_buttons.setEnabled(i, enabled);
		}
	}
}

//constructors
TitleScreenView::TitleScreenView(const MenuTheme& theme, const sf::Vector2u& windowSize)
	: m_theme(theme),
	m_windowWidth(static_cast<float>(windowSize.x)),
	m_windowHeight(static_cast<float>(windowSize.y)),
	m_buttons(theme)
{
	initVariables();
	initButtons();
}

//public functions
void TitleScreenView::handlePress(sf::Vector2f pos, bool resumeEnabled)
{
	setResumeEnabled(resumeEnabled);
	m_buttons.handlePress(pos);
}

TitleScreenView::Action TitleScreenView::handleRelease(sf::Vector2f pos)
{
	const std::optional<std::size_t> fired = m_buttons.handleRelease(pos);

	if (fired.has_value())
	{
		switch (m_buttonList[*fired].first)
		{
		case Target::Resume:
			return Action::Resume;
		case Target::Games:
			return Action::Games;
		case Target::Exit:
			return Action::Exit;
		}
	}
	return Action::None;
}

void TitleScreenView::cancelPress()
{
	m_buttons.cancelPress();
}

void TitleScreenView::update(const sf::Vector2f& mousePos, bool resumeEnabled)
{
	setResumeEnabled(resumeEnabled);
	m_buttons.update(mousePos);
}

void TitleScreenView::render(sf::RenderTarget& target) const
{
	m_theme.drawTitle(target, m_titleText, m_windowWidth);
	m_buttons.render(target);
}
