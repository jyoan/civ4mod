// CvPlayerAITags.cpp (added by Trait Workshop)
//
// The other functions of CvPlayerAI added by Trait Workshop, moved out of CvPlayerAI.cpp: the AI values for the tags of
// the mod (the religions, the city sites near other cities, the hidden and the stationed unit attitudes, the likes and
// dislikes of the leaders, the stacked bonuses, the events).
//
// At the end: a part of AI_foundValue.

#include "CvGameCoreDLL.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvMap.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvDLLFAStarIFaceBase.h"
#include "FAStarNode.h"
#include "CvEventReporter.h"
#include "CvUnitAI.h"

// The value for the AI of one more religion in one of its cities by the traits that give something for each religion in
// a city (added by Trait Workshop): HappinessPerReligion, CommercePerReligion, CommercePercentPerReligion, ExperiencePerReligion,
// GreatPeopleRatePerReligion, HealthPerReligion, YieldPerReligion, YieldPercentPerReligion. Rough weights: 100 for 1 commerce or 5% of commerce.
// 0 without such traits. Used for missionaries (AI_missionaryValue, CvCityAI::AI_bestSpreadUnit)
int CvPlayerAI::AI_religionCountValue() const
{
	int iValue = 0;
	int iI;

	iValue += 200 * getHappinessPerReligion();
	iValue += 100 * getHealthPerReligion();
	iValue += 50 * getExperiencePerReligion();
	iValue += 10 * getGreatPeopleRatePerReligion();

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iValue += 150 * getYieldPerReligion((YieldTypes)iI);
		iValue += 30 * getYieldPercentPerReligion((YieldTypes)iI);
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		iValue += getCommercePerReligion((CommerceTypes)iI) * AI_commerceWeight((CommerceTypes)iI);
		iValue += (20 * getCommercePercentPerReligion((CommerceTypes)iI) * AI_commerceWeight((CommerceTypes)iI)) / 100;
	}

	return std::max(0, iValue);
}

// NearbyCityCommerce of the CityEffects of the traits (added by Trait Workshop): the found value of the commerce a new city at
// (iX, iY) would give and get with the other cities of the player within the range of each item
// (CvPlayer::getNearbyCityCommerce). The new city gets it for each nearby city if it would meet the CityCondition of the
// item (CvCity::isNewCityConditionMet), and each nearby city that meets it gets it for the new city.
// 400 per commerce point, weighted by AI_commerceWeight like the other commerce of the AI
int CvPlayerAI::AI_nearbyCityFoundValue(int iX, int iY) const
{
	CvPlot* pPlot = GC.getMapINLINE().plotINLINE(iX, iY);
	CvCity* pLoopCity;
	bool bNewCityMeets;
	int iValue = 0;
	int iCount;
	int iMeetCount;
	int iCommerce;
	int iLoop;
	int iI, iJ, iK;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (!kTrait.isAnyNearbyCityCommerce())
		{
			continue;
		}

		for (iJ = 0; iJ < kTrait.getNumCityEffects(); iJ++)
		{
			const CityEffect& kEffect = kTrait.getCityEffect(iJ);

			if (!kEffect.isNearbyCityCommerce())
			{
				continue;
			}

			iCount = 0;
			iMeetCount = 0;
			for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
			{
				if (plotDistance(iX, iY, pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE()) <= kEffect.iNearbyCityRange)
				{
					iCount++;
					if (pLoopCity->isCityConditionMet(kEffect.kCondition))
					{
						iMeetCount++;
					}
				}
			}

			if (iCount == 0)
			{
				continue;
			}

			iCommerce = 0;
			for (iK = 0; iK < NUM_COMMERCE_TYPES; iK++)
			{
				iCommerce += kEffect.getNearbyCityCommerce(iK) * AI_commerceWeight((CommerceTypes)iK);
			}

			bNewCityMeets = CvCity::isNewCityConditionMet(kEffect.kCondition, pPlot, getID());

			// x4: the commerce lasts for the whole game and makes up for the tiles shared with the nearby cities, which the
			// found value does not count
			iValue += 4 * iCommerce * ((bNewCityMeets ? iCount : 0) + iMeetCount);
		}
	}

	return std::max(0, iValue);
}

