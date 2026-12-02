#include "stdafx.h"
#include "view/TitleScreenView.h"

//private init functions
void TitleScreenView::initVariables()
{
	m_titleText = "Clicker Game"; //placeholder until the game has a real name
	m_buttonLabels = {"Resume", "Games", "Exit"};

	m_titleTop = 40.f;
}

void TitleScreenView::initButtons()
{
	for (std::size_t i = 0; i < m_buttonLabels.size(); i++)
	{
		const sf::FloatRect rect = getButtonRect(i);
		m_buttons.emplace_back(rect.position.x, rect.position.y, rect.size.x, rect.size.y,
			content::titleStyle.buttonCornerRadius, content::titleStyle.buttonShadowOffset,
			m_buttonLabels[i], m_regularFont, content::titleStyle.buttonTextSize);
	}
}

//private functions
//one place for button rectangles at rest, so drawing and hit-testing agree
sf::FloatRect TitleScreenView::getButtonRect(std::size_t index) const
{
	const TitleStyle& style = content::titleStyle;
	const float count = static_cast<float>(m_buttonLabels.size());
	const float listHeight = count * style.buttonHeight + (count - 1.f) * style.buttonGap;

	//list is centred in the area below the title
	const float areaTop = m_titleTop + static_cast<float>(style.titleSize);
	const float areaHeight = m_windowHeight - areaTop;
	const float listTop = std::max(areaTop + style.titleGap / 2.f,
		areaTop + (areaHeight - listHeight) / 2.f);

	const float x = (m_windowWidth - style.buttonWidth) / 2.f;
	const float y = listTop + static_cast<float>(index) * (style.buttonHeight + style.buttonGap);
	return sf::FloatRect({x, y}, {style.buttonWidth, style.buttonHeight});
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
	return content::titleStyle.backgroundColor;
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

void TitleScreenView::render(sf::RenderTarget& target, const sf::Vector2f& mousePos,
	bool resumeEnabled)
{
	const TitleStyle& style = content::titleStyle;

	//title, centred horizontally near the top
	sf::Text title(m_boldFont, m_titleText, style.titleSize);
	title.setFillColor(style.titleColor);
	const sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f, titleBounds.position.y});
	title.setPosition({m_windowWidth / 2.f, m_titleTop});
	target.draw(title);

	for (std::size_t i = 0; i < m_buttonLabels.size(); i++)
	{
		const Target buttonTarget = static_cast<Target>(i);
		const bool enabled = !(buttonTarget == Target::Resume && !resumeEnabled);
		const bool held = m_pressed.has_value() && *m_pressed == buttonTarget;
		m_buttons[i].render(target, mousePos, enabled, held);
	}
}
