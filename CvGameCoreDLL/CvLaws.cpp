// CvLaws.cpp (added by Trait Workshop)
//
// The laws, Law of the votes: a vote that stays in force for every civilization until another vote repeals it, or until the
// buildings of its vote sources are gone. The chair of the vote source (CvGame::getSecretaryGeneral) proposes to make a law or to
// repeal one (CvGame::setLawSelection), and nobody can defy it (CvPlayer::canDefyResolution). Here: what the laws in force do
// (CvGame::updateLaws), what changes when a law begins or ends (CvGame::processLaw), the AI that judges the laws
// (CvPlayerAI::AI_lawValue), their help texts, and bPrereqMetAllCivs of the buildings (the seat of a congress).
//
// Nothing here is saved: the outcomes of the votes (BtS) say which laws are in force.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvUnit.h"
#include "CvSelectionGroup.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvInitCore.h"
#include "CvDLLInterfaceIFaceBase.h"

// The mark of a vote that repeals a law, in VoteSelectionSubData::iCityId. The laws have no city, and so the saved data of a vote
// stay as in BtS
static const int LAW_REPEAL = 1;

// A game option that a law can turn on: it is off in this game, and nothing the game was started with contradicts it (the same
// pairs as CONFLICTING_GAME_OPTIONS of CvHookGameOptions.py)
static bool isLawOptionValid(GameOptionTypes eOption)
{
	CvInitCore& kInitCore = GC.getInitCore();

	if (kInitCore.getOption(eOption))
	{
		return false;
	}

	switch (eOption)
	{
	case GAMEOPTION_ALWAYS_PEACE:
		return !(kInitCore.getOption(GAMEOPTION_ALWAYS_WAR) || kInitCore.getOption(GAMEOPTION_ALWAYS_WAR_AI) || kInitCore.getOption(GAMEOPTION_NO_CHANGING_WAR_PEACE));

	case GAMEOPTION_PERMANENT_ALLIANCES:
		return !kInitCore.getOption(GAMEOPTION_ALWAYS_WAR);

	case GAMEOPTION_NO_TECH_BROKERING:
		return !kInitCore.getOption(GAMEOPTION_NO_TECH_TRADING);

	case GAMEOPTION_NO_CITY_RAZING:
		return !kInitCore.getOption(GAMEOPTION_ONE_CITY_CHALLENGE);

	case GAMEOPTION_NO_CITY_FLIPPING:
		return !kInitCore.getOption(GAMEOPTION_FLIPPING_AFTER_CONQUEST);

	default:
		return true;
	}
}

// The law would change something in this game. One with no effect of the node (only the effects a vote has in BtS) always does
static bool isLawUseful(const CvVoteInfo& kVote)
{
	int iI;

	for (iI = 0; iI < kVote.getNumLawGameOptions(); iI++)
	{
		if (isLawOptionValid((GameOptionTypes)kVote.getLawGameOption(iI)))
		{
			return true;
		}
	}

	if (kVote.isLawFreeSeas() || kVote.isLawNoHiddenNationality())
	{
		return true;
	}

	if (kVote.isLawNoNewWars() && isLawOptionValid(GAMEOPTION_ALWAYS_PEACE))
	{
		return true;
	}

	if (kVote.isLawNoNewVassals() && isLawOptionValid(GAMEOPTION_NO_VASSAL_STATES))
	{
		return true;
	}

	if (kVote.isLawNoSpyMissions() && isLawOptionValid(GAMEOPTION_NO_ESPIONAGE))
	{
		return true;
	}

	return (kVote.getNumLawGameOptions() == 0 && !kVote.isLawNoNewWars() && !kVote.isLawNoNewVassals() && !kVote.isLawNoSpyMissions());
}

