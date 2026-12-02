#include "stdafx.h"
#include "view/TitleScreenView.h"

//private init functions
void TitleScreenView::initVariables()
{
	m_titleText = "Clicker Game"; //placeholder until the game has a real name
	m_buttonLabels = {"Resume", "Games", "Exit"};

	m_titleTop = 40.f;

	m_backgroundColor = sf::Color(22, 25, 30);
	m_titleColor = sf::Color(215, 222, 230);
	m_titleSize = 60;
	m_buttonWidth = 250.f;
	m_buttonHeight = 50.f;
	m_buttonGap = 24.f;
	m_titleGap = 50.f;
	m_buttonTextSize = 26;
	m_buttonCornerRadius = 16.f;
	m_buttonShadowOffset = 8.f;
}

void TitleScreenView::initButtons()
{
	for (std::size_t i = 0; i < m_buttonLabels.size(); i++)
	{
		const sf::FloatRect rect = getButtonRect(i);
		m_buttons.emplace_back(rect.position.x, rect.position.y, rect.size.x, rect.size.y,
			m_buttonCornerRadius, m_buttonShadowOffset, m_buttonLabels[i], m_regularFont,
			m_buttonTextSize);
	}
}

//private functions
//one place for button rectangles at rest, so drawing and hit-testing agree
sf::FloatRect TitleScreenView::getButtonRect(std::size_t index) const
{
	const float count = static_cast<float>(m_buttonLabels.size());
	const float listHeight = count * m_buttonHeight + (count - 1.f) * m_buttonGap;

	//list is centred in the area below the title
	const float areaTop = m_titleTop + static_cast<float>(m_titleSize);
	const float areaHeight = m_windowHeight - areaTop;
	const float listTop = std::max(areaTop + m_titleGap / 2.f,
		areaTop + (areaHeight - listHeight) / 2.f);

	const float x = (m_windowWidth - m_buttonWidth) / 2.f;
	const float y = listTop + static_cast<float>(index) * (m_buttonHeight + m_buttonGap);
	return sf::FloatRect({x, y}, {m_buttonWidth, m_buttonHeight});
}

std::optional<TitleScreenView::Target> TitleScreenView::getTargetAt(const sf::Vector2f& pos) const
{
	const Target all[] = {Target::Resume, Target::Games, Target::Exit};
	for (Target target : all)
	{
		if (m_buttons[static_cast<std::size_t>(target)].isMouseOver(pos))
		{
			return target;
		}
	}
	return std::nullopt;
}

//constructors
TitleScreenView::TitleScreenView(const sf::Vector2u& windowSize)
	: m_regularFont("fonts/CrimsonText/CrimsonText-Regular.ttf"),
	m_boldFont("fonts/CrimsonText/CrimsonText-Bold.ttf"),
	m_windowWidth(static_cast<float>(windowSize.x)),
	m_windowHeight(static_cast<float>(windowSize.y))
{
	initVariables();
	initButtons();
}

//getters
sf::Color TitleScreenView::getBackgroundColor() const
{
	return m_backgroundColor;
}

//public functions
void TitleScreenView::handlePress(sf::Vector2f pos, bool resumeEnabled)
{
	m_pressed = getTargetAt(pos);

	//a disabled resume can't be pressed
	if (!resumeEnabled && m_pressed.has_value() && *m_pressed == Target::Resume)
	{
		m_pressed.reset();
	}
}

TitleScreenView::Action TitleScreenView::handleRelease(sf::Vector2f pos)
{
	//a button fires only if released over the same one that was pressed
	const std::optional<Target> released = getTargetAt(pos);
	const bool fired = m_pressed.has_value() && released == m_pressed;
	m_pressed.reset();

	if (fired)
	{
		switch (*released)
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
	m_pressed.reset();
}

void TitleScreenView::update(const sf::Vector2f& mousePos, bool resumeEnabled)
{
	for (std::size_t i = 0; i < m_buttonLabels.size(); i++)
	{
		const Target buttonTarget = static_cast<Target>(i);
		const bool enabled = !(buttonTarget == Target::Resume && !resumeEnabled);
		const bool held = m_pressed.has_value() && *m_pressed == buttonTarget;
		m_buttons[i].update(mousePos, enabled, held);
	}
}

void TitleScreenView::render(sf::RenderTarget& target) const
{
	//title, centred horizontally near the top
	sf::Text title(m_boldFont, m_titleText, m_titleSize);
	title.setFillColor(m_titleColor);
	const sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f, titleBounds.position.y});
	title.setPosition({m_windowWidth / 2.f, m_titleTop});
	target.draw(title);

	for (const Button& button : m_buttons)
	{
		button.render(target);
	}
}
