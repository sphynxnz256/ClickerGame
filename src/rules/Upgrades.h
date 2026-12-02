#pragma once

#include "state/PlayerState.h"

namespace rules
{
	//returns true if the player has enough coins for the upgrade
	bool canBuyDamageUpgrade(const PlayerState& player);

	//returns true if the upgrade was bought
	bool tryBuyDamageUpgrade(PlayerState& player);
}
