// CvPresences.cpp (added by Trait Workshop)
//
// Presences of the promotions: what a unit does while it is on the plot of a city. Each Presence names the owner of the city
// (CityOwner: OWN for a city of the team of the unit, FOREIGN for one of another team at peace, ENEMY for one of a team at war) and
// may have a CityCondition (bCapital and so on, for the city as its owner sees it). The effects:
//   iMilitaryProductionModifier: % to the military units that the city builds (CvCity::getProductionModifier)
//   iCombatPercent, iRange: % to the strength of the units of the team of the unit up to iRange plots away from the city
//     (CvUnit::getConditionalCombatPercent)
//   iCityAttackPercent: % to the units of the team of the unit that attack the city (CvUnit::maxCombatStr)
//   iAttitudeTurns, iMaxAttitude, iAttitudeDecayTurns: every iAttitudeTurns turns the owner of the city likes the owner of the unit
//     one point more, up to iMaxAttitude. When the unit is gone, one point is lost every iAttitudeDecayTurns turns
//     (CvPlayer::updatePresenceAttitudes at the start of the turn of the owner of the city; kept and saved there)
//   bRevealWarPlans, bRevealHiddenAttitude: as Reveal of the traits, for the owner of the city only
//   bAlwaysTalks: the AI that owns the city never refuses to talk to the owner of the unit (CvPlayerAI::AI_isWillingToTalk)
// The values of several units and promotions are added up. The turns are those of the normal speed (iGrowthPercent of the speed).
// The AI sends a unit that cannot fight where its presences are worth most (CvUnitAI::AI_presenceMove).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvMap.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvUnitAI.h"
#include "CvSelectionGroup.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"
#include "CvXMLLoadUtility.h"
#include "CvInfosReadUtils.h"
#include "CvGameTextMgr.h"
#include "CvGameTextMgrUtils.h"
#include "CvGameCoreUtils.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLXMLIFaceBase.h"

// The attitude in parts of a point, so that the steps of any number of turns add up
#define PRESENCE_ATTITUDE_SCALE (10000)


// --- CvPresence

static const char* const aszPresenceOwners[NUM_PRESENCE_OWNER_TYPES] = { "OWN", "FOREIGN", "ENEMY" };

CvPresence::CvPresence() :
iCityOwner(NO_PRESENCE_OWNER),
iMilitaryProductionModifier(0),
iCombatPercent(0),
iRange(0),
iCityAttackPercent(0),
iAttitudeTurns(0),
iMaxAttitude(-1),
iAttitudeDecayTurns(0),
bRevealWarPlans(false),
bRevealHiddenAttitude(false),
bAlwaysTalks(false)
{
}

// The node Presence. False, with a message, when CityOwner is not one of the names
bool CvPresence::read(CvXMLLoadUtility* pXML, const char* szPromotion)
{
	CvString szOwner;
	char szMessage[512];
	int iI;

	pXML->GetChildXmlValByName(szOwner, "CityOwner");
	for (iI = 0; iI < NUM_PRESENCE_OWNER_TYPES; iI++)
	{
		if (szOwner == aszPresenceOwners[iI])
		{
			iCityOwner = iI;
		}
	}

	kCityCondition.read(pXML);
	pXML->GetChildXmlValByName(&iMilitaryProductionModifier, "iMilitaryProductionModifier");
	pXML->GetChildXmlValByName(&iCombatPercent, "iCombatPercent");
	pXML->GetChildXmlValByName(&iRange, "iRange");
	pXML->GetChildXmlValByName(&iCityAttackPercent, "iCityAttackPercent");
	pXML->GetChildXmlValByName(&iAttitudeTurns, "iAttitudeTurns");
	pXML->GetChildXmlValByName(&iMaxAttitude, "iMaxAttitude", -1);
	pXML->GetChildXmlValByName(&iAttitudeDecayTurns, "iAttitudeDecayTurns");
	pXML->GetChildXmlValByName(&bRevealWarPlans, "bRevealWarPlans");
	pXML->GetChildXmlValByName(&bRevealHiddenAttitude, "bRevealHiddenAttitude");
	pXML->GetChildXmlValByName(&bAlwaysTalks, "bAlwaysTalks");

	if (iCityOwner == NO_PRESENCE_OWNER)
	{
		sprintf(szMessage, "CityOwner %s in Presences of %s in CIV4PromotionInfos.xml is not OWN, FOREIGN or ENEMY", szOwner.GetCString(), szPromotion);
		gDLL->MessageBox(szMessage, "XML Error");
		return false;
	}

	return true;
}

