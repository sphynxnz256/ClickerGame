#include "stdafx.h"
#include "view/HudView.h"
#include "view/NumberFormat.h"
#include "rules/Upgrades.h"
#include "content/EnemyType.h"
#include "state/EnemyState.h"

/*the hud shows coins, damage, the upgrade cost tooltip and the two buttons*/

//private init functions
void HudView::initVariables()
{
	m_buttonWidth = 100.f;
	m_buttonHeight = 30.f;
	m_buttonTextSize = 20;
	m_buttonCornerRadius = 5.f;
	m_buttonShadowOffset = 2.5f;
	m_menuButtonMargin = 20.f;
	m_retreatSettleTime = 0.12f;
	resetInteractionState();
}

//private functions
void HudView::resetInteractionState()
{
	m_menuPressed = false;
	m_retreatWasClickable = false;
	m_retreatSettleLeft = 0.f;
	m_retreatHolding = false;
	m_retreatVisible = false;
	m_showUpgradeCost = false;
}

void HudView::updateText(const PlayerState& player)
{
	m_coinsText.setString("Coins: " + formatNumber(player.coins));
	m_damageText.setString("Damage: " + formatNumber(player.damage));
	m_upgradeCostText.setString("Upgrade damage cost: " + formatNumber(player.upgradeCost) + " Coins");
}

//constructor
HudView::HudView(const sf::Font& font, const PlayerState& player,
	const sf::Vector2u& windowSize)
	: m_coinsText(font), m_damageText(font), m_upgradeCostText(font)
{
	initVariables();
	updateText(player);

	//displays the amount of coins the player as earned
	m_coinsText.setCharacterSize(24);
	m_coinsText.setOutlineColor(sf::Color::Black);
	m_coinsText.setOutlineThickness(1.f);
	m_coinsText.setPosition({20.f, 20.f});

	//displays the current damage the player deals
	m_damageText.setCharacterSize(24);
	m_damageText.setOutlineColor(sf::Color::Black);
	m_damageText.setOutlineThickness(1.f);
	m_damageText.setPosition({20.f,
		m_coinsText.getPosition().y + m_coinsText.getGlobalBounds().size.y + 10.f});

	//displays current cost of upgrade
	m_upgradeCostText.setCharacterSize(16);
	m_upgradeCostText.setOutlineColor(sf::Color::Black);
	m_upgradeCostText.setOutlineThickness(1.f);

	//creates an upgrade button for upgrading damage
	float upgradeX = 20.f;
	float upgradeY = m_damageText.getPosition().y + m_damageText.getGlobalBounds().size.y + 10.f;
	m_upgradeButton.emplace(upgradeX, upgradeY, m_buttonWidth, m_buttonHeight,
		m_buttonCornerRadius, m_buttonShadowOffset, "Upgrade", font, m_buttonTextSize);

	//set upgrade cost text position once upgrade button's position is set
	m_upgradeCostText.setPosition({20.f,
		m_upgradeButton->getPosition().y + m_upgradeButton->getGlobalBounds().size.y + 5.f});

	//creates a retreat button for escaping a boss fight
	float retreatX = 20.f;
	float retreatY = m_upgradeCostText.getPosition().y
		+ m_upgradeCostText.getGlobalBounds().size.y + 10.f;
	m_retreatButton.emplace(retreatX, retreatY, m_buttonWidth, m_buttonHeight,
		m_buttonCornerRadius, m_buttonShadowOffset, "Retreat", font, m_buttonTextSize);

	//creates a menu button in the bottom-right corner for returning to the title screen
	float menuX = windowSize.x - m_buttonWidth - m_menuButtonMargin;
	float menuY = windowSize.y - m_buttonHeight - m_menuButtonMargin;
	m_menuButton.emplace(menuX, menuY, m_buttonWidth, m_buttonHeight,
		m_buttonCornerRadius, m_buttonShadowOffset, "Menu", font, m_buttonTextSize);
}

//public functions
bool HudView::upgradeButtonContains(const sf::Vector2f& pos)
{
	return m_upgradeButton->isMouseOver(pos);
}

bool HudView::retreatButtonContains(const sf::Vector2f& pos)
{
	return m_retreatButton->isMouseOver(pos);
}

bool HudView::handlePress(const sf::Vector2f& pos)
{
	m_menuPressed = m_menuButton->isMouseOver(pos);
	return m_menuPressed;
}

bool HudView::handleRelease(const sf::Vector2f& pos)
{
	const bool fired = m_menuPressed && m_menuButton->isMouseOver(pos);
	m_menuPressed = false;
	return fired;
}

void HudView::cancelPress()
{
	m_menuPressed = false;
}

void HudView::resetButtonState()
{
	resetInteractionState();
	m_upgradeButton->resetState();
	m_retreatButton->resetState();
	m_menuButton->resetState();
}

void HudView::update(float dt, const GameState& state, const sf::Vector2f& mousePos,
	bool mouseHeld)
{
	if (m_retreatSettleLeft > 0.f)
	{
		m_retreatSettleLeft -= dt;
	}

	updateText(state.player);

	m_upgradeButton->update(mousePos, rules::canBuyDamageUpgrade(state.player), mouseHeld);
	m_showUpgradeCost = m_upgradeButton->isMouseOver(mousePos);

	//keep the retreat button while a press on it is held and briefly after, so it pops back up
	const bool bossFighting = state.enemy.type->isBoss && state.phase == Phase::Fighting;
	//the press frame already has the phase changed by Game::handleClick, so last frame's state
	//makes the press valid; a press during the settle pause is not valid
	const bool pressable = bossFighting || m_retreatWasClickable || m_retreatHolding;
	const bool holding = pressable && mouseHeld && m_retreatButton->isMouseOver(mousePos);
	if (m_retreatHolding && !holding)
	{
		m_retreatSettleLeft = m_retreatSettleTime;
	}
	m_retreatVisible = bossFighting || holding || m_retreatSettleLeft > 0.f;
	m_retreatButton->update(mousePos, true, mouseHeld && pressable);
	m_retreatWasClickable = bossFighting;
	m_retreatHolding = holding;

	m_menuButton->update(mousePos, true, mouseHeld);
}

void HudView::render(sf::RenderTarget& target) const
{
	target.draw(m_coinsText);
	target.draw(m_damageText);

	m_upgradeButton->render(target);
	if (m_showUpgradeCost)
	{
		target.draw(m_upgradeCostText);
	}

	if (m_retreatVisible)
	{
		m_retreatButton->render(target);
	}

	m_menuButton->render(target);
}
