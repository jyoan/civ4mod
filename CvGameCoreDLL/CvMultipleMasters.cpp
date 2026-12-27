// CvMultipleMasters.cpp (added by Trait Workshop)
//
// MultipleMasters of the traits: a team can be the vassal of several teams at once. CvTeam::m_abVassal of BtS already keeps the
// vassal state for each master; what BtS allows only once is the agreement (CvPlayer::canTradeItem).
//
// The wars: the vassal joins the wars of each master, but stays out of the wars between them, and out of the wars with the other
// vassals of its masters (isVassalNeutral). A war of one master does not reach the others through the vassal
// (spreadWarToVassals), but a war that begins with the vassal itself calls all of them, as in BtS. The vassal is at peace again when
// no master is at war with that team any more, also when it leaves the master whose war it was (leaveMasterWars).
//
// What it gives: happiness and health in every city for each master, and in the capital a part of the commerce that the masters get
// from their foreign trade routes.
// CapitalBuildingEffects of the traits: each building of a class in the other cities gives the capital free specialists, happiness,
// health.
//
// Without such a trait nothing here changes the rules of BtS.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvInfos.h"
#include "CvUnitAI.h"
#include "CvCityAI.h"
#include "FProfiler.h"
#include <algorithm>
#include <functional>

// True while a vassal is drawn into the war of its master, so that the war does not go on to its other masters
static bool s_bVassalWarJoin = false;

bool CvTeam::isMultipleMasters() const
{
	return hasPlayerTraitFlag(&CvTraitInfo::isMultipleMasters);
}

int CvTeam::getNumMasters() const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && isVassal((TeamTypes)iI) && GET_TEAM((TeamTypes)iI).isAlive())
		{
			iCount++;
		}
	}

	return iCount;
}

// The most masters at once: -1 for no limit, 1 as in BtS without the trait
int CvTeam::getMaxMasters() const
{
	int iMax = 1;
	uint iJ;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == getID())
		{
			const std::vector<TraitTypes>& aeTraits = kLoopPlayer.getHeldTraits();
			for (iJ = 0; iJ < aeTraits.size(); iJ++)
			{
				const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iJ]);
				if (kTrait.isMultipleMasters())
				{
					if (kTrait.getMaxMasters() < 0)
					{
						return -1;
					}
					iMax = std::max(iMax, kTrait.getMaxMasters());
				}
			}
		}
	}

	return iMax;
}

// For the agreement (TRADE_VASSAL): this team has no master, or can have one more. Not after a capitulation
bool CvTeam::canTakeMaster(TeamTypes eMaster) const
{
	int iMax;

	if (!isAVassal())
	{
		return true;
	}

	if (!isMultipleMasters() || isCapitulated() || isVassal(eMaster))
	{
		return false;
	}

	iMax = getMaxMasters();

	return (iMax < 0 || getNumMasters() < iMax);
}

// MultipleMasters/TechType: this team can become a vassal by its own technology, also when the master has no Feudalism
bool CvTeam::isVassalByOwnTech() const
{
	uint iJ;
	int iI;

	if (GC.getGameINLINE().isOption(GAMEOPTION_NO_VASSAL_STATES) || GC.getGameINLINE().isNoNewVassals())
	{
		return false;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == getID())
		{
			const std::vector<TraitTypes>& aeTraits = kLoopPlayer.getHeldTraits();
			for (iJ = 0; iJ < aeTraits.size(); iJ++)
			{
				int iTech = GC.getTraitInfo(aeTraits[iJ]).getMastersTech();
				if (iTech != NO_TECH && isHasTech((TechTypes)iTech))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// eTeam is one of our masters or another vassal of one of them, so this team takes no side in a war with it. Never for a team
// without the trait (a second master stays when the trait is lost)
bool CvTeam::isVassalNeutral(TeamTypes eTeam) const
{
	int iI;

	if (eTeam == NO_TEAM || eTeam == getID() || (!isMultipleMasters() && getNumMasters() <= 1))
	{
		return false;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && isVassal((TeamTypes)iI) && GET_TEAM((TeamTypes)iI).isAlive())
		{
			if (iI == eTeam || GET_TEAM(eTeam).isVassal((TeamTypes)iI))
			{
				return true;
			}
		}
	}

	return false;
}

static bool isNeutralPair(TeamTypes eTeam1, TeamTypes eTeam2)
{
	return (GET_TEAM(eTeam1).isVassalNeutral(eTeam2) || GET_TEAM(eTeam2).isVassalNeutral(eTeam1));
}

// A master of this team is at war with eEnemy
bool CvTeam::isMasterAtWar(TeamTypes eEnemy) const
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && iI != eEnemy && isVassal((TeamTypes)iI) && GET_TEAM((TeamTypes)iI).isAlive() && GET_TEAM((TeamTypes)iI).isAtWar(eEnemy))
		{
			return true;
		}
	}

	return false;
}

