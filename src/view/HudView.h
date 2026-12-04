#pragma once

#include "view/Button.h"
#include "state/GameState.h"
#include "state/PlayerState.h"

class HudView
{
private:
	sf::Text m_coinsText;
	sf::Text m_damageText;
	sf::Text m_upgradeCostText;

	std::optional<Button> m_upgradeButton;
	std::optional<Button> m_retreatButton;
	std::optional<Button> m_menuButton;

	float m_buttonWidth;
	float m_buttonHeight;
	unsigned m_buttonTextSize;
	float m_buttonCornerRadius;
	float m_buttonShadowOffset;
	float m_menuButtonMargin; //distance from the bottom and right edges

	//a press started on the menu button and has not been released
	bool m_menuPressed;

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
	//the hud's own interaction state, without the buttons, which may not exist yet
	void resetInteractionState();
	void updateText(const PlayerState& player);

public:
	HudView(const sf::Font& font, const PlayerState& player, const sf::Vector2u& windowSize);

	bool upgradeButtonContains(const sf::Vector2f& pos);
	bool retreatButtonContains(const sf::Vector2f& pos);

	//true means the press belongs to the menu button
	bool handlePress(const sf::Vector2f& pos);
	//true when the release is over the menu button that the press started on
	bool handleRelease(const sf::Vector2f& pos);
	//forget a press that started on the menu button, for when its release will not arrive
	void cancelPress();
	//forget all button interaction, for when a different game takes over the hud
	void resetButtonState();
	void update(float dt, const GameState& state, const sf::Vector2f& mousePos, bool mouseHeld);
	void render(sf::RenderTarget& target) const;
};