template <class T> static void streamValue(FDataStreamBase* pStream, bool bWrite, T& value)
{
	if (bWrite)
	{
		pStream->Write(value);
	}
	else
	{
		pStream->Read(&value);
	}
}

// For the cache of the promotions
void CvPresence::stream(FDataStreamBase* pStream, bool bWrite)
{
	streamValue(pStream, bWrite, iCityOwner);
	streamValue(pStream, bWrite, kCityCondition.bCapital);
	streamValue(pStream, bWrite, kCityCondition.bCoastal);
	streamValue(pStream, bWrite, kCityCondition.bFreshWater);
	streamValue(pStream, bWrite, kCityCondition.bRiver);
	streamValue(pStream, bWrite, kCityCondition.bFormerCapital);
	streamValue(pStream, bWrite, kCityCondition.bHills);
	streamValue(pStream, bWrite, kCityCondition.bOverseas);
	streamValue(pStream, bWrite, kCityCondition.bConquered);
	streamValue(pStream, bWrite, kCityCondition.bStateReligion);
	streamValue(pStream, bWrite, kCityCondition.iMinPopulation);
	streamValue(pStream, bWrite, kCityCondition.iMaxPopulation);
	streamValue(pStream, bWrite, kCityCondition.iMinReligions);
	streamValue(pStream, bWrite, iMilitaryProductionModifier);
	streamValue(pStream, bWrite, iCombatPercent);
	streamValue(pStream, bWrite, iRange);
	streamValue(pStream, bWrite, iCityAttackPercent);
	streamValue(pStream, bWrite, iAttitudeTurns);
	streamValue(pStream, bWrite, iMaxAttitude);
	streamValue(pStream, bWrite, iAttitudeDecayTurns);
	streamValue(pStream, bWrite, bRevealWarPlans);
	streamValue(pStream, bWrite, bRevealHiddenAttitude);
	streamValue(pStream, bWrite, bAlwaysTalks);
}

// If it works for a unit of eTeam on the plot of the city
bool CvPresence::isActive(TeamTypes eTeam, const CvCity* pCity) const
{
	bool bOwn = (eTeam == pCity->getTeam());

	switch (iCityOwner)
	{
	case PRESENCE_OWN:
		if (!bOwn)
		{
			return false;
		}
		break;
	case PRESENCE_FOREIGN:
		if (bOwn || atWar(eTeam, pCity->getTeam()))
		{
			return false;
		}
		break;
	case PRESENCE_ENEMY:
		if (bOwn || !atWar(eTeam, pCity->getTeam()))
		{
			return false;
		}
		break;
	default:
		return false;
	}

	return pCity->isCityConditionMet(kCityCondition);
}


// --- CvPromotionInfo