// Reads the outcomes of the votes again: at the reset of the game (no outcome yet), when a law begins or ends and after loading
void CvGame::updateLaws()
{
	int iI, iJ;

	for (iI = 0; iI < NUM_GAMEOPTION_TYPES; iI++)
	{
		m_abLawOption[iI] = false;
	}
	m_bFreeSeas = false;
	m_bNoNewWars = false;
	m_bNoNewVassals = false;
	m_bNoSpyMissions = false;
	m_bNoHiddenNationality = false;

	if (m_paiVoteOutcome == NULL)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumVoteInfos(); iI++)
	{
		const CvVoteInfo& kVote = GC.getVoteInfo((VoteTypes)iI);

		if (!kVote.isLaw() || !isVotePassed((VoteTypes)iI))
		{
			continue;
		}

		for (iJ = 0; iJ < kVote.getNumLawGameOptions(); iJ++)
		{
			if (isLawOptionValid((GameOptionTypes)kVote.getLawGameOption(iJ)))
			{
				m_abLawOption[kVote.getLawGameOption(iJ)] = true;
			}
		}
		m_bFreeSeas = (m_bFreeSeas || kVote.isLawFreeSeas());
		m_bNoNewWars = (m_bNoNewWars || kVote.isLawNoNewWars());
		m_bNoNewVassals = (m_bNoNewVassals || kVote.isLawNoNewVassals());
		m_bNoSpyMissions = (m_bNoSpyMissions || kVote.isLawNoSpyMissions());
		m_bNoHiddenNationality = (m_bNoHiddenNationality || kVote.isLawNoHiddenNationality());
	}
}

// The vote repeals a law (else it makes one, or it is no law at all)
bool CvGame::isLawRepeal(const VoteSelectionSubData& kData) const
{
	return (GC.getVoteInfo(kData.eVote).isLaw() && kData.iCityId == LAW_REPEAL);
}

// The percent of the votes that a vote needs. To repeal a law, Law/iRepealThreshold
int CvGame::getVoteThreshold(VoteTypes eVote) const
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);

	return ((kVote.isLaw() && isVotePassed(eVote)) ? kVote.getLawRepealThreshold() : kVote.getPopulationThreshold());
}

// The vote on a law can be proposed and counted: the vote source still exists, a law in force can only be repealed and another only
// be made, if it would change something in this game
bool CvGame::canVoteOnLaw(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const
{
	if (!isDiploVote(eVoteSource) || isLawRepeal(kData) != isVotePassed(kData.eVote))
	{
		return false;
	}

	return (isLawRepeal(kData) || isLawUseful(GC.getVoteInfo(kData.eVote)));
}

// What the chair can propose about a law: to make it, or to repeal it while it is in force. False: nothing
bool CvGame::setLawSelection(VoteSourceTypes eVoteSource, VoteSelectionSubData& kData) const
{
	bool bRepeal = isVotePassed(kData.eVote);

	kData.iCityId = (bRepeal ? LAW_REPEAL : -1);
	if (!isValidVoteSelection(eVoteSource, kData))
	{
		return false;
	}

	kData.szText = gDLL->getText(bRepeal ? "TXT_KEY_POPUP_ELECTION_REPEAL_LAW" : "TXT_KEY_POPUP_ELECTION_LAW", GC.getVoteInfo(kData.eVote).getTextKeyWide(), getVoteRequired(kData.eVote, eVoteSource), countPossibleVote(kData.eVote, eVoteSource));
	return true;
}

// The name of a vote in its results: the law, or "Repeal of" the law
CvWString CvGame::getVoteName(const VoteSelectionSubData& kData) const
{
	if (isLawRepeal(kData))
	{
		return gDLL->getText("TXT_KEY_LAW_REPEAL_NAME", GC.getVoteInfo(kData.eVote).getTextKeyWide());
	}

	return GC.getVoteInfo(kData.eVote).getTextKeyWide();
}

// A unit of the group does not hide its nationality as this unit does
static bool isMixedNationalityGroup(CvUnit* pUnit)
{
	CvSelectionGroup* pGroup = pUnit->getGroup();
	CLLNode<IDInfo>* pUnitNode = ((pGroup != NULL) ? pGroup->headUnitNode() : NULL);

	while (pUnitNode != NULL)
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pGroup->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->isHiddenNationality() != pUnit->isHiddenNationality())
		{
			return true;
		}
	}

	return false;
}

