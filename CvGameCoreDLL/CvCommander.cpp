// CvCommander.cpp (added by Trait Workshop)
//
// Commander of the traits: the player has a commander (a unit of UnitClassType) instead of great generals.
// - The commander has tactics: promotions it takes like any unit, on its level-ups. The units on its plot have them
//   meanwhile (StackPromotions of the same trait with bStackHeldOnly).
// - Each tactic is also a trait (TacticTraits), whose FreePromotionSets give these promotions. It is learned when the
//   commander has all of them.
// - A great general who would be born gives a right to spread instead (CvPlayer::createGreatPeople), as long as there is a
//   tactic left without one. With a right and a learned tactic the player gets the trait of the tactic: a human player
//   chooses it in a popup (also from the military advisor), the AI takes the first of the list at once.
// - The commander gets the experience that a unit on its plot gains in a battle, at most iMaxExperiencePerCombat
//   of each battle (-1 or left out: all of it).
//
// CombatLevel of the traits, with or without a commander: all the units of the player have iCombatPercent % combat strength
// for each level, up to iMaxLevel. The levels come from the Actions (Do/iCombatLevel, for all the traits with CombatLevel)
// and, with bGreatGenerals, from the great generals: each one that counts is a level. bNoGreatGeneralUnit: the great general
// does not appear then. bAfterTactics: only a great general that does not become a right to spread (all the tactics are
// spread, or have their right).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvUnit.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvArtFileMgr.h"
#include "CvMessageControl.h"


// --- CvPlayer

// The trait of the player with a commander, the first by number. NULL without one
const CvTraitInfo* CvPlayer::getCommanderTrait() const
{
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return NULL;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).isCommander())
		{
			return &GC.getTraitInfo(aeTraits[iI]);
		}
	}

	return NULL;
}


int CvPlayer::getCommanderRights() const
{
	return m_iCommanderRights;
}


// The tactics that have not been spread
int CvPlayer::countCommanderTacticsLeft() const
{
	const CvTraitInfo* pTrait = getCommanderTrait();
	int iCount = 0;
	int iI;

	if (pTrait != NULL)
	{
		for (iI = 0; iI < pTrait->getNumCommanderTactics(); iI++)
		{
			if (!hasTrait((TraitTypes)pTrait->getCommanderTactic(iI)))
			{
				iCount++;
			}
		}
	}

	return iCount;
}


// The tactic has not been spread and a commander has learned it
bool CvPlayer::isCommanderTacticReady(TraitTypes eTactic) const
{
	const CvTraitInfo* pTrait = getCommanderTrait();
	CvUnit* pLoopUnit;
	bool bTactic = false;
	int iLoop;
	int iI;

	if (pTrait == NULL || eTactic == NO_TRAIT || hasTrait(eTactic))
	{
		return false;
	}

	for (iI = 0; iI < pTrait->getNumCommanderTactics(); iI++)
	{
		bTactic = (bTactic || pTrait->getCommanderTactic(iI) == eTactic);
	}

	if (bTactic)
	{
		for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
		{
			if (pLoopUnit->getUnitClassType() == pTrait->getCommanderUnitClass() && pLoopUnit->isTacticLearned(eTactic))
			{
				return true;
			}
		}
	}

	return false;
}


int CvPlayer::countCommanderTacticsReady() const
{
	const CvTraitInfo* pTrait = getCommanderTrait();
	int iCount = 0;
	int iI;

	if (pTrait != NULL)
	{
		for (iI = 0; iI < pTrait->getNumCommanderTactics(); iI++)
		{
			if (isCommanderTacticReady((TraitTypes)pTrait->getCommanderTactic(iI)))
			{
				iCount++;
			}
		}
	}

	return iCount;
}


// A great general is born (createGreatPeople). Commander: a right to spread a tactic, while there is a tactic left without
// one. CombatLevel: a level for the combat % of all the units. Returns true when the great general does not appear
// then; the threshold goes up as for a great general
bool CvPlayer::takeGreatGeneral(UnitTypes eGreatPerson, bool bIncrementExperience)
{
	CvWString szBuffer;
	bool bRight;
	bool bNoUnit;
	int iI;

	if (GC.getUnitInfo(eGreatPerson).getLeaderExperience() <= 0 && GC.getUnitInfo(eGreatPerson).getLeaderPromotion() == NO_PROMOTION)
	{
		return false;
	}

	bRight = (countCommanderTacticsLeft() > m_iCommanderRights);
	bNoUnit = countGreatGeneralCombatLevel(bRight);

	if (!bRight && !bNoUnit)
	{
		return false;
	}

	if (bIncrementExperience)
	{
		incrementGreatGeneralsCreated();

		changeGreatGeneralsThresholdModifier(getRuleValue(TRAIT_RULE_GREAT_GENERALS_THRESHOLD_INCREASE) * ((getGreatGeneralsCreated() / 10) + 1));

		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).getTeam() == getTeam())
			{
				GET_PLAYER((PlayerTypes)iI).changeGreatGeneralsThresholdModifier(GC.getDefineINT("GREAT_GENERALS_THRESHOLD_INCREASE_TEAM") * ((getGreatGeneralsCreated() / 10) + 1));
			}
		}
	}

	if (bRight)
	{
		m_iCommanderRights++;

		szBuffer = gDLL->getText("TXT_KEY_MISC_COMMANDER_RIGHT", m_iCommanderRights);
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNIT_GREATPEOPLE", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_UNIT_TEXT"));

		checkCommanderRights();
	}

	return true;
}


