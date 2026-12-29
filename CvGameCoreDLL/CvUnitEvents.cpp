// CvUnitEvents.cpp (added by Trait Workshop)
//
// The events of the unit types and the promotions (see CvUnitEvents.h): the hooks and the Actions of an info (CvUnitEvents), and
// the functions of CvUnit that run them.

#include "CvGameCoreDLL.h"
#include "CvUnitEvents.h"
#include "CvUnit.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"
#include "CvXMLLoadUtility.h"
#include "FDataStreamBase.h"

static const char* g_aszUnitEventTags[NUM_UNIT_EVENT_TYPES] =
{
#define UNIT_EVENT_TAG(eName, szTag) szTag,
	UNIT_EVENT_LIST(UNIT_EVENT_TAG)
#undef UNIT_EVENT_TAG
};

// The name of the event for the Actions: the tag without "Py"
static const char* getUnitEventWhen(UnitEventTypes eEvent)
{
	return g_aszUnitEventTags[eEvent] + strlen("Py");
}

// --- CvUnitEvents

CvUnitEvents::CvUnitEvents() : m_iEvents(0), m_bMoveStop(false)
{
}

void CvUnitEvents::read(CvXMLLoadUtility* pXML)
{
	int iI;

	for (iI = 0; iI < NUM_UNIT_EVENT_TYPES; iI++)
	{
		pXML->GetChildXmlValByName(m_aszPython[iI], g_aszUnitEventTags[iI]);
	}
	m_kActions.read(pXML);
	updateEvents();
}

void CvUnitEvents::read(FDataStreamBase* pStream, int iActionVersion)
{
	int iNum = 0;
	int iI;

	pStream->Read(&iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		CvString szExpression;

		pStream->ReadString(szExpression);
		if (iI < NUM_UNIT_EVENT_TYPES)
		{
			m_aszPython[iI] = szExpression;
		}
	}
	m_kActions.read(pStream, iActionVersion);
	updateEvents();
}

void CvUnitEvents::write(FDataStreamBase* pStream) const
{
	int iI;

	pStream->Write((int)NUM_UNIT_EVENT_TYPES);
	for (iI = 0; iI < NUM_UNIT_EVENT_TYPES; iI++)
	{
		pStream->WriteString(m_aszPython[iI]);
	}
	m_kActions.write(pStream);
}

void CvUnitEvents::setPython(UnitEventTypes eEvent, const CvString& szExpression)
{
	m_aszPython[eEvent] = szExpression;
	updateEvents();
}

void CvUnitEvents::resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner)
{
	m_kActions.resolveTypes(eOwner, iInfo, szOwner);
	updateEvents();
}

void CvUnitEvents::updateEvents()
{
	int iI;

	m_iEvents = 0;
	m_bMoveStop = m_kActions.hasMoveStop();
	for (iI = 0; iI < NUM_UNIT_EVENT_TYPES; iI++)
	{
		if (!m_aszPython[iI].empty() || m_kActions.hasEvent(getUnitEventWhen((UnitEventTypes)iI)))
		{
			m_iEvents |= (1 << iI);
		}
	}
}

bool CvUnitEvents::has(UnitEventTypes eEvent) const
{
	return ((m_iEvents & (1 << eEvent)) != 0);
}

bool CvUnitEvents::hasMoveStop() const
{
	return m_bMoveStop;
}

bool CvUnitEvents::isMoveStop(CvUnit* pUnit, CvPlot* pPlot) const
{
	return (m_bMoveStop && m_kActions.isMoveStop(pUnit, pPlot));
}

const char* CvUnitEvents::getPython(UnitEventTypes eEvent) const
{
	return m_aszPython[eEvent].GetCString();
}

const char* CvUnitEvents::getPythonByTag(const char* szTag) const
{
	int iI;

	for (iI = 0; iI < NUM_UNIT_EVENT_TYPES; iI++)
	{
		if (strcmp(szTag, g_aszUnitEventTags[iI]) == 0)
		{
			return getPython((UnitEventTypes)iI);
		}
	}

	return "";
}

const CvActionList& CvUnitEvents::getActions() const
{
	return m_kActions;
}