// A law begins (iChange 1) or ends (-1). From processVote, after the outcome of the vote changed
void CvGame::processLaw(VoteTypes eVote, int iChange)
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	bool bOldFreeSeas = isFreeSeas();
	bool bOldNoHiddenNationality = isNoHiddenNationality();
	bool bOldNoBrokering = isOption(GAMEOPTION_NO_TECH_BROKERING);
	bool bOldNoNewWars = isNoNewWars();
	std::vector<IDInfo> aHidingUnits;
	CvUnit* pLoopUnit;
	int iLoop;
	int iI, iJ;

	// Law/bNoHiddenNationality: the units that are going to show or to hide their nationality stop blockading first, as a blockade
	// counts its enemies (the same as in CvUnit::setHasPromotion)
	if (kVote.isLawNoHiddenNationality())
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			for (pLoopUnit = GET_PLAYER((PlayerTypes)iI).firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = GET_PLAYER((PlayerTypes)iI).nextUnit(&iLoop))
			{
				if (pLoopUnit->isHidingUnit())
				{
					if (pLoopUnit->isBlockading() && pLoopUnit->getGroup() != NULL)
					{
						pLoopUnit->getGroup()->setActivityType(ACTIVITY_AWAKE);
					}
					aHidingUnits.push_back(pLoopUnit->getIDInfo());
				}
			}
		}
	}

	updateLaws();

	if (bOldNoHiddenNationality != isNoHiddenNationality())
	{
		for (iI = 0; iI < (int)aHidingUnits.size(); iI++)
		{
			pLoopUnit = ::getUnit(aHidingUnits[iI]);
			if (pLoopUnit != NULL)
			{
				// A unit that hides its nationality again leaves the units that do not (CvUnit::canJoinGroup)
				if (!isNoHiddenNationality() && isMixedNationalityGroup(pLoopUnit))
				{
					pLoopUnit->joinGroup(NULL, true);
				}

				if (pLoopUnit->plot() != NULL)
				{
					pLoopUnit->plot()->setFlagDirty(true);
				}
			}
		}
	}

	// The units that could enter a territory only by hiding their nationality, and the ships after the freedom of the seas, leave
	// it (as at the end of open borders)
	if (bOldNoHiddenNationality != isNoHiddenNationality() || bOldFreeSeas != isFreeSeas())
	{
		GC.getMapINLINE().verifyUnitValidPlot();
	}

	// GAMEOPTION_NO_TECH_BROKERING: the techs that the teams got before the law can still be traded
	if (!bOldNoBrokering && isOption(GAMEOPTION_NO_TECH_BROKERING))
	{
		for (iI = 0; iI < MAX_TEAMS; iI++)
		{
			for (iJ = 0; iJ < GC.getNumTechInfos(); iJ++)
			{
				GET_TEAM((TeamTypes)iI).setNoTradeTech((TechTypes)iJ, false);
			}
		}
	}

	// Law/bNoNewWars: the AIs give up the wars they were preparing
	if (!bOldNoNewWars && isNoNewWars())
	{
		for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
		{
			for (iJ = 0; iJ < MAX_CIV_TEAMS; iJ++)
			{
				if (iI != iJ && GET_TEAM((TeamTypes)iI).isAlive() && GET_TEAM((TeamTypes)iJ).isAlive() && !GET_TEAM((TeamTypes)iI).isAtWar((TeamTypes)iJ))
				{
					GET_TEAM((TeamTypes)iI).AI_setWarPlan((TeamTypes)iJ, NO_WARPLAN, false);
				}
			}
		}
	}

	gDLL->getInterfaceIFace()->setDirty(Score_DIRTY_BIT, true);
	gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);
}