void CvPromotionInfo::readPresences(CvXMLLoadUtility* pXML)
{
	m_aPresences.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Presences"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Presence"))
		{
			do
			{
				CvPresence kPresence;

				if (kPresence.read(pXML, getType()))
				{
					m_aPresences.push_back(kPresence);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "Presence"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvPromotionInfo::readPresences(FDataStreamBase* pStream)
{
	int iNum = 0;
	int iI;

	pStream->Read(&iNum);
	m_aPresences.clear();
	m_aPresences.resize(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		m_aPresences[iI].stream(pStream, false);
	}
}

void CvPromotionInfo::writePresences(FDataStreamBase* pStream)
{
	int iI;

	pStream->Write((int)m_aPresences.size());
	for (iI = 0; iI < (int)m_aPresences.size(); iI++)
	{
		m_aPresences[iI].stream(pStream, true);
	}
}

int CvPromotionInfo::getNumPresences() const
{
	return (int)m_aPresences.size();
}

const CvPresence& CvPromotionInfo::getPresence(int iIndex) const
{
	return m_aPresences[iIndex];
}

bool CvPromotionInfo::isPresence() const
{
	return !m_aPresences.empty();
}


// --- The sums

// One value of the presences of the unit that work in the city. iDistance: only those with iRange this far (0 for the city itself)
template <class T> static int sumUnitPresences(const CvUnit* pUnit, const CvCity* pCity, T CvPresence::*pValue, int iDistance)
{
	int iSum = 0;
	int iI, iJ;

	if (!pUnit->hasPresences())
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		const CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);

		if (kPromotion.isPresence() && pUnit->isHasPromotion((PromotionTypes)iI))
		{
			for (iJ = 0; iJ < kPromotion.getNumPresences(); iJ++)
			{
				const CvPresence& kPresence = kPromotion.getPresence(iJ);

				if (kPresence.*pValue && (iDistance <= 0 || iDistance <= kPresence.iRange) && kPresence.isActive(pUnit->getTeam(), pCity))
				{
					iSum += (int)(kPresence.*pValue);
				}
			}
		}
	}

	return iSum;
}

// The same for the units on the plot of the city, those of eTeam, or only those of ePlayer
template <class T> static int sumCityPresences(const CvCity* pCity, TeamTypes eTeam, PlayerTypes ePlayer, T CvPresence::*pValue, int iDistance = 0)
{
	CLLNode<IDInfo>* pUnitNode = pCity->plot()->headUnitNode();
	CvUnit* pLoopUnit;
	int iSum = 0;

	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pCity->plot()->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && ((ePlayer != NO_PLAYER) ? (pLoopUnit->getOwnerINLINE() == ePlayer) : (pLoopUnit->getTeam() == eTeam)))
		{
			iSum += sumUnitPresences(pLoopUnit, pCity, pValue, iDistance);
		}
	}

	return iSum;
}

// The largest iRange with iCombatPercent of all the promotions, -1 when there is none. The infos do not change after the start
static int getMaxPresenceRange()
{
	static int iMaxRange = MIN_INT;
	int iI, iJ;

	if (iMaxRange == MIN_INT)
	{
		iMaxRange = -1;
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			const CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);

			for (iJ = 0; iJ < kPromotion.getNumPresences(); iJ++)
			{
				if (kPromotion.getPresence(iJ).iCombatPercent != 0)
				{
					iMaxRange = std::max(iMaxRange, kPromotion.getPresence(iJ).iRange);
				}
			}
		}
	}

	return iMaxRange;
}

bool CvUnit::hasPresences() const
{
	return (m_iPresenceCount > 0);
}

// The turns of the tags are those of the normal speed
int getPresenceTurns(int iTurns)
{
	return std::max(1, iTurns * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent() / 100);
}


// --- The effects

int CvCity::getPresenceMilitaryProductionModifier() const
{
	return sumCityPresences(this, getTeam(), NO_PLAYER, &CvPresence::iMilitaryProductionModifier);
}

// From the cities around the plot of this unit
int CvUnit::getPresenceCombatPercent() const
{
	CvPlot* pLoopPlot;
	CvCity* pCity;
	int iRange = getMaxPresenceRange();
	int iPercent = 0;
	int iDX, iDY;

	if (iRange < 0 || plot() == NULL)
	{
		return 0;
	}

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
			pCity = ((pLoopPlot != NULL) ? pLoopPlot->getPlotCity() : NULL);

			if (pCity != NULL)
			{
				iPercent += sumCityPresences(pCity, getTeam(), NO_PLAYER, &CvPresence::iCombatPercent, plotDistance(getX_INLINE(), getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()));
			}
		}
	}

	return iPercent;
}

// When this unit attacks the city
int CvUnit::getPresenceCityAttackPercent(const CvCity* pCity) const
{
	return ((pCity != NULL) ? sumCityPresences(pCity, getTeam(), NO_PLAYER, &CvPresence::iCityAttackPercent) : 0);
}

