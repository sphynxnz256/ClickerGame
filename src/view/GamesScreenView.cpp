#include "stdafx.h"
#include "view/GamesScreenView.h"

//private init functions
void GamesScreenView::initVariables()
{
	m_titleText = "Games";
	m_messageText = "No saved games";
	m_buttonList = {
		{Target::NewGame, "New Game"},
		{Target::Back, "Back"}
	};

	m_messageSize = 26;
	m_bottomMargin = 60.f;
}

void GamesScreenView::initButtons()
{
	for (std::size_t i = 0; i < m_buttonList.size(); i++)
	{
		m_buttons.add(getButtonRect(i), m_buttonList[i].second);
	}
}

//private functions
//where each button sits at rest, used when the buttons are created
sf::FloatRect GamesScreenView::getButtonRect(std::size_t index) const
{
	const float buttonWidth = m_theme.getButtonWidth();
	const float buttonHeight = m_theme.getButtonHeight();
	const float buttonGap = m_theme.getButtonGap();
	const float count = static_cast<float>(m_buttonList.size());
	const float listHeight = count * buttonHeight + (count - 1.f) * buttonGap;

	//list sits at the bottom of the window
	const float listTop = m_windowHeight - m_bottomMargin - listHeight;

	const float x = (m_windowWidth - buttonWidth) / 2.f;
	const float y = listTop + static_cast<float>(index) * (buttonHeight + buttonGap);
	return sf::FloatRect({x, y}, {buttonWidth, buttonHeight});
}

void GamesScreenView::renderMessage(sf::RenderTarget& target) const
{
	//centred in the window
	sf::Text message(m_theme.getRegularFont(), m_messageText, m_messageSize);
	message.setFillColor(m_theme.getTitleColor());
	const sf::FloatRect messageBounds = message.getLocalBounds();
	message.setOrigin(messageBounds.position + messageBounds.size / 2.f);
	message.setPosition({m_windowWidth / 2.f, m_windowHeight / 2.f});
	target.draw(message);
}

//constructors
GamesScreenView::GamesScreenView(const MenuTheme& theme, const sf::Vector2u& windowSize)
	: m_theme(theme),
	m_windowWidth(static_cast<float>(windowSize.x)),
	m_windowHeight(static_cast<float>(windowSize.y)),
	m_buttons(theme)
{
	initVariables();
	initButtons();
}

//public functions
void GamesScreenView::handlePress(sf::Vector2f pos)
{
	m_buttons.handlePress(pos);
}

GamesScreenView::Action GamesScreenView::handleRelease(sf::Vector2f pos)
{
	const std::optional<std::size_t> fired = m_buttons.handleRelease(pos);

	if (fired.has_value())
	{
		switch (m_buttonList[*fired].first)
		{
		case Target::NewGame:
			return Action::NewGame;
		case Target::Back:
			return Action::Back;
		}
	}
	return Action::None;
}

void GamesScreenView::cancelPress()
{
	m_buttons.cancelPress();
}

void GamesScreenView::update(const sf::Vector2f& mousePos)
{
	m_buttons.update(mousePos);
}

void GamesScreenView::render(sf::RenderTarget& target) const
{
	m_theme.drawTitle(target, m_titleText, m_windowWidth);
	renderMessage(target);
	m_buttons.render(target);
}