// For a new vassal agreement: this team could join the war of its new master against eEnemy. BtS lets no vassal change war and peace, as
// it could not have a second master
bool CvTeam::canJoinMasterWar(TeamTypes eEnemy) const
{
	if (isAVassal() && isMultipleMasters())
	{
		return (isVassalNeutral(eEnemy) || canChangeWarPeace(eEnemy, false, true));
	}

	return canChangeWarPeace(eEnemy);
}

// This team is drawn into a war as a vassal, or attacks a vassal of its enemy: the war does not go on from the vassal to its masters.
// With one master, as in BtS, that master is in the war already
void CvTeam::declareWarOfMaster(TeamTypes eTeam, bool bNewDiplo, WarPlanTypes eWarPlan)
{
	bool bWasVassalWarJoin = s_bVassalWarJoin;

	s_bVassalWarJoin = true;
	declareWar(eTeam, bNewDiplo, eWarPlan);
	s_bVassalWarJoin = bWasVassalWarJoin;
}

// CvTeam::declareWar: this team is at war with eTeam now, and eLoopTeam joins it as the vassal or the master of one of them. As the two
// conditions of BtS, without the neutral vassals and without the other masters of a vassal that only follows its master
void CvTeam::spreadWarToVassals(TeamTypes eLoopTeam, TeamTypes eTeam, bool bNewDiplo)
{
	CvTeam& kLoopTeam = GET_TEAM(eLoopTeam);

	if (kLoopTeam.isVassal(eTeam))
	{
		if (!isNeutralPair(getID(), eLoopTeam))
		{
			declareWarOfMaster(eLoopTeam, bNewDiplo, AI_getWarPlan(eTeam));
		}
	}
	else if (GET_TEAM(eTeam).isVassal(eLoopTeam))
	{
		if (!s_bVassalWarJoin && !isNeutralPair(getID(), eLoopTeam))
		{
			declareWar(eLoopTeam, bNewDiplo, AI_getWarPlan(eTeam));
		}
	}
	else if (kLoopTeam.isVassal(getID()))
	{
		if (!isNeutralPair(eLoopTeam, eTeam))
		{
			kLoopTeam.declareWarOfMaster(eTeam, bNewDiplo, WARPLAN_DOGPILE);
		}
	}
	else if (isVassal(eLoopTeam))
	{
		if (!s_bVassalWarJoin && !isNeutralPair(eLoopTeam, eTeam))
		{
			kLoopTeam.declareWar(eTeam, bNewDiplo, WARPLAN_DOGPILE);
		}
	}
}

// CvTeam::makePeace: this team and eTeam made peace, and eLoopTeam follows as the vassal of one of them. As in BtS, but not while
// another master is still at war
void CvTeam::spreadPeaceToVassals(TeamTypes eLoopTeam, TeamTypes eTeam, bool bBumpUnits)
{
	CvTeam& kLoopTeam = GET_TEAM(eLoopTeam);

	if (kLoopTeam.isVassal(eTeam))
	{
		if (!kLoopTeam.isMasterAtWar(getID()))
		{
			kLoopTeam.makePeace(getID(), bBumpUnits);
		}
	}
	else if (kLoopTeam.isVassal(getID()))
	{
		if (!kLoopTeam.isMasterAtWar(eTeam))
		{
			kLoopTeam.makePeace(eTeam, bBumpUnits);
		}
	}
}

// CvTeam::setVassal: the wars of this team and of its new master eMaster, for the team eLoopTeam. As in BtS, but this team takes no side
// between its masters, a new master does not join the wars of the others, and a vassal of the new master is no enemy any more
void CvTeam::shareWarWithMaster(TeamTypes eLoopTeam, TeamTypes eMaster, bool bCapitulated)
{
	CvTeam& kMaster = GET_TEAM(eMaster);
	CvTeam& kLoopTeam = GET_TEAM(eLoopTeam);

	// The side that declared the war is copied from the team whose war is joined (added by Trait Workshop)
	if (kMaster.isAtWar(eLoopTeam))
	{
		if (!isAtWar(eLoopTeam) && !isNeutralPair(getID(), eLoopTeam))
		{
			declareWarOfMaster(eLoopTeam, false, WARPLAN_DOGPILE);
			setWarDeclaration(eLoopTeam, kMaster.isWarDeclaredOn(eLoopTeam), kLoopTeam.isWarDeclaredOn(eMaster));
		}
	}
	else if (isAtWar(eLoopTeam))
	{
		if (bCapitulated || isNeutralPair(getID(), eLoopTeam))
		{
			makePeace(eLoopTeam);
		}
		else if (!isMasterAtWar(eLoopTeam))
		{
			kMaster.declareWar(eLoopTeam, false, WARPLAN_DOGPILE);
			kMaster.setWarDeclaration(eLoopTeam, isWarDeclaredOn(eLoopTeam), kLoopTeam.isWarDeclaredOn(getID()));
		}
	}
}