// If a unit of eOwner in one of the cities of this player has a presence with the flag
bool CvPlayer::hasPresenceOf(PlayerTypes eOwner, bool CvPresence::*pbFlag) const
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (sumCityPresences(pLoopCity, NO_TEAM, eOwner, pbFlag) > 0)
		{
			return true;
		}
	}

	return false;
}

// What this player thinks of ePlayer for the units that stay, or stayed, in its cities
int CvPlayer::getPresenceAttitude(PlayerTypes ePlayer) const
{
	return ((ePlayer >= 0 && ePlayer < MAX_PLAYERS) ? m_aiPresenceAttitude[ePlayer] / PRESENCE_ATTITUDE_SCALE : 0);
}

// At the start of the turn. The units of one player add up, and the highest iMaxAttitude counts. A point of the presence is never
// taken away while a unit stays, also when the limit is lower now. The pace at which it fades is the one of the last stay
void CvPlayer::updatePresenceAttitudes()
{
	CLLNode<IDInfo>* pUnitNode;
	CvCity* pLoopCity;
	CvUnit* pLoopUnit;
	int aiGain[MAX_PLAYERS];
	int aiMax[MAX_PLAYERS];
	int aiDecay[MAX_PLAYERS];
	int iLoop;
	int iI, iJ;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		aiGain[iI] = 0;
		aiMax[iI] = 0;
		aiDecay[iI] = 0;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pUnitNode = pLoopCity->plot()->headUnitNode();
		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopCity->plot()->nextUnitNode(pUnitNode);

			if (pLoopUnit == NULL || !pLoopUnit->hasPresences() || pLoopUnit->getOwnerINLINE() == getID())
			{
				continue;
			}

			for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
			{
				const CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);

				if (!kPromotion.isPresence() || !pLoopUnit->isHasPromotion((PromotionTypes)iI))
				{
					continue;
				}

				for (iJ = 0; iJ < kPromotion.getNumPresences(); iJ++)
				{
					const CvPresence& kPresence = kPromotion.getPresence(iJ);

					if (kPresence.iAttitudeTurns > 0 && kPresence.isActive(pLoopUnit->getTeam(), pLoopCity))
					{
						PlayerTypes eOwner = pLoopUnit->getOwnerINLINE();
						int iTurns = getPresenceTurns(kPresence.iAttitudeTurns);

						aiGain[eOwner] += (PRESENCE_ATTITUDE_SCALE + iTurns - 1) / iTurns;
						aiMax[eOwner] = std::max(aiMax[eOwner], (kPresence.iMaxAttitude < 0) ? MAX_INT / PRESENCE_ATTITUDE_SCALE : kPresence.iMaxAttitude);
						if (kPresence.iAttitudeDecayTurns > 0)
						{
							iTurns = getPresenceTurns(kPresence.iAttitudeDecayTurns);
							aiDecay[eOwner] = std::max(aiDecay[eOwner], (PRESENCE_ATTITUDE_SCALE + iTurns - 1) / iTurns);
						}
					}
				}
			}
		}
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (aiGain[iI] > 0)
		{
			m_aiPresenceAttitude[iI] = std::max(m_aiPresenceAttitude[iI], std::min(m_aiPresenceAttitude[iI] + aiGain[iI], aiMax[iI] * PRESENCE_ATTITUDE_SCALE));
			m_aiPresenceAttitudeDecay[iI] = aiDecay[iI];
		}
		else if (m_aiPresenceAttitude[iI] > 0)
		{
			m_aiPresenceAttitude[iI] = std::max(0, m_aiPresenceAttitude[iI] - m_aiPresenceAttitudeDecay[iI]);
		}
	}
}


// --- CvGameTextMgr