// bFreshWater and bAddsFreshWater of the CityEffects of the traits (added by Trait Workshop): a city founded on pPlot would have fresh
// water of its own, so the AI need not look for a river. The first city is the capital
bool CvPlayerAI::AI_isNewCityFreshWater(const CvPlot* pPlot) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iI, iJ;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		for (iJ = 0; iJ < kTrait.getNumCityEffects(); iJ++)
		{
			const CityEffect& kEffect = kTrait.getCityEffect(iJ);

			if (kEffect.bFreshWater || kEffect.bAddsFreshWater)
			{
				CityCondition kCondition = kEffect.kCondition;
				if (getNumCities() == 0)
				{
					kCondition.bCapital = false;
				}

				if (CvCity::isNewCityConditionMet(kCondition, pPlot, getID()))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// iDenounceAttitudeChange of the traits (added by Trait Workshop): for each player of another team with the tag that the team of
// ePlayer declared the current war on (CvTeam::isWarDeclaredOn), while that war lasts. Not for the players of that team
// (they have the memory of the declaration) nor of the team of ePlayer, and only if this team has met that team
int CvPlayerAI::AI_getDenounceAttitude(PlayerTypes ePlayer) const
{
	TeamTypes eTeam = GET_PLAYER(ePlayer).getTeam();
	int iAttitude = 0;
	int iI;

	if (eTeam == getTeam())
	{
		return 0;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kVictim = GET_PLAYER((PlayerTypes)iI);
		if (!kVictim.isAlive() || kVictim.getTeam() == getTeam() || kVictim.getTeam() == eTeam)
		{
			continue;
		}

		if (GET_TEAM(eTeam).isAtWar(kVictim.getTeam()) && GET_TEAM(eTeam).isWarDeclaredOn(kVictim.getTeam()) && GET_TEAM(getTeam()).isHasMet(kVictim.getTeam()))
		{
			iAttitude += kVictim.getDenounceAttitudeChange();
		}
	}

	return iAttitude;
}

// DislikedCivics, DislikedReligions and BonusPreferences of the leader (added by Trait Workshop): the attitude for one item of a
// list toward ePlayer. A civic (or one that replaces it) or a state religion this player has itself is no reason to dislike
// ePlayer. A bonus counts when a city of ePlayer has it, as in FFH2 (AI_getBadBonusAttitude)
int CvPlayerAI::AI_getPreferenceAttitude(PlayerTypes ePlayer, LeaderPreferenceTypes eList, int iIndex) const
{
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(getPersonalityType());
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	int iType = kLeader.getPreferenceType(eList, iIndex);
	bool bHas = false;

	switch (eList)
	{
	case LEADER_PREFERENCE_CIVIC:
		bHas = (kPlayer.isCivicOrReplacing((CivicTypes)iType) && !isCivicOrReplacing((CivicTypes)iType));
		break;
	case LEADER_PREFERENCE_RELIGION:
		bHas = (kPlayer.getStateReligion() == iType && getStateReligion() != iType);
		break;
	case LEADER_PREFERENCE_BONUS:
		bHas = kPlayer.hasBonus((BonusTypes)iType);
		break;
	}

	return bHas ? kLeader.getPreferenceAttitude(eList, iIndex) : 0;
}

// The sum of all the items
int CvPlayerAI::AI_getPreferenceAttitude(PlayerTypes ePlayer) const
{
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(getPersonalityType());
	int iAttitude = 0;
	int iI, iJ;

	for (iI = 0; iI < NUM_LEADER_PREFERENCE_TYPES; iI++)
	{
		for (iJ = 0; iJ < kLeader.getNumPreferences(iI); iJ++)
		{
			iAttitude += AI_getPreferenceAttitude(ePlayer, (LeaderPreferenceTypes)iI, iJ);
		}
	}

	return iAttitude;
}

// iValuePercent of the same lists: the value iValue of a civic, a religion or a bonus for this AI player. A value under 0 goes
// down with a percent under 100 too. A human player (the automated workers and cities) has no likes and dislikes
int CvPlayerAI::AI_preferenceValue(LeaderPreferenceTypes eList, int iType, int iValue) const
{
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(getPersonalityType());
	int iPercent;

	if (isHuman() || kLeader.getNumPreferences(eList) == 0)
	{
		return iValue;
	}

	iPercent = kLeader.getPreferenceValuePercent(eList, iType);
	if (eList == LEADER_PREFERENCE_CIVIC)
	{
		// A civic that replaces a disliked one is disliked as well
		while (iPercent == 100 && GC.getCivicInfo((CivicTypes)iType).getReplacedCivic() != NO_CIVIC)
		{
			iType = GC.getCivicInfo((CivicTypes)iType).getReplacedCivic();
			iPercent = kLeader.getPreferenceValuePercent(eList, iType);
		}
	}

	return iValue + (abs(iValue) * (iPercent - 100)) / 100;
}

// GAMEOPTION_PICK_RELIGION: the AI founds a religion the leader dislikes only when there is no other left
void CvPlayerAI::AI_removeDislikedReligions(std::vector<ReligionTypes>& aeReligions) const
{
	std::vector<ReligionTypes> aeLiked;
	int iI;

	for (iI = 0; iI < (int)aeReligions.size(); iI++)
	{
		if (AI_preferenceValue(LEADER_PREFERENCE_RELIGION, aeReligions[iI], 100) >= 100)
		{
			aeLiked.push_back(aeReligions[iI]);
		}
	}

	if (!aeLiked.empty())
	{
		aeReligions = aeLiked;
	}
}

// iStationedAttitudeChange of the units of ePlayer on the city plots of this player (added by Trait Workshop): an envoy staying in
// our cities. Invisible units count too
int CvPlayerAI::AI_getStationedUnitAttitude(PlayerTypes ePlayer) const
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvCity* pLoopCity;
	int iAttitude = 0;
	int iLoop;

	if (ePlayer == getID())
	{
		return 0;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pUnitNode = pLoopCity->plot()->headUnitNode();
		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopCity->plot()->nextUnitNode(pUnitNode);
			if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == ePlayer)
			{
				iAttitude += pLoopUnit->getUnitInfo().getStationedAttitudeChange();
			}
		}
	}

	return iAttitude;
}