// CvTeam::setVassal, after a master is gone: a team that still has a master makes peace with the enemies that no master is at war with.
// A vassal can make no peace of its own, so that war would never end
void CvTeam::leaveMasterWars()
{
	int iI;

	if (!isAlive() || !isAVassal())
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && GET_TEAM((TeamTypes)iI).isAlive() && isAtWar((TeamTypes)iI) && !isMasterAtWar((TeamTypes)iI))
		{
			makePeace((TeamTypes)iI);
		}
	}
}

// CvTeamAI::AI_surrenderTrade: an AI with the trait that is asked for one more vassal agreement, or offers it. It wants masters that are
// as strong as itself, wherever they are, and does not count what the masters of the others would do
DenialTypes CvTeamAI::AI_multipleMastersTrade(TeamTypes eMaster) const
{
	int iI;

	if (AI_getWorstEnemy() == eMaster)
	{
		return DENIAL_WORST_ENEMY;
	}

	if (GET_TEAM(eMaster).getPower(false) < getPower(false))
	{
		return DENIAL_POWER_US;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)	// no war for the sake of a new master
	{
		if (iI != getID() && iI != eMaster && GET_TEAM((TeamTypes)iI).isAlive() && GET_TEAM((TeamTypes)iI).isAtWar(eMaster) &&
			!isAtWar((TeamTypes)iI) && !isVassalNeutral((TeamTypes)iI))
		{
			return DENIAL_POWER_YOUR_ENEMIES;
		}
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			if (AI_getAttitude(eMaster, false) <= GC.getLeaderHeadInfo(GET_PLAYER((PlayerTypes)iI).getPersonalityType()).getVassalRefuseAttitudeThreshold())
			{
				return DENIAL_ATTITUDE;
			}
		}
	}

	return NO_DENIAL;
}

// MultipleMasters/bNoUnhappiness: the masters cause no unhappiness (VASSAL_HAPPINESS of GlobalDefines)
bool CvPlayer::isNoMasterUnhappiness() const
{
	return hasTraitFlag(&CvTraitInfo::isNoMasterUnhappiness);
}

// The masters that count for the effects of kTrait (iMaxBonusMasters)
static int getBonusMasters(const CvTraitInfo& kTrait, int iMasters)
{
	return ((kTrait.getMaxBonusMasters() < 0) ? iMasters : std::min(iMasters, kTrait.getMaxBonusMasters()));
}

// MultipleMasters/iHappiness and iHealth: in every city, for each master
int CvPlayer::getMasterHappiness() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iMasters;
	int iTotal = 0;
	uint iI;

	if (!hasTraitFlag(&CvTraitInfo::isMultipleMasters))
	{
		return 0;
	}

	iMasters = GET_TEAM(getTeam()).getNumMasters();
	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		iTotal += kTrait.getMasterHappiness() * getBonusMasters(kTrait, iMasters);
	}

	return iTotal;
}

int CvPlayer::getMasterHealth() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iMasters;
	int iTotal = 0;
	uint iI;

	if (!hasTraitFlag(&CvTraitInfo::isMultipleMasters))
	{
		return 0;
	}

	iMasters = GET_TEAM(getTeam()).getNumMasters();
	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		iTotal += kTrait.getMasterHealth() * getBonusMasters(kTrait, iMasters);
	}

	return iTotal;
}

// The commerce that the cities of eTeam get from their trade routes with other teams
static int getForeignTradeCommerce(TeamTypes eTeam)
{
	CvCity* pLoopCity;
	CvCity* pTradeCity;
	int iMaxRoutes = GC.getDefineINT("MAX_TRADE_ROUTES");
	int iCommerce = 0;
	int iProfit;
	int iLoop;
	int iI, iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eTeam)
		{
			for (pLoopCity = kLoopPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kLoopPlayer.nextCity(&iLoop))
			{
				iProfit = 0;
				for (iJ = 0; iJ < iMaxRoutes; iJ++)
				{
					pTradeCity = pLoopCity->getTradeCity(iJ);
					if (pTradeCity != NULL && pTradeCity->getTeam() != eTeam)
					{
						iProfit += pLoopCity->calculateTradeProfit(pTradeCity);
					}
				}
				iCommerce += pLoopCity->calculateTradeYield(YIELD_COMMERCE, iProfit);
			}
		}
	}

	return iCommerce;
}