// A law lapses when no building of its vote sources is left (razed with its city). Once a turn: a captured building is gone for a
// moment only
void CvGame::checkLaws()
{
	int iI, iJ;

	for (iI = 0; iI < GC.getNumVoteInfos(); iI++)
	{
		const CvVoteInfo& kVote = GC.getVoteInfo((VoteTypes)iI);
		VoteSourceTypes eVoteSource = NO_VOTESOURCE;
		bool bLapse = (kVote.isLaw() && isVotePassed((VoteTypes)iI));

		for (iJ = 0; iJ < GC.getNumVoteSourceInfos() && bLapse; iJ++)
		{
			if (kVote.isVoteSourceType(iJ))
			{
				eVoteSource = (VoteSourceTypes)iJ;
				bLapse = !isDiploVote(eVoteSource);
			}
		}

		if (!bLapse || eVoteSource == NO_VOTESOURCE)
		{
			continue;
		}

		VoteTriggeredData kData;
		kData.iId = -1;
		kData.eVoteSource = eVoteSource;
		kData.kVoteOption.eVote = (VoteTypes)iI;
		kData.kVoteOption.iCityId = LAW_REPEAL;
		kData.kVoteOption.ePlayer = NO_PLAYER;
		kData.kVoteOption.eOtherPlayer = NO_PLAYER;
		setVoteOutcome(kData, NO_PLAYER_VOTE);

		CvWString szMessage = gDLL->getText("TXT_KEY_LAW_LAPSED", GC.getVoteSourceInfo(eVoteSource).getTextKeyWide(), kVote.getTextKeyWide());
		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			if (GET_PLAYER((PlayerTypes)iJ).isAlive())
			{
				gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iJ, false, GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_NEW_ERA", MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
			}
		}
	}
}

// The building can appear in this game: somebody has one, or a living player has one of its PrereqOrTraits (or it has none). The
// lists of the interface leave out the others, as those of CvGame::isCorporationInGame
bool CvGame::isBuildingInGame(BuildingTypes eBuilding) const
{
	const CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive())
		{
			if (kLoopPlayer.hasPrereqOrTrait(kBuilding.getPrereqOrTraitsVector()) || kLoopPlayer.getBuildingClassCount((BuildingClassTypes)kBuilding.getBuildingClassType()) > 0)
			{
				return true;
			}
		}
	}

	return false;
}

// A building of the vote source can appear in this game
bool CvGame::isVoteSourceInGame(VoteSourceTypes eVoteSource) const
{
	int iI;

	if (isDiploVote(eVoteSource))
	{
		return true;
	}

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getVoteSourceType() == eVoteSource && isBuildingInGame((BuildingTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// bPrereqMetAllCivs of the buildings: the team has met every other living civilization
bool CvTeam::hasMetAllCivs() const
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && GET_TEAM((TeamTypes)iI).isAlive() && !GET_TEAM((TeamTypes)iI).isMinorCiv() && !isHasMet((TeamTypes)iI))
		{
			return false;
		}
	}

	return true;
}

// The spell adds a promotion with bHiddenNationality. Law/bNoHiddenNationality forbids to cast it
bool CvSpellInfo::isAddHiddenNationality() const
{
	int aiPromotions[3] = { getAddPromotionType1(), getAddPromotionType2(), getAddPromotionType3() };
	int iI;

	for (iI = 0; iI < 3; iI++)
	{
		if (aiPromotions[iI] != NO_PROMOTION && GC.getPromotionInfo((PromotionTypes)aiPromotions[iI]).isHiddenNationality())
		{
			return true;
		}
	}

	return false;
}

// The unit itself or a promotion hides its nationality, also where a law forbids it (isHiddenNationality: it does hide it now)
bool CvUnit::isHidingUnit() const
{
	return (m_pUnitInfo->isHiddenNationality() || m_iHiddenNationalityCount > 0);
}

// The unit has what a spell asks of its caster
static bool isPossibleCaster(const CvUnit* pUnit, const CvSpellInfo& kSpell)
{
	if (kSpell.getPromotionPrereq1() == NO_PROMOTION && kSpell.getUnitPrereq() == NO_UNIT && kSpell.getUnitClassPrereq() == NO_UNITCLASS && kSpell.getUnitCombatPrereq() == NO_UNITCOMBAT)
	{
		return false;	// a spell for anybody
	}

	return ((kSpell.getPromotionPrereq1() == NO_PROMOTION || pUnit->isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq1())) &&
		(kSpell.getPromotionPrereq2() == NO_PROMOTION || pUnit->isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq2())) &&
		(kSpell.getUnitPrereq() == NO_UNIT || pUnit->getUnitType() == kSpell.getUnitPrereq()) &&
		(kSpell.getUnitClassPrereq() == NO_UNITCLASS || pUnit->getUnitClassType() == kSpell.getUnitClassPrereq()) &&
		(kSpell.getUnitCombatPrereq() == NO_UNITCOMBAT || pUnit->getUnitCombatType() == kSpell.getUnitCombatPrereq()));
}

