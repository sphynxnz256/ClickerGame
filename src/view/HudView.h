#pragma once

#include "view/Button.h"
#include "state/GameState.h"

class HudView
{
private:
	sf::Text m_coinsText;
	sf::Text m_damageText;
	sf::Text m_upgradeCostText;

	std::optional<Button> m_upgradeButton;
	std::optional<Button> m_retreatButton;

	float m_buttonWidth;
	float m_buttonHeight;
	unsigned m_buttonTextSize;
	float m_buttonCornerRadius;
	float m_buttonShadowOffset;

	//whether the retreat button was clickable (a boss fight in progress) last frame
	bool m_retreatWasClickable;

	//seconds the retreat button stays drawn after the press ends, so it can pop back up
	float m_retreatSettleTime;
	float m_retreatSettleLeft;

	//whether a press was being held on the retreat button last frame
	bool m_retreatHolding;

	//what render draws, worked out by update
	bool m_retreatVisible;
	bool m_showUpgradeCost;

	void initVariables();
	void updateText(const PlayerState& player);

public:
	HudView(const sf::Font& font, const PlayerState& player);

	bool upgradeButtonContains(const sf::Vector2f& pos);
	bool retreatButtonContains(const sf::Vector2f& pos);
	void update(float dt, const GameState& state, const sf::Vector2f& mousePos, bool mouseHeld);
	void render(sf::RenderTarget& target) const;
};