// added by Trait Workshop: one of the parts of AI_getAttitudeVal that the BtS diplomacy tooltip does not show. Moved from
// AI_getAttitudeVal without changing the values. Shown by CvGameTextMgr::getAttitudeString (bRevealHiddenAttitude)
int CvPlayerAI::AI_getHiddenAttitude(PlayerTypes ePlayer, HiddenAttitudeTypes eType) const
{
	int iRankDifference;

	switch (eType)
	{
	case HIDDEN_ATTITUDE_PERSONALITY:
		return GC.getLeaderHeadInfo(getPersonalityType()).getBaseAttitude();

	case HIDDEN_ATTITUDE_HANDICAP:
		return GC.getHandicapInfo(GET_PLAYER(ePlayer).getHandicapType()).getAttitudeChange();

	case HIDDEN_ATTITUDE_PEACE_WEIGHT:
		if (!(GET_PLAYER(ePlayer).isHuman()))
		{
			return (4 - abs(AI_getPeaceWeight() - GET_PLAYER(ePlayer).AI_getPeaceWeight()));
		}
		return 0;

	case HIDDEN_ATTITUDE_WARMONGER_RESPECT:
		if (!(GET_PLAYER(ePlayer).isHuman()))
		{
			return std::min(GC.getLeaderHeadInfo(getPersonalityType()).getWarmongerRespect(), GC.getLeaderHeadInfo(GET_PLAYER(ePlayer).getPersonalityType()).getWarmongerRespect());
		}
		return 0;

	case HIDDEN_ATTITUDE_TEAM_SIZE:
		return -std::max(0, (GET_TEAM(GET_PLAYER(ePlayer).getTeam()).getNumMembers() - GET_TEAM(getTeam()).getNumMembers()));

	case HIDDEN_ATTITUDE_RANK_DIFFERENCE:
		iRankDifference = (GC.getGameINLINE().getPlayerRank(getID()) - GC.getGameINLINE().getPlayerRank(ePlayer));

		if (iRankDifference > 0)
		{
			return ((GC.getLeaderHeadInfo(getPersonalityType()).getWorseRankDifferenceAttitudeChange() * iRankDifference) / (GC.getGameINLINE().countCivPlayersEverAlive() + 1));
		}
		return ((GC.getLeaderHeadInfo(getPersonalityType()).getBetterRankDifferenceAttitudeChange() * -(iRankDifference)) / (GC.getGameINLINE().countCivPlayersEverAlive() + 1));

	case HIDDEN_ATTITUDE_LOWER_RANKS:
		if ((GC.getGameINLINE().getPlayerRank(getID()) >= (GC.getGameINLINE().countCivPlayersEverAlive() / 2)) &&
			  (GC.getGameINLINE().getPlayerRank(ePlayer) >= (GC.getGameINLINE().countCivPlayersEverAlive() / 2)))
		{
			return 1;
		}
		return 0;

	case HIDDEN_ATTITUDE_LOST_WAR:
		if (GET_TEAM(GET_PLAYER(ePlayer).getTeam()).AI_getWarSuccess(getTeam()) > GET_TEAM(getTeam()).AI_getWarSuccess(GET_PLAYER(ePlayer).getTeam()))
		{
			return GC.getLeaderHeadInfo(getPersonalityType()).getLostWarAttitudeChange();
		}
		return 0;

	default:
		FAssertMsg(false, "unknown HiddenAttitudeTypes");
		break;
	}

	return 0;
}