// The units that hide their nationality, or that can do so by a spell
int CvPlayer::countHidingUnits() const
{
	std::vector<int> aiSpells;
	CvUnit* pLoopUnit;
	int iCount = 0;
	int iLoop;
	int iI;

	for (iI = 0; iI < GC.getNumSpellInfos(); iI++)
	{
		if (GC.getSpellInfo((SpellTypes)iI).isAddHiddenNationality())
		{
			aiSpells.push_back(iI);
		}
	}

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		bool bHiding = pLoopUnit->isHidingUnit();

		for (iI = 0; iI < (int)aiSpells.size() && !bHiding; iI++)
		{
			bHiding = isPossibleCaster(pLoopUnit, GC.getSpellInfo((SpellTypes)aiSpells[iI]));
		}

		if (bHiding)
		{
			iCount++;
		}
	}

	return iCount;
}

// How far the value is above (positive) or below the average of the others, in percent, from -100 to 100
static int getLeadPercent(int iValue, int iOthersTotal, int iNumOthers)
{
	int iAverage;

	if (iNumOthers == 0)
	{
		return 0;
	}

	iAverage = std::max(1, iOthersTotal / iNumOthers);
	return range((100 * std::min(iValue, 20000000)) / iAverage - 100, -100, 100);
}

// The interest of the AI in a law: positive to make it (and against its repeal), negative against it. By its place among the
// others (power, techs, culture, espionage), the coast, its plans and its leader
int CvPlayerAI::AI_lawValue(VoteTypes eVote) const
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(getPersonalityType());
	const CvTeamAI& kTeam = GET_TEAM(getTeam());
	bool bNoNewWars = kVote.isLawNoNewWars();
	bool bNoNewVassals = kVote.isLawNoNewVassals();
	bool bNoSpyMissions = kVote.isLawNoSpyMissions();
	int iCoastalPercent = ((getNumCities() > 0) ? ((100 * countNumCoastalCities()) / getNumCities()) : 0);
	int iNumTeams = 0;
	int iStronger = 0;
	int iFriends = 0;
	int iWarPlans = 0;
	int iClosedCities = 0;	// the cities of the teams without open borders with this one
	int iNumPlayers = 0;
	int iTechScore = 0;		// of all the others
	int iCulture = 0;
	int iEspionage = 0;
	int iWeakness;			// the percent of the teams that are stronger
	int iValue = 0;
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		const CvTeamAI& kLoopTeam = GET_TEAM((TeamTypes)iI);

		if (iI != getTeam() && kLoopTeam.isAlive() && !kLoopTeam.isMinorCiv())
		{
			iNumTeams++;
			iStronger += ((kLoopTeam.getPower(true) > kTeam.getPower(true)) ? 1 : 0);
			if (!kTeam.isAtWar((TeamTypes)iI))
			{
				iFriends += ((kTeam.AI_getAttitude((TeamTypes)iI) == ATTITUDE_FRIENDLY) ? 1 : 0);
				iWarPlans += ((kTeam.AI_getWarPlan((TeamTypes)iI) != NO_WARPLAN) ? 1 : 0);
				iClosedCities += (kTeam.isOpenBorders((TeamTypes)iI) ? 0 : kLoopTeam.getNumCities());
			}
		}
	}
	iWeakness = ((iNumTeams > 0) ? ((100 * iStronger) / iNumTeams) : 0);

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() != getTeam() && !kLoopPlayer.isMinorCiv())
		{
			iNumPlayers++;
			iTechScore += kLoopPlayer.getTechScore();
			iCulture += kLoopPlayer.countTotalCulture();
			iEspionage += kLoopPlayer.getCommerceRate(COMMERCE_ESPIONAGE);
		}
	}

	for (iI = 0; iI < kVote.getNumLawGameOptions(); iI++)
	{
		switch (kVote.getLawGameOption(iI))
		{
		case GAMEOPTION_NO_CITY_RAZING:
			iValue += 30 + iWeakness / 3 - kLeader.getRazeCityProb();
			break;

		case GAMEOPTION_NO_TECH_BROKERING:
			// the inventors against those who sell the techs of others
			iValue += getLeadPercent(getTechScore(), iTechScore, iNumPlayers) / 2;
			break;

		case GAMEOPTION_NO_CITY_FLIPPING:
			iValue -= getLeadPercent(countTotalCulture(), iCulture, iNumPlayers) / 2;
			iValue -= (isInstantCultureFlip() ? 50 : 0);
			break;

		case GAMEOPTION_PERMANENT_ALLIANCES:
			iValue += 30 * std::min(2, iFriends) - 25 + iWeakness / 5;
			break;

		case GAMEOPTION_ALWAYS_PEACE:
			bNoNewWars = true;
			break;

		case GAMEOPTION_NO_VASSAL_STATES:
			bNoNewVassals = true;
			break;

		case GAMEOPTION_NO_ESPIONAGE:
			bNoSpyMissions = true;
			break;

		default:
			break;
		}
	}

	if (kVote.isLawFreeSeas())
	{
		iValue += iCoastalPercent / 4 - 10;
	}

	if (kVote.isFreeTrade() && !isNoForeignTrade())
	{
		iValue += std::min(30, 3 * iClosedCities);
	}

	iValue += 10 * kVote.getTradeRoutes();

	if (bNoNewWars)
	{
		// the peaceful and the weak; not one that is preparing a war
		iValue += 8 * (kLeader.getBasePeaceWeight() - 5) + iWeakness / 2 - 25;
		iValue -= 60 * std::min(1, iWarPlans);
		iValue -= ((AI_isDoStrategy(AI_STRATEGY_DAGGER) || AI_isDoStrategy(AI_STRATEGY_CRUSH)) ? 40 : 0);
	}

	if (bNoNewVassals && !kTeam.isAVassal())
	{
		iValue += ((iStronger == 0) ? -30 : 15);
	}

	if (bNoSpyMissions)
	{
		iValue += (100 - kLeader.getEspionageWeight()) / 2;
		iValue -= getLeadPercent(getCommerceRate(COMMERCE_ESPIONAGE), iEspionage, iNumPlayers) / 3;
	}

	if (kVote.isLawNoHiddenNationality())
	{
		int iHidingUnits = countHidingUnits();
		iValue += ((iHidingUnits > 0) ? (-40 - 5 * iHidingUnits) : (20 + iCoastalPercent / 5));
	}

	// Effects a vote has in BtS
	if (kVote.isNoNukes())
	{
		iValue += ((kTeam.getNumNukeUnits() > 0) ? -40 : 30);
	}

	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (kVote.isForceCivic(iI))
		{
			iValue += ((isCivic((CivicTypes)iI) || AI_bestCivic((CivicOptionTypes)GC.getCivicInfo((CivicTypes)iI).getCivicOptionType()) == iI) ? 30 : -30);
		}
	}

	return iValue;
}

