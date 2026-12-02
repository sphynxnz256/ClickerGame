#include "stdafx.h"
#include "rules/Upgrades.h"

namespace rules
{
	bool canBuyDamageUpgrade(const PlayerState& player)
	{
		return player.coins >= player.upgradeCost;
	}

	bool tryBuyDamageUpgrade(PlayerState& player)
	{
		if (canBuyDamageUpgrade(player))
		{
			player.damage *= 2.0;
			player.coins -= player.upgradeCost;
			player.upgradeCost *= 2.0;
			return true;
		}
		return false;
	}
}