// The copies of a bonus after the first that count with iBonusStackLimit iLimit (-1: all of them; added by Trait Workshop)
static int getStackedBonusCopies(int iCopies, int iLimit)
{
	if (iLimit > 0)
	{
		iCopies = std::min(iCopies, iLimit);
	}

	return std::max(0, iCopies - 1);
}

// The part of iDelta happiness (health) that matters to a city with iSpare (happyLevel - unhappyLevel, or goodHealth -
// badHealth, with room to grow by one): a gain only up to what is missing, a loss (negative) only beyond the spare ones
static int getNeededBonusPoints(int iDelta, int iSpare)
{
	if (iDelta > 0)
	{
		return std::min(iDelta, std::max(0, -iSpare));
	}

	return -std::max(0, -iDelta - std::max(0, iSpare));
}

// iBonusStackLimit of the traits (added by Trait Workshop): the points of happiness and health that matter when the cities get
// (iChange 1) or lose (iChange -1) a further copy of eBonus, summed over the cities. Only the copies after the first count
// here (AI_bonusVal values the first one as in BtS), up to the limit, and only where a city misses happiness or health.
// 0 without the trait
int CvPlayerAI::AI_bonusStackPoints(BonusTypes eBonus, int iChange) const
{
	CvCity* pLoopCity;
	int iLimit = getBonusStackLimit();
	int iPoints = 0;
	int iCopies;
	int iCounted;
	int iLoop;

	if (iLimit == 0 || GC.getBonusInfo(eBonus).isModifierPerBonus())
	{
		return 0;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		iCopies = pLoopCity->getNumBonuses(eBonus);
		if (iCopies <= 0)
		{
			continue;
		}

		iCounted = getStackedBonusCopies(iCopies + iChange, iLimit) - getStackedBonusCopies(iCopies, iLimit);
		if (iCounted != 0)
		{
			iPoints += getNeededBonusPoints(iCounted * pLoopCity->getBonusHappiness(eBonus), pLoopCity->happyLevel() - pLoopCity->unhappyLevel(1));
			iPoints += getNeededBonusPoints(iCounted * pLoopCity->getBonusHealth(eBonus), pLoopCity->goodHealth() - pLoopCity->badHealth(false, 1));
		}
	}

	// A gain counts positive and a loss negative: what matters in the direction of iChange
	return std::max(0, iPoints * iChange);
}