// CombatLevel: a level for this great general when a held trait counts it (bRight: it becomes a right of Commander,
// which a trait with bAfterTactics does not count). Returns true when one of those traits keeps the great general from appearing
bool CvPlayer::countGreatGeneralCombatLevel(bool bRight)
{
	CvWString szBuffer;
	bool bCounts = false;
	bool bNoUnit = false;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getCombatLevelPercent() == 0 || !kTrait.isCombatLevelGreatGenerals() || (bRight && kTrait.isCombatLevelAfterTactics())
			|| (kTrait.getMaxCombatLevel() >= 0 && getTraitCombatLevel(aeTraits[iI]) >= kTrait.getMaxCombatLevel()))
		{
			continue;
		}

		bCounts = true;
		bNoUnit = (bNoUnit || kTrait.isCombatLevelNoGreatGeneralUnit());
	}

	if (!bCounts)
	{
		return false;
	}

	m_iCombatLevelGenerals++;
	if (!bRight)
	{
		m_iCombatLevelGeneralsNoRight++;
	}

	szBuffer = gDLL->getText("TXT_KEY_MISC_COMBAT_LEVEL", getCombatLevel(), getCombatLevelPercent());
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNIT_GREATPEOPLE", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_UNIT_TEXT"));

	return bNoUnit;
}


// Do/iCombatLevel of the Actions: levels for all the traits with CombatLevel. Not below no level at all
void CvPlayer::changeActionCombatLevel(int iChange)
{
	m_iActionCombatLevel = std::max(-m_iCombatLevelGenerals, m_iActionCombatLevel + iChange);
}


// The level that a trait has: those of the Actions and the great generals that count for it, up to its cap
int CvPlayer::getTraitCombatLevel(TraitTypes eTrait) const
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iLevel = m_iActionCombatLevel;

	if (kTrait.isCombatLevelGreatGenerals())
	{
		iLevel += (kTrait.isCombatLevelAfterTactics() ? m_iCombatLevelGeneralsNoRight : m_iCombatLevelGenerals);
	}

	if (kTrait.getMaxCombatLevel() >= 0)
	{
		iLevel = std::min(iLevel, kTrait.getMaxCombatLevel());
	}

	return std::max(0, iLevel);
}


// The highest level of the held traits with the combat %
int CvPlayer::getCombatLevel() const
{
	int iLevel = 0;
	int iI;

	if ((m_iCombatLevelGenerals == 0 && m_iActionCombatLevel == 0) || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getCombatLevelPercent() != 0)
		{
			iLevel = std::max(iLevel, getTraitCombatLevel(aeTraits[iI]));
		}
	}

	return iLevel;
}


// The combat % of all the units from the levels
int CvPlayer::getCombatLevelPercent() const
{
	int iPercent = 0;
	int iI;

	if ((m_iCombatLevelGenerals == 0 && m_iActionCombatLevel == 0) || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iPercent += getTraitCombatLevel(aeTraits[iI]) * GC.getTraitInfo(aeTraits[iI]).getCombatLevelPercent();
	}

	return iPercent;
}


// After a new right or a new tactic: the AI spreads at once, a human player is asked. Called on every computer
void CvPlayer::checkCommanderRights()
{
	const CvTraitInfo* pTrait = getCommanderTrait();
	int iI;

	if (pTrait == NULL || !GC.getGameINLINE().isFinalInitialized() || countCommanderTacticsReady() == 0 || m_iCommanderRights <= 0)
	{
		return;
	}

	if (isHuman())
	{
		showCommanderPopup();
		return;
	}

	for (iI = 0; iI < pTrait->getNumCommanderTactics() && m_iCommanderRights > 0; iI++)
	{
		spreadCommanderTactic((TraitTypes)pTrait->getCommanderTactic(iI));
	}
}


// The popup with the learned tactics. Only shows for this player, and changes nothing of the game
void CvPlayer::showCommanderPopup()
{
	CvPopupInfo* pInfo;

	pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON);
	pInfo->setOnClickedPythonCallback("claudeSpreadTactic");
	gDLL->getInterfaceIFace()->addPopup(pInfo, getID());
}