// parsePromotionHelp: for each Presence the city, then a line for each effect
void CvGameTextMgr::parsePresencesHelp(CvWStringBuffer& szBuffer, PromotionTypes ePromotion, const wchar* pcNewline)
{
	static const char* const aszOwnerTexts[NUM_PRESENCE_OWNER_TYPES] = { "TXT_KEY_PROMOTION_PRESENCE_OWN", "TXT_KEY_PROMOTION_PRESENCE_FOREIGN", "TXT_KEY_PROMOTION_PRESENCE_ENEMY" };
	const CvPromotionInfo& kPromotion = GC.getPromotionInfo(ePromotion);
	std::vector<CvWString> aszLines;
	int iI, iJ;

	for (iI = 0; iI < kPromotion.getNumPresences(); iI++)
	{
		const CvPresence& kPresence = kPromotion.getPresence(iI);

		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText(aszOwnerTexts[kPresence.iCityOwner]));
		if (!kPresence.kCityCondition.isEmpty())
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_CONDITION", getCityConditionNames(kPresence.kCityCondition).GetCString()));
		}

		aszLines.clear();
		if (kPresence.iMilitaryProductionModifier != 0)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_MILITARY_PRODUCTION", kPresence.iMilitaryProductionModifier));
		}
		if (kPresence.iCombatPercent != 0)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_COMBAT", kPresence.iCombatPercent, kPresence.iRange));
		}
		if (kPresence.iCityAttackPercent != 0)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_CITY_ATTACK", kPresence.iCityAttackPercent));
		}
		if (kPresence.iAttitudeTurns > 0)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_ATTITUDE", getPresenceTurns(kPresence.iAttitudeTurns)));
			if (kPresence.iMaxAttitude >= 0)
			{
				aszLines.back() += gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_ATTITUDE_MAX", kPresence.iMaxAttitude);
			}
			if (kPresence.iAttitudeDecayTurns > 0)
			{
				aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_ATTITUDE_DECAY", getPresenceTurns(kPresence.iAttitudeDecayTurns)));
			}
		}
		if (kPresence.bRevealWarPlans)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_WAR_PLANS"));
		}
		if (kPresence.bRevealHiddenAttitude)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_HIDDEN_ATTITUDE"));
		}
		if (kPresence.bAlwaysTalks)
		{
			aszLines.push_back(gDLL->getText("TXT_KEY_PROMOTION_PRESENCE_ALWAYS_TALKS"));
		}

		for (iJ = 0; iJ < (int)aszLines.size(); iJ++)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(L"  ");
			szBuffer.append(aszLines[iJ]);
		}
	}
}


// --- AI

// What a promotion with Presences is worth to an AI, for AI_promotionValue. The AI has no use for what Reveal shows. In peace the
// presences in the cities of enemies can wait
int CvUnitAI::AI_presencePromotionValue(PromotionTypes ePromotion) const
{
	const CvPromotionInfo& kPromotion = GC.getPromotionInfo(ePromotion);
	bool bWar = (GET_TEAM(getTeam()).getAnyWarPlanCount(true) > 0);
	int iValue = 0;
	int iPresenceValue;
	int iI;

	for (iI = 0; iI < kPromotion.getNumPresences(); iI++)
	{
		const CvPresence& kPresence = kPromotion.getPresence(iI);

		iPresenceValue = kPresence.iMilitaryProductionModifier;
		iPresenceValue += kPresence.iCombatPercent * 2;
		iPresenceValue += kPresence.iCityAttackPercent * 3;
		iPresenceValue += ((kPresence.iAttitudeTurns > 0) ? 20 : 0);
		iPresenceValue += (kPresence.bAlwaysTalks ? 15 : 0);
		iPresenceValue += ((kPresence.bRevealWarPlans || kPresence.bRevealHiddenAttitude) ? 1 : 0);

		iValue += ((kPresence.iCityOwner == PRESENCE_ENEMY && !bWar) ? iPresenceValue / 4 : iPresenceValue);
	}

	return iValue;
}