// Whether the cities miss that copy enough to act on it (added by Trait Workshop): a point for a quarter of the cities, so any
// point with up to 4 cities
bool CvPlayerAI::AI_isBonusStackNeeded(BonusTypes eBonus, int iChange) const
{
	return (AI_bonusStackPoints(eBonus, iChange) * 4 >= std::max(1, getNumCities()));
}

// Whether another copy of eBonus is worth receiving (iBonusStackLimit of the traits, added by Trait Workshop): for a human when
// it would count, for the AI when its cities miss the happiness or health
bool CvPlayerAI::AI_isBonusStackWanted(BonusTypes eBonus) const
{
	CvCity* pLoopCity;
	int iLimit = getBonusStackLimit();
	int iLoop;

	if (!isHuman())
	{
		return (AI_bonusStackPoints(eBonus, 1) > 0);
	}

	if (iLimit == 0 || GC.getBonusInfo(eBonus).isModifierPerBonus() || (iLimit > 0 && getNumAvailableBonuses(eBonus) >= iLimit))
	{
		return false;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->getBonusHappiness(eBonus) != 0 || pLoopCity->getBonusHealth(eBonus) != 0)
		{
			return true;
		}
	}

	return false;
}

// iBonusStackLimit of the traits (added by Trait Workshop): whether the cities miss a copy this player exports in a deal that
// gives no resource back. For the cancel check of AI_doDiplo with a human: BtS only weighs what the human gets
bool CvPlayerAI::AI_isBonusStackExportMissed(const CLinkList<TradeData>* pOurList, const CLinkList<TradeData>* pTheirList) const
{
	CLLNode<TradeData>* pNode;

	for (pNode = pTheirList->head(); pNode; pNode = pTheirList->next(pNode))
	{
		if (pNode->m_data.m_eItemType == TRADE_RESOURCES)
		{
			return false;
		}
	}

	for (pNode = pOurList->head(); pNode; pNode = pOurList->next(pNode))
	{
		if (pNode->m_data.m_eItemType == TRADE_RESOURCES && AI_isBonusStackNeeded((BonusTypes)pNode->m_data.m_iData, 1))
		{
			return true;
		}
	}

	return false;
}

// AI_chooseEvent with the value of the choice (added by Trait Workshop): bIgnoreEvents of the traits, see CvPlayer::trigger
EventTypes CvPlayerAI::AI_chooseEventAndValue(int iTriggeredId, int& iBestValue) const
{
	iBestValue = -MAX_INT;

	EventTriggeredData* pTriggeredData = getEventTriggered(iTriggeredId);
	if (NULL == pTriggeredData)
	{
		return NO_EVENT;
	}

	CvEventTriggerInfo& kTrigger = GC.getEventTriggerInfo(pTriggeredData->m_eTrigger);

	EventTypes eBestEvent = NO_EVENT;

	for (int i = 0; i < kTrigger.getNumEvents(); i++)
	{
		int iValue = -MAX_INT;
		if (kTrigger.getEvent(i) != NO_EVENT)
		{
			CvEventInfo& kEvent = GC.getEventInfo((EventTypes)kTrigger.getEvent(i));
			if (canDoEvent((EventTypes)kTrigger.getEvent(i), *pTriggeredData))
			{
				iValue = AI_eventValue((EventTypes)kTrigger.getEvent(i), *pTriggeredData);
			}
		}

		if (iValue > iBestValue)
		{
			iBestValue = iValue;
			eBestEvent = (EventTypes)kTrigger.getEvent(i);
		}
	}

	return eBestEvent;
}