// MultipleMasters/iTradeCommercePercent: the commerce of the capital from the foreign trade of the masters, who lose nothing. With
// iMaxBonusMasters the masters with the most trade count
int CvPlayer::getMasterTradeCommerce() const
{
	PROFILE_FUNC();

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	std::vector<int> aiTrade;
	int iMasters;
	int iTrade;
	int iTotal = 0;
	uint iTrait;
	int iI;

	if (sumTraitValues(&CvTraitInfo::getMasterTradePercent) <= 0 || !GET_TEAM(getTeam()).isAVassal())
	{
		return 0;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getTeam() && GET_TEAM((TeamTypes)iI).isAlive() && GET_TEAM(getTeam()).isVassal((TeamTypes)iI))
		{
			aiTrade.push_back(getForeignTradeCommerce((TeamTypes)iI));
		}
	}
	std::sort(aiTrade.begin(), aiTrade.end(), std::greater<int>());

	for (iTrait = 0; iTrait < aeTraits.size(); iTrait++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iTrait]);
		if (kTrait.getMasterTradePercent() > 0)
		{
			iMasters = getBonusMasters(kTrait, (int)aiTrade.size());
			iTrade = 0;
			for (iI = 0; iI < iMasters; iI++)
			{
				iTrade += aiTrade[iI];
			}
			iTotal += (iTrade * kTrait.getMasterTradePercent()) / 100;
		}
	}

	return iTotal;
}

// The number of masters, the capital or its trait effects changed: count the commerce of the cities again, and let the citizens find
// their work for the new happiness, health and specialists
void CvPlayer::updateMasterEffects()
{
	CvCity* pLoopCity;
	int iLoop;

	if (!hasTraitFlag(&CvTraitInfo::isMultipleMasters) && !hasTraitFlag(&CvTraitInfo::isAnyCapitalBuildingEffect))
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->getPopulation() > 0)
		{
			pLoopCity->updateDynamicBuildingYields();
			pLoopCity->updateCommerce();
			pLoopCity->AI_setAssignWorkDirty(true);
			pLoopCity->setInfoDirty(true);
		}
	}
}

// CapitalBuildingEffects: a building of eBuildingClass came or went, so the capital has other specialists, happiness,
// health, yields or commerce
void CvPlayer::updateCapitalBuildingEffects(BuildingClassTypes eBuildingClass)
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	CvCity* pCapitalCity = getCapitalCity();
	uint iI;
	int iJ;

	if (pCapitalCity == NULL || pCapitalCity->getPopulation() <= 0)
	{
		return;
	}

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumCapitalBuildingEffects(); iJ++)
		{
			if (kTrait.getCapitalBuildingEffect(iJ).iBuildingClass == eBuildingClass)
			{
				pCapitalCity->updateDynamicBuildingYields();
				pCapitalCity->updateCommerce();
				pCapitalCity->AI_setAssignWorkDirty(true);
				pCapitalCity->setInfoDirty(true);
				return;
			}
		}
	}
}

// CapitalBuildingEffects: the buildings of the class in the other cities of the owner of the capital (not the obsolete ones, which
// getBuildingClassCount does not count)
static int countOtherCityBuildings(const CvCity* pCapitalCity, BuildingClassTypes eBuildingClass)
{
	int iCount = GET_PLAYER(pCapitalCity->getOwnerINLINE()).getBuildingClassCount(eBuildingClass);
	int iI;

	if (iCount > 0)
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (GC.getBuildingInfo((BuildingTypes)iI).getBuildingClassType() == eBuildingClass)
			{
				iCount -= pCapitalCity->getNumActiveBuilding((BuildingTypes)iI);
			}
		}
	}

	return std::max(0, iCount);
}