// The buttons of the popup, the tactics as they are now. Hovering one shows its promotion
bool CvPlayer::launchCommanderPopup(CvPopup* pPopup) const
{
	const CvTraitInfo* pTrait = getCommanderTrait();
	int iI, iJ, iK;

	if (pTrait == NULL || m_iCommanderRights <= 0 || countCommanderTacticsReady() == 0)
	{
		return false;
	}

	gDLL->getInterfaceIFace()->popupSetBodyString(pPopup, gDLL->getText("TXT_KEY_POPUP_COMMANDER_TACTIC", m_iCommanderRights));

	for (iI = 0; iI < pTrait->getNumCommanderTactics(); iI++)
	{
		TraitTypes eTactic = (TraitTypes)pTrait->getCommanderTactic(iI);

		if (isCommanderTacticReady(eTactic))
		{
			const CvTraitInfo& kTactic = GC.getTraitInfo(eTactic);
			int iPromotion = NO_PROMOTION;

			for (iJ = 0; iJ < kTactic.getNumFreePromotionSets() && iPromotion == NO_PROMOTION; iJ++)
			{
				for (iK = 0; iK < GC.getNumPromotionInfos() && iPromotion == NO_PROMOTION; iK++)
				{
					if (kTactic.isFreePromotionSetPromotion(iJ, iK))
					{
						iPromotion = iK;
					}
				}
			}

			gDLL->getInterfaceIFace()->popupAddGenericButton(pPopup, kTactic.getDescription(),
				((iPromotion != NO_PROMOTION) ? GC.getPromotionInfo((PromotionTypes)iPromotion).getButton() : NULL), eTactic,
				((iPromotion != NO_PROMOTION) ? WIDGET_PEDIA_JUMP_TO_PROMOTION : WIDGET_GENERAL), iPromotion, 1, true, POPUP_LAYOUT_STRETCH, DLL_FONT_LEFT_JUSTIFY);
		}
	}

	gDLL->getInterfaceIFace()->popupAddGenericButton(pPopup, gDLL->getText("TXT_KEY_POPUP_COMMANDER_LATER"), NULL, GC.getNumTraitInfos(), WIDGET_GENERAL);

	gDLL->getInterfaceIFace()->popupLaunch(pPopup, false, POPUPSTATE_IMMEDIATE);

	return true;
}


void CvPlayer::sendSpreadTactic(int iTactic) const
{
	if (iTactic >= 0 && iTactic < GC.getNumTraitInfos())
	{
		CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_SPREAD_TACTIC, getID(), iTactic, 0, 0);
	}
}


// A right for the trait of the tactic, for good. Called on every computer
void CvPlayer::spreadCommanderTactic(TraitTypes eTactic)
{
	CvWString szBuffer;

	if (m_iCommanderRights <= 0 || !isCommanderTacticReady(eTactic))
	{
		return;
	}

	m_iCommanderRights--;
	changeFreeTraitCount(eTactic, 1);

	szBuffer = gDLL->getText("TXT_KEY_MISC_COMMANDER_SPREAD", GC.getTraitInfo(eTactic).getTextKeyWide());
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_UNIT_TEXT"));

	checkCommanderRights();
}


// bFreePromotionExistingUnits of the FreePromotionSets: the units we have get the promotions when the trait is gained
void CvPlayer::applyTraitPromotionsToUnits(TraitTypes eTrait)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvUnit* pLoopUnit;
	int iLoop;
	int iSet, iI;

	for (iSet = 0; iSet < kTrait.getNumFreePromotionSets(); iSet++)
	{
		if (!kTrait.isFreePromotionSetExistingUnits(iSet))
		{
			continue;
		}

		for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
		{
			if (!kTrait.isFreePromotionSetUnit(iSet, pLoopUnit->getUnitType()))
			{
				continue;
			}

			for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
			{
				if (kTrait.isFreePromotionSetPromotion(iSet, iI))
				{
					pLoopUnit->setHasPromotion((PromotionTypes)iI, true);
				}
			}
		}
	}
}


// A trait of the player gives the promotion to this unit for good: StackPromotions do not take it away
bool CvPlayer::isTraitPromotion(const CvUnit* pUnit, PromotionTypes ePromotion) const
{
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isUnitFreePromotion(pUnit->getUnitType(), ePromotion))
		{
			return true;
		}

		if (kTrait.isFreePromotion(ePromotion) && pUnit->getUnitCombatType() != NO_UNITCOMBAT && kTrait.isFreePromotionUnitCombat(pUnit->getUnitCombatType()))
		{
			return true;
		}
	}

	return false;
}