void CvUnitEvents::doEvent(CvUnit* pUnit, ActionOwnerTypes eOwner, int iInfo, UnitEventTypes eEvent, const CvTraitHookArgs& kArgs) const
{
	CvPlayer& kPlayer = GET_PLAYER(pUnit->getOwnerINLINE());
	IDInfo kUnit = pUnit->getIDInfo();

	m_kActions.doActions(kPlayer, eOwner, iInfo, getUnitEventWhen(eEvent), kArgs);

	// The Python of an Action may have removed the unit
	if (!m_aszPython[eEvent].empty() && getUnit(kUnit) == pUnit)
	{
		kPlayer.evalHookPython(eOwner, iInfo, g_aszUnitEventTags[eEvent], getPython(eEvent), kArgs, false);
	}
}

// --- CvUnit

CvActionRecordList& CvUnit::getActionRecords()
{
	return m_kActionRecords;
}

const CvActionRecordList& CvUnit::getActionRecords() const
{
	return m_kActionRecords;
}

// An event of the unit: that of its type, then those of its promotions. kArgs: the unit, then the arguments of the event
// (UNIT_HOOK_ARGUMENTS of CvHookInterface.py). paePromotions: these promotions instead of all the unit has. Nothing more happens
// when the unit is about to die (a hook may not remove a unit at once: pUnit.kill(True, -1) or bKillUnit of an Action). Not for the
// player watching in the AI observe mode, whose units all go when it starts: what they leave behind would stay with that player
void CvUnit::doUnitEvent(UnitEventTypes eEvent, const CvTraitHookArgs& kArgs, const std::vector<PromotionTypes>* paePromotions)
{
	std::vector<PromotionTypes> aePromotions;
	IDInfo kUnit = getIDInfo();
	int iOldExperience = getExperience();
	int iI;

	if (isDelayedDeath() || GET_PLAYER(getOwnerINLINE()).isObserver())
	{
		return;
	}

	if (paePromotions == NULL)
	{
		getEventPromotions(eEvent, aePromotions);
		paePromotions = &aePromotions;
	}

	if (getUnitInfo().getEvents().has(eEvent))
	{
		getUnitInfo().getEvents().doEvent(this, ACTION_OWNER_UNIT, getUnitType(), eEvent, kArgs);
	}

	for (iI = 0; iI < (int)paePromotions->size(); iI++)
	{
		const CvUnitEvents& kEvents = GC.getPromotionInfo((*paePromotions)[iI]).getEvents();

		if (getUnit(kUnit) != this || isDelayedDeath())
		{
			return;
		}
		if (kEvents.has(eEvent))
		{
			kEvents.doEvent(this, ACTION_OWNER_PROMOTION, (*paePromotions)[iI], eEvent, kArgs);
		}
	}

	if (getUnit(kUnit) == this && getExperience() != iOldExperience)
	{
		testPromotionReady();
	}
}

// The promotions of the unit that have the event
void CvUnit::getEventPromotions(UnitEventTypes eEvent, std::vector<PromotionTypes>& aePromotions) const
{
	int iI;

	aePromotions.clear();
	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (isHasPromotion((PromotionTypes)iI) && GC.getPromotionInfo((PromotionTypes)iI).getEvents().has(eEvent))
		{
			aePromotions.push_back((PromotionTypes)iI);
		}
	}
}

// OnCombatWin and OnCombatLoss after a normal combat. this is the attacker. Both units still exist, and the loser is killed
// afterwards. Nothing when both survive (OnWithdraw). The promotions are those the units had in the combat (getEventPromotions
// before doCombatPromotions)
void CvUnit::doCombatEvents(CvUnit* pDefender, const std::vector<PromotionTypes>& aeAttackerPromotions, const std::vector<PromotionTypes>& aeDefenderPromotions)
{
	if (pDefender->isDead() && !isDead())
	{
		doUnitEvent(UNIT_EVENT_COMBAT_WIN, CvTraitHookArgs().addUnit(this).addUnit(pDefender).addInt(1), &aeAttackerPromotions);
		pDefender->doUnitEvent(UNIT_EVENT_COMBAT_LOSS, CvTraitHookArgs().addUnit(pDefender).addUnit(this).addInt(0), &aeDefenderPromotions);
	}
	else if (isDead() && !pDefender->isDead())
	{
		pDefender->doUnitEvent(UNIT_EVENT_COMBAT_WIN, CvTraitHookArgs().addUnit(pDefender).addUnit(this).addInt(0), &aeDefenderPromotions);
		doUnitEvent(UNIT_EVENT_COMBAT_LOSS, CvTraitHookArgs().addUnit(this).addUnit(pDefender).addInt(1), &aeAttackerPromotions);
	}
}