// The vote of an AI on a law (from AI_diploVote, after the votes for a chair it likes)
PlayerVoteTypes CvPlayerAI::AI_lawVote(const VoteSelectionSubData& kVoteData) const
{
	int iValue = AI_lawValue(kVoteData.eVote);

	if (iValue == 0)
	{
		return PLAYER_VOTE_ABSTAIN;
	}

	return (((iValue > 0) != GC.getGameINLINE().isLawRepeal(kVoteData)) ? PLAYER_VOTE_YES : PLAYER_VOTE_NO);
}

// AI_chooseElection: how much the chair wants to propose this, from 0 to 100. Less for what would fail: the AIs vote as they say
// now, and half of the votes of the humans are counted
int CvTeamAI::AI_lawProposalValue(const VoteSelectionSubData& kData, VoteSourceTypes eVoteSource) const
{
	int iValue = std::min(100, abs(GET_PLAYER(getLeaderID()).AI_lawValue(kData.eVote)));
	int iVotes = 0;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kLoopPlayer.isAlive() && kLoopPlayer.isVotingMember(eVoteSource))
		{
			if (kLoopPlayer.isHuman())
			{
				iVotes += kLoopPlayer.getVotes(kData.eVote, eVoteSource) / 2;
			}
			else if (kLoopPlayer.AI_diploVote(kData, eVoteSource, false) == PLAYER_VOTE_YES)
			{
				iVotes += kLoopPlayer.getVotes(kData.eVote, eVoteSource);
			}
		}
	}

	return ((iVotes >= GC.getGameINLINE().getVoteRequired(kData.eVote, eVoteSource)) ? iValue : (iValue / 5));
}