// A StackPromotions set of the traits has this class as its source. bHeldOnly: only the sets with bStackHeldOnly, which take
// what a unit of the class has
bool CvPlayer::isStackSourceUnitClass(UnitClassTypes eUnitClass, bool bHeldOnly) const
{
	int iI, iJ, iK;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		for (iJ = 0; iJ < kTrait.getNumStackPromotionSets(); iJ++)
		{
			const StackPromotionSet& kSet = kTrait.getStackPromotionSet(iJ);

			for (iK = 0; (kSet.bStackHeldOnly || !bHeldOnly) && iK < (int)kSet.aiUnitClasses.size(); iK++)
			{
				if (kSet.aiUnitClasses[iK] == eUnitClass)
				{
					return true;
				}
			}
		}
	}

	return false;
}


// --- CvUnit

// A unit that does not fight and whose class is the source of a StackPromotions set of its owner: a great general, a commander
bool CvUnit::isStackPromotionSource() const
{
	return (!canFight() && GET_PLAYER(getOwnerINLINE()).isStackSourceUnitClass(getUnitClassType(), false));
}

// The unit has all the promotions of the FreePromotionSets of the tactic
bool CvUnit::isTacticLearned(TraitTypes eTactic) const
{
	const CvTraitInfo& kTactic = GC.getTraitInfo(eTactic);
	bool bFound = false;
	int iSet, iI;

	for (iSet = 0; iSet < kTactic.getNumFreePromotionSets(); iSet++)
	{
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (kTactic.isFreePromotionSetPromotion(iSet, iI))
			{
				if (!isHasPromotion((PromotionTypes)iI))
				{
					return false;
				}
				bFound = true;
			}
		}
	}

	return bFound;
}


// A promotion of this unit has changed: the units with it follow (bStackHeldOnly), and a commander may have learned a tactic
void CvUnit::doStackSourcePromotion(bool bNewValue)
{
	CvPlayer& kPlayer = GET_PLAYER(getOwnerINLINE());

	if (!GC.getGameINLINE().isFinalInitialized() || !kPlayer.isStackSourceUnitClass(getUnitClassType()))
	{
		return;
	}

	kPlayer.updateStackPromotions(plot());

	const CvTraitInfo* pTrait = kPlayer.getCommanderTrait();
	if (bNewValue && pTrait != NULL && pTrait->getCommanderUnitClass() == getUnitClassType())
	{
		kPlayer.checkCommanderRights();
	}
}


// An AI commander on its level-up: the first tactic that it can learn, in the order of TacticTraits
void CvUnit::takeTactic()
{
	const CvTraitInfo* pTrait = GET_PLAYER(getOwnerINLINE()).getCommanderTrait();
	int iI, iJ;

	if (pTrait == NULL)
	{
		return;
	}

	for (iI = 0; iI < pTrait->getNumCommanderTactics(); iI++)
	{
		for (iJ = 0; iJ < GC.getNumPromotionInfos(); iJ++)
		{
			const CvTraitInfo& kTactic = GC.getTraitInfo((TraitTypes)pTrait->getCommanderTactic(iI));

			if (kTactic.getNumFreePromotionSets() > 0 && kTactic.isFreePromotionSetPromotion(0, iJ) && canPromote((PromotionTypes)iJ, -1))
			{
				promote((PromotionTypes)iJ, -1);
				return;
			}
		}
	}
}


// iGain: the experience that this unit has just gained in a battle. A commander on the plot gets it too
void CvUnit::shareCommanderExperience(int iGain)
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pPlot = plot();

	if (iGain <= 0 || getDomainType() != DOMAIN_LAND || pPlot == NULL)
	{
		return;
	}

	const CvTraitInfo* pTrait = GET_PLAYER(getOwnerINLINE()).getCommanderTrait();
	if (pTrait == NULL)
	{
		return;
	}

	int iShare = iGain;
	if (pTrait->getCommanderMaxExperiencePerCombat() >= 0)
	{
		iShare = std::min(iShare, pTrait->getCommanderMaxExperiencePerCombat());
	}

	pUnitNode = pPlot->headUnitNode();
	while (pUnitNode != NULL && iShare > 0)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit != this && pLoopUnit->getOwnerINLINE() == getOwnerINLINE() && !pLoopUnit->isDelayedDeath()
			&& pLoopUnit->getUnitClassType() == pTrait->getCommanderUnitClass())
		{
			pLoopUnit->changeExperience(iShare);
			pLoopUnit->testPromotionReady();

			// The AI takes a tactic at once: AI_promote may see no value in one for a unit that does not fight
			if (!GET_PLAYER(getOwnerINLINE()).isHuman() && pLoopUnit->isPromotionReady())
			{
				pLoopUnit->takeTactic();
			}
			return;		// one commander
		}
	}
}