// AI_bestPlotEspionage: the missions of Trait Workshop with extra data in the city of the spy (pCity): kill or kidnap a
// settled great person (the specialist), force any civic (bSwitchAnyCivic) or religion (bSwitchAnyReligion;
// GC.getNumReligionInfos() for bSwitchNoReligion). Changes the best mission found so far like the loops of BtS there.
// AI_espionageVal returns 0 for the data the mission cannot take
void CvPlayerAI::AI_bestPlotEspionageMissionData(CvPlot* pSpyPlot, CvCity* pCity, int& iBestValue, int& iBestSaveValue, EspionageMissionTypes& eBestMission, PlayerTypes& eTargetPlayer, CvPlot*& pPlot, int& iData) const
{
	for (int iMission = 0; iMission < GC.getNumEspionageMissionInfos(); ++iMission)
	{
		CvEspionageMissionInfo& kMissionInfo = GC.getEspionageMissionInfo((EspionageMissionTypes)iMission);
		int iNumData = 0;

		if (kMissionInfo.isKillGreatPerson() || kMissionInfo.isKidnapGreatPerson())
		{
			iNumData = GC.getNumSpecialistInfos();
		}
		else if (kMissionInfo.isSwitchAnyCivic())
		{
			iNumData = GC.getNumCivicInfos();
		}
		else if (kMissionInfo.isSwitchAnyReligion() || kMissionInfo.isSwitchNoReligion())
		{
			iNumData = GC.getNumReligionInfos() + 1;
		}

		for (int iMissionData = 0; iMissionData < iNumData; iMissionData++)
		{
			if ((kMissionInfo.isKillGreatPerson() || kMissionInfo.isKidnapGreatPerson()) && pCity->getAddedFreeSpecialistCount((SpecialistTypes)iMissionData) <= 0)
			{
				continue;
			}

			int iValue = AI_espionageVal(pSpyPlot->getOwnerINLINE(), (EspionageMissionTypes)iMission, pSpyPlot, iMissionData);

			if (iValue == 0 && (kMissionInfo.isKillGreatPerson() || kMissionInfo.isKidnapGreatPerson()))
			{
				iBestSaveValue = std::max(iBestSaveValue, AI_espionageVal(pSpyPlot->getOwnerINLINE(), (EspionageMissionTypes)iMission, pSpyPlot, iMissionData, true));
			}

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestMission = (EspionageMissionTypes)iMission;
				eTargetPlayer = pSpyPlot->getOwnerINLINE();
				pPlot = pSpyPlot;
				iData = iMissionData;
			}
		}
	}
}

// AI_espionageVal: bKillGreatPerson and bKidnapGreatPerson. The target loses what the settled great person gives each
// turn for good (250 for each point; food and production count double, great people points half). Kidnapping also
// gives us the great person: the same again, and as much as our next great person costs
int CvPlayerAI::AI_greatPersonMissionValue(EspionageMissionTypes eMission, CvPlot* pPlot, int iData) const
{
	int iValue = 0;

	if (GC.getEspionageMissionInfo(eMission).isKillGreatPerson() || GC.getEspionageMissionInfo(eMission).isKidnapGreatPerson())
	{
		if (NULL != pPlot)
		{
			SpecialistTypes eSpecialist = getSpyGreatPersonTarget(pPlot->getPlotCity(), iData);
			if (NO_SPECIALIST != eSpecialist)
			{
				CvSpecialistInfo& kSpecialist = GC.getSpecialistInfo(eSpecialist);
				int iPoints = kSpecialist.getGreatPeopleRateChange() / 2;
				int iI;
				for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
				{
					iPoints += kSpecialist.getYieldChange(iI) * ((iI == YIELD_COMMERCE) ? 1 : 2);
				}
				for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
				{
					iPoints += kSpecialist.getCommerceChange(iI);
				}
				iValue += 250 * std::max(1, iPoints);

				if (GC.getEspionageMissionInfo(eMission).isKidnapGreatPerson())
				{
					iValue += 250 * std::max(1, iPoints) + greatPeopleThreshold(false);
				}
			}
		}
	}

	return iValue;
}

// AI_espionageVal: bSwitchAnyCivic. Only a civic worse for the target than the one it runs in the option, valued as the
// price the target asks in trade (AI_civicTradeVal)
int CvPlayerAI::AI_switchAnyCivicValue(PlayerTypes eTargetPlayer, int iData) const
{
	int iValue = 0;

	CivicTypes eCivic = (CivicTypes)iData;
	CivicTypes eCurrentCivic = GET_PLAYER(eTargetPlayer).getCivics((CivicOptionTypes)GC.getCivicInfo(eCivic).getCivicOptionType());
	if (eCurrentCivic != NO_CIVIC)
	{
		int iLoss = GET_PLAYER(eTargetPlayer).AI_civicValue(eCurrentCivic) - GET_PLAYER(eTargetPlayer).AI_civicValue(eCivic);
		if (iLoss > 0)
		{
			iValue += 2 * GET_PLAYER(eTargetPlayer).getTotalPopulation() + 2 * iLoss;
		}
	}

	return iValue;
}