// What a law does, one line for each effect, and the Help of the vote
void CvGameTextMgr::setLawHelp(CvWStringBuffer& szBuffer, VoteTypes eVote)
{
	CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	int iI;

	for (iI = 0; iI < kVote.getNumLawGameOptions(); iI++)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_GAME_OPTION", GC.getGameOptionInfo((GameOptionTypes)kVote.getLawGameOption(iI)).getHelp()));
	}

	if (kVote.isLawFreeSeas())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_FREE_SEAS"));
	}

	if (kVote.isFreeTrade())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_FREE_TRADE"));
	}

	if (kVote.getTradeRoutes() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_TRADE_ROUTES", kVote.getTradeRoutes()));
	}

	if (kVote.isLawNoNewWars())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_NO_NEW_WARS"));
	}

	if (kVote.isLawNoNewVassals())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_NO_NEW_VASSALS"));
	}

	if (kVote.isLawNoSpyMissions())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_NO_SPY_MISSIONS"));
	}

	if (kVote.isLawNoHiddenNationality())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_LAW_NO_HIDDEN_NATIONALITY"));
	}

	if (!CvWString(kVote.getHelp()).empty())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(kVote.getHelp());
	}
}

// The popup of the chair: the laws it can make or repeal, with what they do
void CvGameTextMgr::setLawSelectionHelp(CvWStringBuffer& szBuffer, const VoteSelectionData& kData)
{
	int iI;

	for (iI = 0; iI < (int)kData.aVoteOptions.size(); iI++)
	{
		VoteTypes eVote = kData.aVoteOptions[iI].eVote;

		if (GC.getVoteInfo(eVote).isLaw())
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(NEWLINE);
			szBuffer.append(GC.getGameINLINE().isVotePassed(eVote) ? gDLL->getText("TXT_KEY_LAW_IN_FORCE", GC.getVoteInfo(eVote).getTextKeyWide()) : CvWString(GC.getVoteInfo(eVote).getDescription()));
			setLawHelp(szBuffer, eVote);
		}
	}
}

// setBuildingHelp: the laws that the vote source of the building can make
void CvGameTextMgr::setBuildingLawsHelp(CvWStringBuffer& szBuffer, VoteSourceTypes eVoteSource)
{
	CvWString szLaws;
	int iI;

	for (iI = 0; iI < GC.getNumVoteInfos(); iI++)
	{
		if (GC.getVoteInfo((VoteTypes)iI).isLaw() && GC.getVoteInfo((VoteTypes)iI).isVoteSourceType(eVoteSource))
		{
			if (!szLaws.empty())
			{
				szLaws += L", ";
			}
			szLaws += GC.getVoteInfo((VoteTypes)iI).getDescription();
		}
	}

	if (!szLaws.empty())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_LAWS", szLaws.GetCString()));
	}
}

// Why something is not possible: the law in force with this effect. Nothing when there is none
void CvGameTextMgr::setLawReason(CvWStringBuffer& szBuffer, bool (CvVoteInfo::*pGetter)() const)
{
	int iI, iJ;

	for (iI = 0; iI < GC.getNumVoteInfos(); iI++)
	{
		CvVoteInfo& kVote = GC.getVoteInfo((VoteTypes)iI);

		if (kVote.isLaw() && (kVote.*pGetter)() && GC.getGameINLINE().isVotePassed((VoteTypes)iI))
		{
			for (iJ = 0; iJ < GC.getNumVoteSourceInfos(); iJ++)
			{
				if (kVote.isVoteSourceType(iJ) && GC.getGameINLINE().isDiploVote((VoteSourceTypes)iJ))
				{
					szBuffer.append(NEWLINE);
					szBuffer.append(gDLL->getText("TXT_KEY_LAW_FORBIDS", GC.getVoteSourceInfo((VoteSourceTypes)iJ).getTextKeyWide(), kVote.getTextKeyWide()));
					return;
				}
			}
		}
	}
}