// OnPromoted: the unit gained the promotion in the game, not while it is made or replaces another unit. Of the promotions, only the
// one gained
void CvUnit::doPromotedEvent(PromotionTypes ePromotion)
{
	if (!m_bInSetup && !s_bReplacingUnit && !gDLL->GetWorldBuilderMode())
	{
		std::vector<PromotionTypes> aePromotions(1, ePromotion);

		doUnitEvent(UNIT_EVENT_PROMOTED, CvTraitHookArgs().addUnit(this).addInt(ePromotion), &aePromotions);
	}
}

// OnImprovementBuilt: the unit finished an improvement or a route (not when it only removed a feature). Then OnBuilt of the improvement.
// False if an Action removed the unit
bool CvUnit::doImprovementBuiltEvent(BuildTypes eBuild, CvPlot* pPlot)
{
	ImprovementTypes eImprovement = (ImprovementTypes)GC.getBuildInfo(eBuild).getImprovement();
	RouteTypes eRoute = (RouteTypes)GC.getBuildInfo(eBuild).getRoute();
	IDInfo kUnit = getIDInfo();
	PlayerTypes eOwner = getOwnerINLINE();

	if (eImprovement != NO_IMPROVEMENT || eRoute != NO_ROUTE)
	{
		doUnitEvent(UNIT_EVENT_IMPROVEMENT_BUILT, CvTraitHookArgs().addUnit(this).addPlot(pPlot).addInt(eImprovement).addInt(eRoute));
		if (eImprovement != NO_IMPROVEMENT && ::getUnit(kUnit) == this)
		{
			GET_PLAYER(eOwner).doImprovementEvent(eImprovement, IMPROVEMENT_EVENT_BUILT, this, pPlot, NO_PLAYER);
		}
	}

	return (::getUnit(kUnit) == this);
}

// OnCityCaptured: the unit moved into the city of eOldOwner and took it (NO_PLAYER: it took none). Not when the city is gone (razed
// at once) or went to another player
void CvUnit::doCityCapturedEvent(PlayerTypes eOldOwner)
{
	CvCity* pCity = ((eOldOwner != NO_PLAYER && plot() != NULL) ? plot()->getPlotCity() : NULL);

	if (pCity != NULL && pCity->getOwnerINLINE() == getOwnerINLINE())
	{
		doUnitEvent(UNIT_EVENT_CITY_CAPTURED, CvTraitHookArgs().addUnit(this).addCity(pCity).addInt(eOldOwner));
	}
}

// OnSpreadReligion / OnSpreadCorporation: the unit spread the religion (the corporation) to the city it is in, so the city has it now.
// Nothing if the attempt failed. They run before the unit is used up. False if an Action removed the unit
bool CvUnit::doSpreadReligionEvent(CvCity* pCity, ReligionTypes eReligion)
{
	IDInfo kUnit = getIDInfo();

	if (pCity != NULL && pCity->isHasReligion(eReligion))
	{
		doUnitEvent(UNIT_EVENT_SPREAD_RELIGION, CvTraitHookArgs().addUnit(this).addCity(pCity).addInt(eReligion));
	}

	return (::getUnit(kUnit) == this);
}

bool CvUnit::doSpreadCorporationEvent(CvCity* pCity, CorporationTypes eCorporation)
{
	IDInfo kUnit = getIDInfo();

	if (pCity != NULL && pCity->isHasCorporation(eCorporation))
	{
		doUnitEvent(UNIT_EVENT_SPREAD_CORPORATION, CvTraitHookArgs().addUnit(this).addCity(pCity).addInt(eCorporation));
	}

	return (::getUnit(kUnit) == this);
}

// The unit stops for sure when it enters pPlot: an Action of OnMove with bFinishMoves of its type or one of its promotions whose
// conditions hold (CvActionList::isMoveStop). The path of the unit counts the move as one that uses all its moves, so the path that
// is shown ends the turn where the unit will. Not for an air unit: OnMove is not called for it
bool CvUnit::isMoveStopAt(CvPlot* pPlot)
{
	int iI;

	if ((!getUnitInfo().getEvents().hasMoveStop() && m_iMoveStopCount <= 0) || getDomainType() == DOMAIN_AIR)
	{
		return false;
	}

	if (getUnitInfo().getEvents().isMoveStop(this, pPlot))
	{
		return true;
	}

	if (m_iMoveStopCount > 0)
	{
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (isHasPromotion((PromotionTypes)iI) && GC.getPromotionInfo((PromotionTypes)iI).getEvents().isMoveStop(this, pPlot))
			{
				return true;
			}
		}
	}

	return false;
}