// AI_espionageVal: bSwitchAnyReligion and bSwitchNoReligion (GC.getNumReligionInfos() abolishes the state religion).
// The religion value the target loses (AI_religionValue). Our own state religion is worth more for the attitude; taking
// away our own state religion is not done
int CvPlayerAI::AI_switchAnyReligionValue(PlayerTypes eTargetPlayer, int iData) const
{
	int iValue = 0;

	ReligionTypes eCurrentReligion = GET_PLAYER(eTargetPlayer).getStateReligion();
	if (eCurrentReligion != NO_RELIGION && eCurrentReligion != getStateReligion())
	{
		int iLoss = GET_PLAYER(eTargetPlayer).AI_religionValue(eCurrentReligion);
		if (iData >= 0 && iData < GC.getNumReligionInfos())
		{
			iLoss -= GET_PLAYER(eTargetPlayer).AI_religionValue((ReligionTypes)iData);
			if (iData == getStateReligion())
			{
				iLoss += 2 * GET_PLAYER(eTargetPlayer).getTotalPopulation();
			}
		}
		if (iLoss > 0)
		{
			iValue += 3 * GET_PLAYER(eTargetPlayer).getTotalPopulation() + iLoss;
		}
	}

	return iValue;
}

// CityFoundedTerrains of the traits (added by Trait Workshop), for AI_foundValue: how the yield of pPlot changes when this player
// founds a city on pCityPlot
int CvPlayerAI::AI_foundedTerrainYieldChange(const CvPlot* pCityPlot, const CvPlot* pPlot, YieldTypes eYield) const
{
	TerrainTypes eTerrain = getFoundedTerrain(pCityPlot, pPlot);
	int iHillsChange;

	if (eTerrain == NO_TERRAIN || pPlot->getTerrainType() == NO_TERRAIN)
	{
		return 0;
	}

	iHillsChange = (pPlot->isHills() ? GC.getYieldInfo(eYield).getHillsChange() : 0);

	return (std::max(0, GC.getTerrainInfo(eTerrain).getYield(eYield) + iHillsChange) - std::max(0, GC.getTerrainInfo(pPlot->getTerrainType()).getYield(eYield) + iHillsChange));
}

// TimeZones of the traits (added by Trait Workshop): a zone without a city of ours
int CvPlayerAI::AI_traitFoundValue(CvPlot* pPlot, int iX, bool bStartingLoc) const
{
	int iValue = 0;

	if (!bStartingLoc)
	{
		iValue += AI_timeZoneValue(iX);
	}

	// LongAqueduct of the traits (added by Trait Workshop): the longer the aqueduct, the better. Not for the starting plots, as
	// nothing is revealed then
	if (!bStartingLoc && getLongAqueductRange() > 0)
	{
		CvPlot* pAqueductSource = pPlot->getLongAqueductSource(getID(), getTeam());
		if (pAqueductSource != NULL)
		{
			iValue += stepDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pAqueductSource->getX_INLINE(), pAqueductSource->getY_INLINE()) * 30;
		}
	}

	return iValue;
}


// StackPromotions of the traits (added by Trait Workshop): at the start of the turn of an AI, before its units move
void CvPlayerAI::AI_joinEscorts()
{
	CvUnit* pLoopUnit;
	int iLoop;

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		static_cast<CvUnitAI*>(pLoopUnit)->AI_joinArmy();
	}
}


// StackPromotions of the traits (added by Trait Workshop): at the end of the turn of an AI, when all its units have moved
void CvPlayerAI::AI_moveEscorts()
{
	CvUnit* pLoopUnit;
	int iLoop;

	if (isHuman())
	{
		return;
	}

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		static_cast<CvUnitAI*>(pLoopUnit)->AI_followArmy();
	}
}