// CapitalBuildingEffects: the sum of one value of the items (iIndex: of the yield or the commerce), for each building of their classes in
// the other cities. 0 in a city that is not the capital
static int sumCapitalBuildingEffects(const CvCity* pCity, int (CapitalBuildingEffect::*pGetter)() const, int (CapitalBuildingEffect::*pIndexGetter)(int) const = NULL, int iIndex = -1)
{
	const CvPlayer& kOwner = GET_PLAYER(pCity->getOwnerINLINE());
	int iTotal = 0;
	int iValue;
	uint iI;
	int iJ;

	if (!pCity->isCapital() || !kOwner.hasTraitFlag(&CvTraitInfo::isAnyCapitalBuildingEffect))
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = kOwner.getHeldTraits();
	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumCapitalBuildingEffects(); iJ++)
		{
			const CapitalBuildingEffect& kEffect = kTrait.getCapitalBuildingEffect(iJ);
			iValue = ((pGetter != NULL) ? (kEffect.*pGetter)() : (kEffect.*pIndexGetter)(iIndex));
			if (iValue != 0)
			{
				iTotal += countOtherCityBuildings(pCity, (BuildingClassTypes)kEffect.iBuildingClass) * iValue;
			}
		}
	}

	return iTotal;
}

int CvCity::getCapitalBuildingSpecialists() const
{
	return sumCapitalBuildingEffects(this, &CapitalBuildingEffect::getFreeSpecialist);
}

int CvCity::getCapitalBuildingHappiness() const
{
	return sumCapitalBuildingEffects(this, &CapitalBuildingEffect::getHappiness);
}

int CvCity::getCapitalBuildingHealth() const
{
	return sumCapitalBuildingEffects(this, &CapitalBuildingEffect::getHealth);
}

// The yield is a part of getTraitYield, the commerce of getTraitCommerceTimes100
int CvCity::getCapitalBuildingYield(YieldTypes eIndex) const
{
	return sumCapitalBuildingEffects(this, NULL, &CapitalBuildingEffect::getYieldChange, eIndex);
}

int CvCity::getCapitalBuildingCommerce(CommerceTypes eIndex) const
{
	return sumCapitalBuildingEffects(this, NULL, &CapitalBuildingEffect::getCommerceChange, eIndex);
}

// The happiness and the health of MultipleMasters and CapitalBuildingEffects, for happyLevel and goodHealth
int CvCity::getMasterAndCapitalHappiness() const
{
	return GET_PLAYER(getOwnerINLINE()).getMasterHappiness() + getCapitalBuildingHappiness();
}

int CvCity::getMasterAndCapitalHealth() const
{
	return GET_PLAYER(getOwnerINLINE()).getMasterHealth() + getCapitalBuildingHealth();
}

// A part of getTraitYield, so updateDynamicBuildingYields adds it to the base yield rate of the capital
int CvCity::getMasterTradeYield(YieldTypes eIndex) const
{
	return ((eIndex == YIELD_COMMERCE && isCapital()) ? GET_PLAYER(getOwnerINLINE()).getMasterTradeCommerce() : 0);
}

// AI_buildingValueThreshold: CapitalBuildingEffects, valued as BtS values a free specialist (16), the happiness and health of a building
// (up to 12, less when the city does not need it), a yield (6) and a commerce (4)
int CvCityAI::AI_capitalBuildingValue(BuildingTypes eBuilding) const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iValue = 0;
	uint iI;
	int iJ, iK;

	if (isCapital())
	{
		return 0;
	}

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumCapitalBuildingEffects(); iJ++)
		{
			const CapitalBuildingEffect& kEffect = kTrait.getCapitalBuildingEffect(iJ);
			if (kEffect.iBuildingClass == GC.getBuildingInfo(eBuilding).getBuildingClassType())
			{
				iValue += kEffect.iFreeSpecialist * 16 + kEffect.iHappiness * 8 + kEffect.iHealth * 4;
				for (iK = 0; iK < NUM_YIELD_TYPES; iK++)
				{
					iValue += kEffect.getYieldChange(iK) * 6;
				}
				for (iK = 0; iK < NUM_COMMERCE_TYPES; iK++)
				{
					iValue += kEffect.getCommerceChange(iK) * 4;
				}
			}
		}
	}

	return iValue;
}

// AI_exploreSeaMove: a ship with a trade mission (iBaseTrade, iTradeMultiplier) that has nothing left to explore sails to the foreign city
// that pays best and ends there, if that is worth its cost
bool CvUnitAI::AI_shipTrade()
{
	if (isHuman() || getDomainType() != DOMAIN_SEA || getGroup()->getNumUnits() > 1 || hasCargo())
	{
		return false;
	}

	if (m_pUnitInfo->getBaseTrade() <= 0 && m_pUnitInfo->getTradeMultiplier() <= 0)
	{
		return false;
	}

	return AI_trade(std::max(1, GET_PLAYER(getOwnerINLINE()).getProductionNeeded(getUnitType())));
}