// What the presences of this unit are worth in the city now, 0 when none of them works there
int CvUnitAI::AI_presenceCityValue(CvCity* pCity) const
{
	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	CvPlayerAI& kCityOwner = GET_PLAYER(pCity->getOwnerINLINE());
	TeamTypes eCityTeam = pCity->getTeam();
	int iValue = 0;
	int iTemp;

	iTemp = sumUnitPresences(this, pCity, &CvPresence::iMilitaryProductionModifier, 0);
	if (iTemp > 0)
	{
		iTemp *= pCity->getBaseYieldRate(YIELD_PRODUCTION);
		iValue += iTemp / ((GET_TEAM(getTeam()).getAnyWarPlanCount(true) > 0) ? 5 : 15);
	}

	// Worth something only where there is, or may soon be, a fight
	iTemp = sumUnitPresences(this, pCity, &CvPresence::iCombatPercent, 0);
	if (iTemp > 0)
	{
		iValue += iTemp * ((kOwner.AI_getPlotDanger(pCity->plot(), 3) > 0) ? 20 : 1);
	}

	iTemp = sumUnitPresences(this, pCity, &CvPresence::iCityAttackPercent, 0);
	if (iTemp > 0)
	{
		iValue += iTemp * ((kOwner.AI_adjacentPotentialAttackers(pCity->plot()) > 0) ? 30 : ((pCity->area()->getTargetCity(getOwnerINLINE()) == pCity) ? 10 : 1));
	}

	// The attitude of a human does not change, and a friend does not need it
	if (!kCityOwner.isHuman() && sumUnitPresences(this, pCity, &CvPresence::iAttitudeTurns, 0) > 0)
	{
		iValue += 20 + 20 * std::max(0, ATTITUDE_FRIENDLY - kCityOwner.AI_getAttitude(getOwnerINLINE()));
	}

	// To end a war that costs more than it brings
	if (!kCityOwner.isHuman() && sumUnitPresences(this, pCity, &CvPresence::bAlwaysTalks, 0) > 0 && atWar(getTeam(), eCityTeam))
	{
		iValue += ((GET_TEAM(getTeam()).AI_endWarVal(eCityTeam) > GET_TEAM(eCityTeam).AI_endWarVal(getTeam())) ? 200 : 5);
	}

	return iValue;
}

// From AI_update, before the move of the unit AI: a unit that cannot fight goes to the city where its presences are worth most, and
// stays there. True if the unit has its mission. A city farther away is worth less, and the city it is in a half more, so that it
// does not wander about
bool CvUnitAI::AI_presenceMove()
{
	CvCity* pLoopCity;
	CvPlot* pBestPlot = NULL;
	CvPlot* pBestMovePlot = NULL;
	int iBestValue = 0;
	int iPathTurns;
	int iValue;
	int iLoop;
	int iI;

	if (!hasPresences() || canFight())
	{
		return false;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (!GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			continue;
		}

		for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
		{
			if (!pLoopCity->plot()->isRevealed(getTeam(), false))
			{
				continue;
			}

			iValue = AI_presenceCityValue(pLoopCity) * 100;
			if (iValue <= 0)
			{
				continue;
			}

			if (atPlot(pLoopCity->plot()))
			{
				iPathTurns = 0;
				iValue = iValue * 3 / 2;
			}
			else if (iValue <= iBestValue || !generatePath(pLoopCity->plot(), MOVE_IGNORE_DANGER, true, &iPathTurns))
			{
				continue;
			}

			iValue = iValue * 10 / (10 + iPathTurns);
			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestPlot = pLoopCity->plot();
				pBestMovePlot = (atPlot(pBestPlot) ? pBestPlot : getPathEndTurnPlot());
			}
		}
	}

	if (pBestPlot == NULL || pBestMovePlot == NULL || atPlot(pBestMovePlot))
	{
		if (pBestPlot == NULL && !plot()->isCity(true, getTeam()))
		{
			return false;	// nothing to do: the unit AI brings it home
		}

		getGroup()->pushMission(MISSION_SKIP);
		return true;
	}

	getGroup()->pushMission(MISSION_MOVE_TO, pBestMovePlot->getX_INLINE(), pBestMovePlot->getY_INLINE(), MOVE_IGNORE_DANGER);
	return true;
}
