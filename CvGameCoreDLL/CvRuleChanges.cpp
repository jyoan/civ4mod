// CvRuleChanges.cpp (added by Trait Workshop)
//
// RuleChanges of the traits: the constants of GlobalDefines.xml that are the same for everyone in BtS, changed for the player with the
// trait. The table of the constants is TRAIT_RULE_LIST in CvEnums.h. Each player keeps the sums of its traits together with the list
// of the traits (CvPlayer::getHeldTraits), and the DLL reads getRuleValue of the player, the city or the unit instead of the constant.
// A player without such a trait has the value of the file as it is.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvInfos.h"
#include "CvGameAI.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvUnit.h"


// --- The table

// The values of GlobalDefines.xml: made again when they change (CvGlobals::cacheGlobals)
static int g_aiTraitRuleBases[NUM_TRAIT_RULE_TYPES];

const char* getTraitRuleName(TraitRuleTypes eRule)
{
#define TRAIT_RULE_NAME(eName, iMin, iMax) #eName,
	static const char* const aszNames[NUM_TRAIT_RULE_TYPES] = { TRAIT_RULE_LIST(TRAIT_RULE_NAME) };
#undef TRAIT_RULE_NAME

	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");
	return aszNames[eRule];
}

const char* getTraitRuleTextKey(TraitRuleTypes eRule)
{
#define TRAIT_RULE_TEXT_KEY(eName, iMin, iMax) "TXT_KEY_RULE_" #eName,
	static const char* const aszTextKeys[NUM_TRAIT_RULE_TYPES] = { TRAIT_RULE_LIST(TRAIT_RULE_TEXT_KEY) };
#undef TRAIT_RULE_TEXT_KEY

	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");
	return aszTextKeys[eRule];
}

TraitRuleTypes findTraitRule(const char* szName)
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		if (strcmp(getTraitRuleName((TraitRuleTypes)iI), szName) == 0)
		{
			return (TraitRuleTypes)iI;
		}
	}

	return NO_TRAIT_RULE;
}

void cacheTraitRuleBases()
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		g_aiTraitRuleBases[iI] = GC.getDefineINT(getTraitRuleName((TraitRuleTypes)iI));
	}
}

int getTraitRuleBase(TraitRuleTypes eRule)
{
	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");
	return g_aiTraitRuleBases[eRule];
}

// The lowest and the highest value that the traits can make, so that no sum of them breaks a rule (a range of 0, a division by 0)
int limitTraitRule(TraitRuleTypes eRule, int iValue)
{
#define TRAIT_RULE_LIMITS(eName, iMin, iMax) { iMin, iMax },
	static const int aaiLimits[NUM_TRAIT_RULE_TYPES][2] = { TRAIT_RULE_LIST(TRAIT_RULE_LIMITS) };
#undef TRAIT_RULE_LIMITS

	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");
	return range(iValue, aaiLimits[eRule][0], aaiLimits[eRule][1]);
}

// For the texts that also show without a game (the Civilopedia from the main menu)
int getActivePlayerRuleValue(TraitRuleTypes eRule)
{
	PlayerTypes ePlayer = GC.getGameINLINE().getActivePlayer();

	return ((ePlayer != NO_PLAYER) ? GET_PLAYER(ePlayer).getRuleValue(eRule) : getTraitRuleBase(eRule));
}


// --- CvPlayer

// From getHeldTraits, when the list of the traits is made again
void CvPlayer::cacheRuleChanges() const
{
	int iI, iJ;

	for (iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		m_aiRuleChanges[iI] = 0;
		for (iJ = 0; iJ < (int)m_aeHeldTraits.size(); iJ++)
		{
			m_aiRuleChanges[iI] += GC.getTraitInfo(m_aeHeldTraits[iJ]).getRuleChange((TraitRuleTypes)iI);
		}
	}
}

// The value of a constant for this player: that of GlobalDefines.xml with the changes of the traits
int CvPlayer::getRuleValue(TraitRuleTypes eRule) const
{
	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");

	if (getLeaderType() == NO_LEADER)
	{
		return getTraitRuleBase(eRule);
	}

	getHeldTraits();	// makes m_aiRuleChanges again when the traits are not the same
	if (m_aiRuleChanges[eRule] == 0)
	{
		return getTraitRuleBase(eRule);
	}

	return limitTraitRule(eRule, getTraitRuleBase(eRule) + m_aiRuleChanges[eRule]);
}

// From changeFreeTraitCount, before the player gains or loses the trait (bAfter false) and after it (true): what is counted or kept
// with a constant. The plots that a ship blockades are counted (CvPlot::changeBlockadedCount), so the blockades stop for the moment of
// the change and start again with the new range. No unit is fortified for more turns than now possible
void CvPlayer::updateTraitRules(TraitTypes eTrait, bool bAfter)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	bool bBlockade = (kTrait.getRuleChange(TRAIT_RULE_SHIP_BLOCKADE_RANGE) != 0);
	bool bFortify = (bAfter && kTrait.getRuleChange(TRAIT_RULE_MAX_FORTIFY_TURNS) != 0);
	CvUnit* pLoopUnit;
	int iLoop;

	if (!bBlockade && !bFortify)
	{
		return;
	}

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (bBlockade && pLoopUnit->isBlockading())
		{
			pLoopUnit->updatePlunder(bAfter ? 1 : -1, true);
		}

		if (bFortify)
		{
			pLoopUnit->setFortifyTurns(pLoopUnit->getFortifyTurns());
		}
	}
}


// --- CvCity

int CvCity::getRuleValue(TraitRuleTypes eRule) const
{
	return GET_PLAYER(getOwnerINLINE()).getRuleValue(eRule);
}

// How much of its defense bombarding can take away from the city. MAX_CITY_DEFENSE_DAMAGE of the file stays what a damage of 100% is
int CvCity::getMaxDefenseDamage() const
{
	return std::min(GC.getMAX_CITY_DEFENSE_DAMAGE(), getRuleValue(TRAIT_RULE_MAX_CITY_DEFENSE_DAMAGE));
}


// --- CvUnit

int CvUnit::getRuleValue(TraitRuleTypes eRule) const
{
	return GET_PLAYER(getOwnerINLINE()).getRuleValue(eRule);
}
