// CvSpells.cpp (added by Trait Workshop)
//
// The spells of the units (as the spells of FFH2; the info class is in CvSpellInfo.cpp): whether a unit can cast a spell
// (CvUnit::canCast) and what the spell does (CvUnit::cast), the delayed spells, the units that last for some turns
// (CvUnit::getDuration), the AI that chooses the spells (CvUnitAI::AI_chooseSpell, CvPlayerAI::AI_doSpells) and the help
// text of a spell (CvGameTextMgr::parseSpellHelp).

#include "CvGameCoreDLL.h"
#include "CvUnit.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CyUnit.h"
#include "CyArgsList.h"
#include "CyPlot.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvEventReporter.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CvPopupInfo.h"
#include "CvArtFileMgr.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvDLLPlotBuilderIFaceBase.h"
#include "CvDLLFlagEntityIFaceBase.h"
#include "CvUnitAI.h"
#include "FAStarNode.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CvGameTextMgr.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvXMLLoadUtility.h"
#include "CvSelectionGroup.h"
#include "CvGameTextMgrUtils.h"

// Spells (added by Trait Workshop, same as FFH2). The checks before bDisplayWhenDisabled decide whether the unit has the
// spell at all; a spell with bDisplayWhenDisabled is then shown as a disabled button when the later checks fail.
bool CvUnit::canCast(int spell, bool bTestVisible)
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	bool bValid;

	if (spell < 0 || spell >= GC.getNumSpellInfos())
	{
		return false;
	}

	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	CvPlot* pPlot = plot();
	CvCity* pCity = pPlot->getPlotCity();

	if (getImmobileTimer() > 0)
	{
		return false;
	}

	// Law/bNoHiddenNationality of the votes (CvLaws.cpp)
	if (GC.getGameINLINE().isNoHiddenNationality() && kSpell.isAddHiddenNationality())
	{
		return false;
	}

	// The AI casts only the spells with bAllowAI (FFH2)
	if (!isHuman())
	{
		if (!kSpell.isAllowAI())
		{
			return false;
		}
	}

	if (kSpell.getPromotionPrereq1() != NO_PROMOTION)
	{
		if (!isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq1()))
		{
			return false;
		}
	}

	if (kSpell.getPromotionPrereq2() != NO_PROMOTION)
	{
		if (!isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq2()))
		{
			return false;
		}
	}

	if (kSpell.getUnitClassPrereq() != NO_UNITCLASS)
	{
		if (getUnitClassType() != (UnitClassTypes)kSpell.getUnitClassPrereq())
		{
			return false;
		}
	}

	if (kSpell.getUnitPrereq() != NO_UNIT)
	{
		if (getUnitType() != (UnitTypes)kSpell.getUnitPrereq())
		{
			return false;
		}
	}

	if (kSpell.getUnitCombatPrereq() != NO_UNITCOMBAT)
	{
		if (getUnitCombatType() != (UnitCombatTypes)kSpell.getUnitCombatPrereq())
		{
			return false;
		}
	}

	if (kSpell.getBuildingPrereq() != NO_BUILDING)
	{
		if (pCity == NULL)
		{
			return false;
		}

		if (pCity->getNumBuilding((BuildingTypes)kSpell.getBuildingPrereq()) == 0)
		{
			return false;
		}
	}

	if (kSpell.getBuildingClassOwnedPrereq() != NO_BUILDINGCLASS)
	{
		if (GET_PLAYER(getOwnerINLINE()).getBuildingClassCount((BuildingClassTypes)kSpell.getBuildingClassOwnedPrereq()) == 0)
		{
			return false;
		}
	}

	if (kSpell.getCivilizationPrereq() != NO_CIVILIZATION)
	{
		if (getCivilizationType() != (CivilizationTypes)kSpell.getCivilizationPrereq())
		{
			return false;
		}
	}

	if (kSpell.getCorporationPrereq() != NO_CORPORATION)
	{
		if (pCity == NULL)
		{
			return false;
		}

		if (!pCity->isHasCorporation((CorporationTypes)kSpell.getCorporationPrereq()))
		{
			return false;
		}
	}

	if (kSpell.getImprovementPrereq() != NO_IMPROVEMENT)
	{
		if (pPlot->getImprovementType() != (ImprovementTypes)kSpell.getImprovementPrereq())
		{
			return false;
		}
	}

	if (kSpell.getStateReligionPrereq() != NO_RELIGION)
	{
		if (GET_PLAYER(getOwnerINLINE()).getStateReligion() != (ReligionTypes)kSpell.getStateReligionPrereq())
		{
			return false;
		}
	}

	if (kSpell.getTechPrereq() != NO_TECH)
	{
		if (!GET_TEAM(getTeam()).isHasTech((TechTypes)kSpell.getTechPrereq()))
		{
			return false;
		}
	}

	if (kSpell.getConvertUnitType() != NO_UNIT)
	{
		if (getUnitType() == (UnitTypes)kSpell.getConvertUnitType())
		{
			return false;
		}
	}

	// A world spell: once a game for each player, for all the world spells together (FFH2)
	if (kSpell.isGlobal())
	{
		if (GET_PLAYER(getOwnerINLINE()).isFeatAccomplished(FEAT_GLOBAL_SPELL))
		{
			return false;
		}
	}

	if (kSpell.getCasterMinLevel() != 0)
	{
		if (getLevel() < kSpell.getCasterMinLevel())
		{
			return false;
		}
	}

	// Not by a summoned unit that will disappear
	if (kSpell.isCasterNoDuration())
	{
		if (getDuration() != 0)
		{
			return false;
		}
	}

	// Another unit of the same owner on the tile must have the promotion (not the caster itself)
	if (kSpell.getPromotionInStackPrereq() != NO_PROMOTION)
	{
		if (isHasPromotion((PromotionTypes)kSpell.getPromotionInStackPrereq()))
		{
			return false;
		}

		bValid = false;
		pUnitNode = pPlot->headUnitNode();

		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit->getOwnerINLINE() == getOwnerINLINE())
			{
				if (pLoopUnit->isHasPromotion((PromotionTypes)kSpell.getPromotionInStackPrereq()))
				{
					bValid = true;
					break;
				}
			}
		}

		if (!bValid)
		{
			return false;
		}
	}

	// Another unit of the same owner and of the type must be on the tile (the caster is not of the type)
	if (kSpell.getUnitInStackPrereq() != NO_UNIT)
	{
		if (getUnitType() == (UnitTypes)kSpell.getUnitInStackPrereq())
		{
			return false;
		}

		bValid = false;
		pUnitNode = pPlot->headUnitNode();

		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit->getOwnerINLINE() == getOwnerINLINE())
			{
				if (pLoopUnit->getUnitType() == (UnitTypes)kSpell.getUnitInStackPrereq())
				{
					if (!pLoopUnit->isDelayedDeath())
					{
						bValid = true;
						break;
					}
				}
			}
		}

		if (!bValid)
		{
			return false;
		}
	}

	if (bTestVisible)
	{
		if (kSpell.isDisplayWhenDisabled())
		{
			return true;
		}
	}

	if (kSpell.getFeatureOrPrereq1() != NO_FEATURE)
	{
		if (pPlot->getFeatureType() != (FeatureTypes)kSpell.getFeatureOrPrereq1())
		{
			if (kSpell.getFeatureOrPrereq2() == NO_FEATURE || pPlot->getFeatureType() != (FeatureTypes)kSpell.getFeatureOrPrereq2())
			{
				return false;
			}
		}
	}

	if (!kSpell.isIgnoreHasCasted())
	{
		if (isHasCasted())
		{
			return false;
		}
	}

	if (kSpell.isAdjacentToWaterOnly())
	{
		if (!pPlot->isAdjacentToWater())
		{
			return false;
		}
	}

	if (kSpell.isInBordersOnly())
	{
		if (pPlot->getOwnerINLINE() != getOwnerINLINE())
		{
			return false;
		}
	}

	if (kSpell.isInCityOnly())
	{
		if (!pPlot->isCity())
		{
			return false;
		}
	}

	// Only in a city of the caster's owner (Trait Workshop; FFH2 allows any city), and the city keeps at least 1 population
	if (kSpell.getChangePopulation() != 0)
	{
		if (pCity == NULL || pCity->getOwnerINLINE() != getOwnerINLINE())
		{
			return false;
		}

		if (pCity->getPopulation() <= -(kSpell.getChangePopulation()))
		{
			return false;
		}
	}

	if (kSpell.getCost() > 0)
	{
		if (GET_PLAYER(getOwnerINLINE()).getGold() < kSpell.getCost())
		{
			return false;
		}
	}

	// Not by a summoned unit that will disappear (FFH2)
	if (kSpell.isRemoveHasCasted())
	{
		if (!isHasCasted() || getDuration() > 0)
		{
			return false;
		}
	}

	if (kSpell.getCreateUnitType() != NO_UNIT)
	{
		if (!canCreateUnit(spell))
		{
			return false;
		}
	}

	if (kSpell.getCreateBuildingType() != NO_BUILDING)
	{
		if (!canCreateBuilding(spell))
		{
			return false;
		}
	}

	// PyRequirement is evaluated by canCast in CvSpellInterface.py and decides the rest
	if (!CvString(kSpell.getPyRequirement()).empty())
	{
		CyUnit* pyUnit = new CyUnit(this);
		CyArgsList argsList;
		argsList.add(gDLL->getPythonIFace()->makePythonObject(pyUnit));	// pass in unit class
		argsList.add(spell);
		long lResult=0;
		gDLL->getPythonIFace()->callFunction(PYSpellModule, "canCast", argsList.makeFunctionArgs(), &lResult);
		delete pyUnit;	// python fxn must not hold on to this pointer
		return (lResult != 0);
	}

	// A spell must have some effect that applies here
	if (kSpell.isRemoveHasCasted())
	{
		return true;
	}

	if (canAddPromotion(spell) || canRemovePromotion(spell))
	{
		return true;
	}

	if (kSpell.getCreateUnitType() != NO_UNIT)
	{
		return true;
	}

	if (kSpell.getConvertUnitType() != NO_UNIT)
	{
		return true;
	}

	if (canCreateFeature(spell) || canCreateImprovement(spell) || canSpreadReligion(spell))
	{
		return true;
	}

	if (kSpell.getCreateBuildingType() != NO_BUILDING)
	{
		return true;
	}

	if (canDamage(spell) || canImmobile(spell))
	{
		return true;
	}

	if (kSpell.getChangePopulation() > 0)
	{
		return true;
	}

	// Gaining gold (a negative iCost) is an effect in Trait Workshop
	if (kSpell.getCost() < 0)
	{
		return true;
	}

	if (!CvString(kSpell.getPyResult()).empty())
	{
		return true;
	}

	return false;
}

// Starts a spell (FFH2): the has-casted flag, the world spell and the miscast come first. A miscast spell has no
// effects and costs nothing. A positive iCost is paid here (Trait Workshop; FFH2 pays it with the effects), and a spell with
// iDelay takes effect when the delay ends (doDelayedSpell)
void CvUnit::cast(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	CvWString szBuffer;
	int iI;

	if (kSpell.isHasCasted())
	{
		setHasCasted(true);
	}

	if (kSpell.isGlobal())
	{
		GET_PLAYER(getOwnerINLINE()).setFeatAccomplished(FEAT_GLOBAL_SPELL, true);

		for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive())
			{
				if (GET_TEAM(GET_PLAYER((PlayerTypes)iI).getTeam()).isHasMet(getTeam()))
				{
					szBuffer = gDLL->getText("TXT_KEY_MESSAGE_GLOBAL_SPELL", GET_PLAYER(getOwnerINLINE()).getNameKey(), kSpell.getTextKeyWide());
				}
				else
				{
					szBuffer = gDLL->getText("TXT_KEY_MESSAGE_GLOBAL_SPELL_UNKNOWN", kSpell.getTextKeyWide());
				}

				gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, GET_PLAYER((PlayerTypes)iI).isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CIVIC_ADOPT", MESSAGE_TYPE_MINOR_EVENT, kSpell.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
			}
		}
	}

	if (kSpell.getMiscastChance() > 0)
	{
		if (GC.getGameINLINE().getSorenRandNum(100, "Spell miscast") < kSpell.getMiscastChance())
		{
			szBuffer = gDLL->getText("TXT_KEY_MESSAGE_SPELL_MISCAST", getNameKey(), kSpell.getTextKeyWide());
			gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_WONDER_UNIT_BUILD", MESSAGE_TYPE_MAJOR_EVENT, kSpell.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), getX_INLINE(), getY_INLINE(), true, true);
			gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);

			// PyMiscast is evaluated by miscast in CvSpellInterface.py. It may kill the caster, but only with a delay
			if (!CvString(kSpell.getPyMiscast()).empty())
			{
				CyUnit* pyUnit = new CyUnit(this);
				CyArgsList argsList;
				argsList.add(gDLL->getPythonIFace()->makePythonObject(pyUnit));	// pass in unit class
				argsList.add(spell);
				gDLL->getPythonIFace()->callFunction(PYSpellModule, "miscast", argsList.makeFunctionArgs());
				delete pyUnit;	// python fxn must not hold on to this pointer
			}

			return;
		}
	}

	if (kSpell.getCost() > 0)
	{
		GET_PLAYER(getOwnerINLINE()).changeGold(-(kSpell.getCost()));
	}

	// The caster cannot move until the spell takes effect at the start of its owner's turn after iDelay turns
	if (kSpell.getDelay() > 0)
	{
		changeImmobileTimer(kSpell.getDelay());
		setDelayedSpell(spell);
		gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);
		return;
	}

	castEffects(spell);
}

// The effects of a spell, in the order of FFH2. Each effect checks again whether it can still apply here, as the
// effects of a spell with iDelay come some turns after canCast
void CvUnit::castEffects(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	CvCity* pCity = plot()->getPlotCity();
	int iI;

	if (kSpell.getCreateUnitType() != NO_UNIT)
	{
		for (iI = 0; iI < kSpell.getCreateUnitNum(); iI++)
		{
			if (!canCreateUnit(spell))
			{
				break;
			}

			castCreateUnit(spell);
		}
	}

	castAddPromotion(spell);
	castRemovePromotion(spell);

	// The caster is replaced here (with a delayed death); the rest of the spell still runs for the old unit
	if (kSpell.getConvertUnitType() != NO_UNIT)
	{
		castConvertUnit(spell);
	}

	if (canCreateBuilding(spell))
	{
		pCity->setNumRealBuilding((BuildingTypes)kSpell.getCreateBuildingType(), 1);
	}

	if (canCreateFeature(spell))
	{
		plot()->setFeatureType((FeatureTypes)kSpell.getCreateFeatureType(), -1);
	}

	if (canCreateImprovement(spell))
	{
		plot()->setImprovementType((ImprovementTypes)kSpell.getCreateImprovementType());
	}

	if (canSpreadReligion(spell))
	{
		pCity->setHasReligion((ReligionTypes)kSpell.getSpreadReligion(), true, true, true);
	}

	castDamage(spell);
	castImmobile(spell);

	if (kSpell.isRemoveHasCasted())
	{
		setHasCasted(false);
	}

	// Gaining gold (a negative iCost); a positive iCost was paid when the spell started
	if (kSpell.getCost() < 0)
	{
		GET_PLAYER(getOwnerINLINE()).changeGold(-(kSpell.getCost()));
	}

	if (kSpell.getChangePopulation() != 0)
	{
		if (pCity != NULL && pCity->getOwnerINLINE() == getOwnerINLINE() && pCity->getPopulation() > -(kSpell.getChangePopulation()))
		{
			pCity->changePopulation(kSpell.getChangePopulation());
		}
	}

	if (plot()->isVisibleToWatchingHuman())
	{
		if (kSpell.getEffect() != NO_EFFECT)
		{
			gDLL->getEngineIFace()->TriggerEffect(kSpell.getEffect(), plot()->getPoint(), (float)(GC.getASyncRand().get(360)));
		}

		if (!CvString(kSpell.getSound()).empty())
		{
			gDLL->getInterfaceIFace()->playGeneralSound(kSpell.getSound(), plot()->getPoint());
		}

		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), kSpell.getDescription(), "AS2D_WONDER_UNIT_BUILD", MESSAGE_TYPE_MAJOR_EVENT, kSpell.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_UNIT_TEXT"), getX_INLINE(), getY_INLINE(), true, true);
	}

	gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);

	// PyResult is evaluated by cast in CvSpellInterface.py. It may kill the caster, but only with a delay
	if (!CvString(kSpell.getPyResult()).empty())
	{
		CyUnit* pyUnit = new CyUnit(this);
		CyArgsList argsList;
		argsList.add(gDLL->getPythonIFace()->makePythonObject(pyUnit));	// pass in unit class
		argsList.add(spell);
		gDLL->getPythonIFace()->callFunction(PYSpellModule, "cast", argsList.makeFunctionArgs());
		delete pyUnit;	// python fxn must not hold on to this pointer
	}

	if (kSpell.isSacrificeCaster())
	{
		kill(true);
	}
}

// Called by CvPlayer::doTurnUnits after all the units of the owner have started the turn, so that the units it
// summons are not started (and do not lose a turn of their duration) in the same turn
void CvUnit::doDelayedSpell()
{
	int iSpell = getDelayedSpell();

	if (iSpell == NO_SPELL || getImmobileTimer() > 0 || isDelayedDeath())
	{
		return;
	}

	setDelayedSpell(NO_SPELL);
	castEffects(iSpell);
}

int CvUnit::getDelayedSpell() const
{
	return m_iDelayedSpell;
}

void CvUnit::setDelayedSpell(int iNewValue)
{
	m_iDelayedSpell = iNewValue;
}

int CvUnit::getDuration() const
{
	return m_iDuration;
}

void CvUnit::setDuration(int iNewValue)
{
	m_iDuration = std::max(0, iNewValue);
	setInfoBarDirty(true);
}

void CvUnit::changeDuration(int iChange)
{
	setDuration(getDuration() + iChange);
}

// AddPromotionType1-3 and RemovePromotionType1-3 work on the caster with bBuffCasterOnly, and otherwise on the units in
// iRange including the caster's tile (FFH2). Promotions are added only to units with a unit combat (FFH2), but whether
// the unit combat could take the promotion is not checked (as with the other promotion tags of Trait Workshop)
bool CvUnit::canAddPromotion(int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	int aiPromotions[3] = {kSpell.getAddPromotionType1(), kSpell.getAddPromotionType2(), kSpell.getAddPromotionType3()};
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	uint iJ;
	int iI;

	if (kSpell.isBuffCasterOnly())
	{
		for (iI = 0; iI < 3; iI++)
		{
			if (aiPromotions[iI] != NO_PROMOTION)
			{
				if (!isHasPromotion((PromotionTypes)aiPromotions[iI]))
				{
					return true;
				}
			}
		}

		return false;
	}

	if (aiPromotions[0] == NO_PROMOTION && aiPromotions[1] == NO_PROMOTION && aiPromotions[2] == NO_PROMOTION)
	{
		return false;
	}

	getSpellTargets(spell, true, aTargets);

	for (iJ = 0; iJ < aTargets.size(); iJ++)
	{
		pLoopUnit = ::getUnit(aTargets[iJ]);

		if (pLoopUnit->getUnitCombatType() != NO_UNITCOMBAT)
		{
			for (iI = 0; iI < 3; iI++)
			{
				if (aiPromotions[iI] != NO_PROMOTION)
				{
					if (!pLoopUnit->isHasPromotion((PromotionTypes)aiPromotions[iI]))
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}

bool CvUnit::canRemovePromotion(int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	int aiPromotions[3] = {kSpell.getRemovePromotionType1(), kSpell.getRemovePromotionType2(), kSpell.getRemovePromotionType3()};
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	uint iJ;
	int iI;

	if (kSpell.isBuffCasterOnly())
	{
		for (iI = 0; iI < 3; iI++)
		{
			if (aiPromotions[iI] != NO_PROMOTION)
			{
				if (isHasPromotion((PromotionTypes)aiPromotions[iI]))
				{
					return true;
				}
			}
		}

		return false;
	}

	if (aiPromotions[0] == NO_PROMOTION && aiPromotions[1] == NO_PROMOTION && aiPromotions[2] == NO_PROMOTION)
	{
		return false;
	}

	getSpellTargets(spell, true, aTargets);

	for (iJ = 0; iJ < aTargets.size(); iJ++)
	{
		pLoopUnit = ::getUnit(aTargets[iJ]);

		for (iI = 0; iI < 3; iI++)
		{
			if (aiPromotions[iI] != NO_PROMOTION)
			{
				if (pLoopUnit->isHasPromotion((PromotionTypes)aiPromotions[iI]))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// Only in a city of the caster's owner (Trait Workshop; FFH2 allows any city)
bool CvUnit::canCreateBuilding(int spell) const
{
	BuildingTypes eBuilding = (BuildingTypes)GC.getSpellInfo((SpellTypes)spell).getCreateBuildingType();
	CvCity* pCity = plot()->getPlotCity();

	if (eBuilding == NO_BUILDING)
	{
		return false;
	}

	if (pCity == NULL || pCity->getOwnerINLINE() != getOwnerINLINE())
	{
		return false;
	}

	if (pCity->getNumBuilding(eBuilding) > 0)
	{
		return false;
	}

	return true;
}

// Not in the territory of another team, and on an improvement only if the owner of the plot keeps the feature under
// improvements (MaintainFeatures of traits; FFH2: of the civilization)
bool CvUnit::canCreateFeature(int spell) const
{
	FeatureTypes eFeature = (FeatureTypes)GC.getSpellInfo((SpellTypes)spell).getCreateFeatureType();
	CvPlot* pPlot = plot();

	if (eFeature == NO_FEATURE)
	{
		return false;
	}

	if (pPlot->isCity())
	{
		return false;
	}

	if (pPlot->getTeam() != NO_TEAM && pPlot->getTeam() != getTeam())
	{
		return false;
	}

	if (pPlot->getFeatureType() != NO_FEATURE)
	{
		return false;
	}

	if (pPlot->getImprovementType() != NO_IMPROVEMENT)
	{
		if (!pPlot->isOwned() || !GET_PLAYER(pPlot->getOwnerINLINE()).isMaintainFeatures(eFeature) || GC.getFeatureInfo(eFeature).isNoImprovement())
		{
			return false;
		}
	}

	if (!pPlot->canHaveFeature(eFeature))
	{
		return false;
	}

	return true;
}

// Not in the territory of another team (Trait Workshop; FFH2 allows it)
bool CvUnit::canCreateImprovement(int spell) const
{
	ImprovementTypes eImprovement = (ImprovementTypes)GC.getSpellInfo((SpellTypes)spell).getCreateImprovementType();
	CvPlot* pPlot = plot();

	if (eImprovement == NO_IMPROVEMENT)
	{
		return false;
	}

	if (pPlot->isCity())
	{
		return false;
	}

	if (pPlot->getTeam() != NO_TEAM && pPlot->getTeam() != getTeam())
	{
		return false;
	}

	if (pPlot->getImprovementType() != NO_IMPROVEMENT)
	{
		return false;
	}

	if (!pPlot->canHaveImprovement(eImprovement, getTeam()))
	{
		return false;
	}

	return true;
}

bool CvUnit::canSpreadReligion(int spell) const
{
	ReligionTypes eReligion = (ReligionTypes)GC.getSpellInfo((SpellTypes)spell).getSpreadReligion();
	CvCity* pCity = plot()->getPlotCity();

	if (eReligion == NO_RELIGION)
	{
		return false;
	}

	if (pCity == NULL)
	{
		return false;
	}

	if (pCity->isHasReligion(eReligion))
	{
		return false;
	}

	return true;
}

void CvUnit::castAddPromotion(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	int aiPromotions[3] = {kSpell.getAddPromotionType1(), kSpell.getAddPromotionType2(), kSpell.getAddPromotionType3()};
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	uint iJ;
	int iI;

	if (kSpell.isBuffCasterOnly())
	{
		for (iI = 0; iI < 3; iI++)
		{
			if (aiPromotions[iI] != NO_PROMOTION)
			{
				setHasPromotion((PromotionTypes)aiPromotions[iI], true);
			}
		}

		return;
	}

	if (aiPromotions[0] == NO_PROMOTION && aiPromotions[1] == NO_PROMOTION && aiPromotions[2] == NO_PROMOTION)
	{
		return;
	}

	getSpellTargets(spell, true, aTargets);

	for (iJ = 0; iJ < aTargets.size(); iJ++)
	{
		pLoopUnit = ::getUnit(aTargets[iJ]);

		if (pLoopUnit != NULL && pLoopUnit->getUnitCombatType() != NO_UNITCOMBAT)
		{
			for (iI = 0; iI < 3; iI++)
			{
				if (aiPromotions[iI] != NO_PROMOTION)
				{
					pLoopUnit->setHasPromotion((PromotionTypes)aiPromotions[iI], true);
				}
			}
		}
	}
}

void CvUnit::castRemovePromotion(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	int aiPromotions[3] = {kSpell.getRemovePromotionType1(), kSpell.getRemovePromotionType2(), kSpell.getRemovePromotionType3()};
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	uint iJ;
	int iI;

	if (kSpell.isBuffCasterOnly())
	{
		for (iI = 0; iI < 3; iI++)
		{
			if (aiPromotions[iI] != NO_PROMOTION)
			{
				setHasPromotion((PromotionTypes)aiPromotions[iI], false);
			}
		}

		return;
	}

	if (aiPromotions[0] == NO_PROMOTION && aiPromotions[1] == NO_PROMOTION && aiPromotions[2] == NO_PROMOTION)
	{
		return;
	}

	getSpellTargets(spell, true, aTargets);

	for (iJ = 0; iJ < aTargets.size(); iJ++)
	{
		pLoopUnit = ::getUnit(aTargets[iJ]);

		if (pLoopUnit != NULL)
		{
			for (iI = 0; iI < 3; iI++)
			{
				if (aiPromotions[iI] != NO_PROMOTION)
				{
					pLoopUnit->setHasPromotion((PromotionTypes)aiPromotions[iI], false);
				}
			}
		}
	}
}

// The new unit keeps the experience and promotions (CvUnit::convert) and cannot move this turn
void CvUnit::castConvertUnit(int spell)
{
	s_bReplacingUnit = true;	// no OnCreated / OnDeath (added by Trait Workshop)
	CvUnit* pUnit = GET_PLAYER(getOwnerINLINE()).initUnit((UnitTypes)GC.getSpellInfo((SpellTypes)spell).getConvertUnitType(), getX_INLINE(), getY_INLINE(), AI_getUnitAIType());

	pUnit->convert(this);
	s_bReplacingUnit = false;
	pUnit->changeImmobileTimer(1);
}

// Spell effects on the units in range (spell stage 2b). Units of other teams that are not at war with the caster's team
// are always immune (Trait Workshop; FFH2 has bImmuneNeutral and declares war on them), and so are the units of other teams
// that the caster's team cannot see
bool CvUnit::isImmuneToSpell(const CvUnit* pCaster, int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);

	if (isDelayedDeath())
	{
		return true;
	}

	if (getTeam() == pCaster->getTeam())
	{
		if (kSpell.isImmuneTeam())
		{
			return true;
		}
	}
	else
	{
		if (!isEnemy(pCaster->getTeam()))
		{
			return true;
		}

		if (kSpell.isImmuneEnemy())
		{
			return true;
		}

		if (!plot()->isVisible(pCaster->getTeam(), false) || isInvisible(pCaster->getTeam(), false))
		{
			return true;
		}
	}

	// Flying units in FFH2, aircraft here
	if (kSpell.isImmuneFlying())
	{
		if (getDomainType() == DOMAIN_AIR)
		{
			return true;
		}
	}

	return false;
}

// The units in iRange (a square, as in FFH2) that are not immune. They are collected before the spell changes anything,
// as a transport that is killed also kills its cargo at once. bCasterPlot: include the caster's tile
void CvUnit::getSpellTargets(int spell, bool bCasterPlot, std::vector<IDInfo>& aTargets) const
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pLoopPlot;
	int iRange;
	int iDX, iDY;

	aTargets.clear();

	// A wider range only visits the same tiles again
	iRange = std::min(GC.getSpellInfo((SpellTypes)spell).getRange(), std::max(GC.getMapINLINE().getGridWidthINLINE(), GC.getMapINLINE().getGridHeightINLINE()));

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL && (bCasterPlot || pLoopPlot != plot()))
			{
				pUnitNode = pLoopPlot->headUnitNode();

				while (pUnitNode != NULL)
				{
					pLoopUnit = ::getUnit(pUnitNode->m_data);
					pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

					if (!pLoopUnit->isImmuneToSpell(this, spell))
					{
						// A small wrapping map has the same tile at two distances
						if (std::find(aTargets.begin(), aTargets.end(), pLoopUnit->getIDInfo()) == aTargets.end())
						{
							aTargets.push_back(pLoopUnit->getIDInfo());
						}
					}
				}
			}
		}
	}
}

// Tells the owners of the caster and the target what the spell did to the target
static void addSpellTargetMessage(const CvUnit* pCaster, const CvUnit* pTarget, int spell, const CvWString& szText)
{
	gDLL->getInterfaceIFace()->addMessage(pTarget->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szText, "", MESSAGE_TYPE_INFO, GC.getSpellInfo((SpellTypes)spell).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pTarget->getX_INLINE(), pTarget->getY_INLINE(), true, true);

	if (pCaster->getOwnerINLINE() != pTarget->getOwnerINLINE())
	{
		gDLL->getInterfaceIFace()->addMessage(pCaster->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szText, "", MESSAGE_TYPE_INFO, GC.getSpellInfo((SpellTypes)spell).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pTarget->getX_INLINE(), pTarget->getY_INLINE(), true, true);
	}
}

// iDamage: each unit in iRange except on the caster's tile takes 50% to 149% of iDamage (FFH2 without the resistances),
// but not beyond iDamageLimit (100 if omitted; a unit with 100 damage dies)
bool CvUnit::canDamage(int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	std::vector<IDInfo> aTargets;
	uint iI;

	if (kSpell.getDamage() <= 0)
	{
		return false;
	}

	getSpellTargets(spell, false, aTargets);

	for (iI = 0; iI < aTargets.size(); iI++)
	{
		if (::getUnit(aTargets[iI])->getDamage() < kSpell.getDamageLimit())
		{
			return true;
		}
	}

	return false;
}

void CvUnit::castDamage(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	int iDamage;
	uint iI;

	if (kSpell.getDamage() <= 0)
	{
		return;
	}

	getSpellTargets(spell, false, aTargets);

	for (iI = 0; iI < aTargets.size(); iI++)
	{
		pLoopUnit = ::getUnit(aTargets[iI]);

		// The cargo of a transport that was killed before
		if (pLoopUnit == NULL || pLoopUnit->isDelayedDeath())
		{
			continue;
		}

		iDamage = (kSpell.getDamage() / 2) + GC.getGameINLINE().getSorenRandNum(kSpell.getDamage(), "Spell Damage");
		iDamage = std::min(iDamage, kSpell.getDamageLimit() - pLoopUnit->getDamage());

		if (iDamage > 0)
		{
			if (pLoopUnit->getDamage() + iDamage >= pLoopUnit->maxHitPoints())
			{
				addSpellTargetMessage(this, pLoopUnit, spell, gDLL->getText("TXT_KEY_MESSAGE_SPELL_KILLED", pLoopUnit->getNameKey(), kSpell.getTextKeyWide()));
			}
			else
			{
				addSpellTargetMessage(this, pLoopUnit, spell, gDLL->getText("TXT_KEY_MESSAGE_SPELL_DAMAGED", pLoopUnit->getNameKey(), iDamage, kSpell.getTextKeyWide()));
			}

			pLoopUnit->changeDamage(iDamage, getOwnerINLINE());
		}
	}
}

// iImmobileTurns: each unit in iRange except on the caster's tile that is not immobile yet cannot move for iImmobileTurns
// turns of its owner, counting the current turn if it is the owner's turn (Trait Workshop; FFH2 sets the timer as it is,
// which decreases at the start of the owner's turn, so 1 does nothing to a unit whose owner plays later)
bool CvUnit::canImmobile(int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	std::vector<IDInfo> aTargets;
	uint iI;

	if (kSpell.getImmobileTurns() <= 0)
	{
		return false;
	}

	getSpellTargets(spell, false, aTargets);

	for (iI = 0; iI < aTargets.size(); iI++)
	{
		if (::getUnit(aTargets[iI])->getImmobileTimer() == 0)
		{
			return true;
		}
	}

	return false;
}

void CvUnit::castImmobile(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	int iTurns;
	uint iI;

	if (kSpell.getImmobileTurns() <= 0)
	{
		return;
	}

	getSpellTargets(spell, false, aTargets);

	for (iI = 0; iI < aTargets.size(); iI++)
	{
		pLoopUnit = ::getUnit(aTargets[iI]);

		if (pLoopUnit == NULL || pLoopUnit->getImmobileTimer() > 0)
		{
			continue;
		}

		iTurns = kSpell.getImmobileTurns();

		if (!GET_PLAYER(pLoopUnit->getOwnerINLINE()).isTurnActive())
		{
			iTurns++;
		}

		pLoopUnit->changeImmobileTimer(iTurns);

		addSpellTargetMessage(this, pLoopUnit, spell, gDLL->getText("TXT_KEY_MESSAGE_SPELL_IMMOBILE", pLoopUnit->getNameKey(), kSpell.getTextKeyWide()));
	}
}

// Summons (spell stage 2c, FFH2). Not by a summoned unit of the same type, not on a tile with a visible enemy, only on a
// tile the unit could stay on, and not beyond the national, team or world limit of the unit class (Trait Workshop). With
// bPermanentUnitCreate, each unit of the owner that meets the unit conditions of the spell (FFH2: the promotions and the
// religion; Trait Workshop: the promotions, unit, unit class and unit combat) keeps one unit of the class
bool CvUnit::canCreateUnit(int spell) const
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	UnitTypes eUnit = (UnitTypes)kSpell.getCreateUnitType();
	CvUnit* pLoopUnit;
	int iCount;
	int iLoop;

	if (eUnit == NO_UNIT)
	{
		return false;
	}

	CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
	UnitClassTypes eUnitClass = (UnitClassTypes)kUnit.getUnitClassType();
	CvPlot* pPlot = plot();

	if (getDuration() > 0 && getUnitType() == eUnit)
	{
		return false;
	}

	if (pPlot->isVisibleEnemyUnit(getOwnerINLINE()))
	{
		return false;
	}

	if (!canInitUnitOnPlot(eUnit, pPlot, getOwnerINLINE()))
	{
		return false;
	}

	if (kSpell.isPermanentUnitCreate())
	{
		iCount = 0;

		for (pLoopUnit = GET_PLAYER(getOwnerINLINE()).firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = GET_PLAYER(getOwnerINLINE()).nextUnit(&iLoop))
		{
			if (kSpell.getPromotionPrereq1() != NO_PROMOTION && !pLoopUnit->isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq1()))
			{
				continue;
			}

			if (kSpell.getPromotionPrereq2() != NO_PROMOTION && !pLoopUnit->isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq2()))
			{
				continue;
			}

			if (kSpell.getUnitClassPrereq() != NO_UNITCLASS && pLoopUnit->getUnitClassType() != (UnitClassTypes)kSpell.getUnitClassPrereq())
			{
				continue;
			}

			if (kSpell.getUnitPrereq() != NO_UNIT && pLoopUnit->getUnitType() != (UnitTypes)kSpell.getUnitPrereq())
			{
				continue;
			}

			if (kSpell.getUnitCombatPrereq() != NO_UNITCOMBAT && pLoopUnit->getUnitCombatType() != (UnitCombatTypes)kSpell.getUnitCombatPrereq())
			{
				continue;
			}

			iCount++;
		}

		if (iCount <= GET_PLAYER(getOwnerINLINE()).getUnitClassCount(eUnitClass))
		{
			return false;
		}
	}

	return true;
}

// The summoned unit appears on the caster's tile. Without bPermanentUnitCreate it disappears at the start of its
// owner's turn after 1 + CvPlayer::getSummonDuration turns, and it can act in the turn it is summoned (FFH2).
// A permanent unit cannot move in the turn it is summoned (FFH2). bCopyCastersPromotions copies all the promotions of
// the caster but the leader promotions of great generals (Trait Workshop; FFH2 leaves out its equipment and race promotions)
void CvUnit::castCreateUnit(int spell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)spell);
	UnitTypes eUnit = (UnitTypes)kSpell.getCreateUnitType();
	CvUnit* pUnit;
	int iI;

	pUnit = GET_PLAYER(getOwnerINLINE()).initUnit(eUnit, getX_INLINE(), getY_INLINE(), (UnitAITypes)GC.getUnitInfo(eUnit).getDefaultUnitAIType());

	if (pUnit == NULL)
	{
		return;
	}

	if (kSpell.isPermanentUnitCreate())
	{
		pUnit->changeImmobileTimer(1);
	}
	else
	{
		pUnit->setDuration(1 + GET_PLAYER(getOwnerINLINE()).getSummonDuration());
	}

	if (kSpell.isCopyCastersPromotions())
	{
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (isHasPromotion((PromotionTypes)iI) && !GC.getPromotionInfo((PromotionTypes)iI).isLeader())
			{
				pUnit->setHasPromotion((PromotionTypes)iI, true);
			}
		}
	}

	if (kSpell.getCreateUnitPromotion() != NO_PROMOTION)
	{
		pUnit->setHasPromotion((PromotionTypes)kSpell.getCreateUnitPromotion(), true);
	}
}

bool CvUnit::isHasCasted() const
{
	return m_bHasCasted;
}

void CvUnit::setHasCasted(bool bNewValue)
{
	m_bHasCasted = bNewValue;
}

// Added by Trait Workshop (spells, same as FFH2)
bool CvPlot::isAdjacentToWater() const
{
	PROFILE_FUNC();

	CvPlot* pAdjacentPlot;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; ++iI)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));

		if (pAdjacentPlot != NULL)
		{
			if (pAdjacentPlot->isWater())
			{
				return true;
			}
		}
	}

	return false;
}

// The spells of AI units (spell stage 3, added by Trait Workshop): the spell with the best value above 0 among the spells
// this unit can cast (FFH2: CvUnit::chooseSpell)
int CvUnitAI::AI_chooseSpell()
{
	int iBestSpell;
	int iBestValue;
	int iValue;
	int iI;

	iBestSpell = NO_SPELL;
	iBestValue = 0;

	for (iI = 0; iI < GC.getNumSpellInfos(); iI++)
	{
		if (canCast(iI, false))
		{
			iValue = AI_spellValue(iI);

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				iBestSpell = iI;
			}
		}
	}

	return iBestSpell;
}

// The value of a spell for this unit: the weights of FFH2, plus iAIWeight. Unlike FFH2, the promotions and the
// immobility count the units in iRange (FFH2: once for the caster, or for each tile in iRange), the effects that cannot
// apply here count nothing, and the value goes down with iMiscastChance, as a miscast spell has no effects and costs nothing
int CvUnitAI::AI_spellValue(int iSpell)
{
	CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)iSpell);
	int aiAddPromotions[3] = {kSpell.getAddPromotionType1(), kSpell.getAddPromotionType2(), kSpell.getAddPromotionType3()};
	int aiRemovePromotions[3] = {kSpell.getRemovePromotionType1(), kSpell.getRemovePromotionType2(), kSpell.getRemovePromotionType3()};
	std::vector<IDInfo> aTargets;
	CvUnit* pLoopUnit;
	CvPlot* pLoopPlot;
	bool bPromotions;
	bool bEnemy;
	int iValue;
	int iCount;
	int iRange;
	int iDX, iDY;
	int iI;
	uint iJ;

	iValue = 0;

	// Summons: 100 for each combat strength of the summoned units, only with a visible enemy within the moves of the
	// summoned unit (FFH2)
	if (kSpell.getCreateUnitType() != NO_UNIT)
	{
		CvUnitInfo& kUnit = GC.getUnitInfo((UnitTypes)kSpell.getCreateUnitType());
		bEnemy = false;
		iRange = std::min(kUnit.getMoves(), std::max(GC.getMapINLINE().getGridWidthINLINE(), GC.getMapINLINE().getGridHeightINLINE()));

		for (iDX = -iRange; iDX <= iRange && !bEnemy; iDX++)
		{
			for (iDY = -iRange; iDY <= iRange && !bEnemy; iDY++)
			{
				pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

				if (pLoopPlot != NULL && pLoopPlot->isVisibleEnemyUnit(getOwnerINLINE()))
				{
					bEnemy = true;
				}
			}
		}

		if (bEnemy)
		{
			iValue += kUnit.getCombat() * 100 * kSpell.getCreateUnitNum();
		}
	}

	// Promotions: the value of the promotion for this unit (CvUnitAI::AI_promotionValue, as in FFH2), for each unit of the
	// team that gains it, and less for each enemy that gains it (the other way around for a removed promotion)
	if (kSpell.isBuffCasterOnly())
	{
		for (iI = 0; iI < 3; iI++)
		{
			if (aiAddPromotions[iI] != NO_PROMOTION && !isHasPromotion((PromotionTypes)aiAddPromotions[iI]))
			{
				iValue += AI_promotionValue((PromotionTypes)aiAddPromotions[iI]);
			}

			if (aiRemovePromotions[iI] != NO_PROMOTION && isHasPromotion((PromotionTypes)aiRemovePromotions[iI]))
			{
				iValue -= AI_promotionValue((PromotionTypes)aiRemovePromotions[iI]);
			}
		}
	}
	else
	{
		bPromotions = false;

		for (iI = 0; iI < 3; iI++)
		{
			if (aiAddPromotions[iI] != NO_PROMOTION || aiRemovePromotions[iI] != NO_PROMOTION)
			{
				bPromotions = true;
			}
		}

		if (bPromotions)
		{
			getSpellTargets(iSpell, true, aTargets);

			for (iI = 0; iI < 3; iI++)
			{
				if (aiAddPromotions[iI] != NO_PROMOTION)
				{
					iCount = 0;

					for (iJ = 0; iJ < aTargets.size(); iJ++)
					{
						pLoopUnit = ::getUnit(aTargets[iJ]);

						if (pLoopUnit->getUnitCombatType() != NO_UNITCOMBAT && !pLoopUnit->isHasPromotion((PromotionTypes)aiAddPromotions[iI]))
						{
							iCount += ((pLoopUnit->getTeam() == getTeam()) ? 1 : -1);
						}
					}

					if (iCount != 0)
					{
						iValue += iCount * AI_promotionValue((PromotionTypes)aiAddPromotions[iI]);
					}
				}

				if (aiRemovePromotions[iI] != NO_PROMOTION)
				{
					iCount = 0;

					for (iJ = 0; iJ < aTargets.size(); iJ++)
					{
						pLoopUnit = ::getUnit(aTargets[iJ]);

						if (pLoopUnit->isHasPromotion((PromotionTypes)aiRemovePromotions[iI]))
						{
							iCount += ((pLoopUnit->getTeam() == getTeam()) ? 1 : -1);
						}
					}

					if (iCount != 0)
					{
						iValue -= iCount * AI_promotionValue((PromotionTypes)aiRemovePromotions[iI]);
					}
				}
			}
		}
	}

	// Damage: 10 for each point on each enemy below iDamageLimit, and -20 for each point on each unit of the team (FFH2)
	if (kSpell.getDamage() > 0)
	{
		getSpellTargets(iSpell, false, aTargets);

		for (iJ = 0; iJ < aTargets.size(); iJ++)
		{
			pLoopUnit = ::getUnit(aTargets[iJ]);

			if (pLoopUnit->getTeam() == getTeam())
			{
				iValue -= kSpell.getDamage() * 20;
			}
			else if (pLoopUnit->getDamage() < kSpell.getDamageLimit())
			{
				iValue += kSpell.getDamage() * 10;
			}
		}
	}

	// Immobility: 20 for each turn on each enemy that can move, and -20 on each unit of the team (FFH2: 20 on each tile)
	if (kSpell.getImmobileTurns() > 0)
	{
		getSpellTargets(iSpell, false, aTargets);

		for (iJ = 0; iJ < aTargets.size(); iJ++)
		{
			pLoopUnit = ::getUnit(aTargets[iJ]);

			if (pLoopUnit->getImmobileTimer() == 0)
			{
				iValue += kSpell.getImmobileTurns() * ((pLoopUnit->getTeam() == getTeam()) ? -20 : 20);
			}
		}
	}

	// A new unit type: the difference of the unit values for the unit AI of this unit, which the new unit keeps (FFH2:
	// for UNITAI_ATTACK)
	if (kSpell.getConvertUnitType() != NO_UNIT)
	{
		iValue += GET_PLAYER(getOwnerINLINE()).AI_unitValue((UnitTypes)kSpell.getConvertUnitType(), AI_getUnitAIType(), area());
		iValue -= GET_PLAYER(getOwnerINLINE()).AI_unitValue(getUnitType(), AI_getUnitAIType(), area());
	}

	if (canCreateBuilding(iSpell))
	{
		iValue += plot()->getPlotCity()->AI_buildingValue((BuildingTypes)kSpell.getCreateBuildingType());
	}

	if (canCreateFeature(iSpell))
	{
		iValue += 10;
	}

	if (canCreateImprovement(iSpell))
	{
		iValue += 10;
	}

	iValue += kSpell.getChangePopulation() * 50;

	// 4 for each gold spent, or gained with a negative iCost (FFH2)
	iValue -= kSpell.getCost() * 4;

	// The unit value for the unit AI of this unit for each level (FFH2: for UNITAI_ATTACK)
	if (kSpell.isSacrificeCaster())
	{
		iValue -= getLevel() * GET_PLAYER(getOwnerINLINE()).AI_unitValue(getUnitType(), AI_getUnitAIType(), area());
	}

	iValue = (iValue * std::max(0, 100 - kSpell.getMiscastChance())) / 100;

	iValue += kSpell.getAIWeight();

	return iValue;
}

// AI units (barbarians too) cast the spell with the best value (CvUnitAI::AI_chooseSpell), at most one spell for each
// unit each time: at the start of the turn (AI_doTurnUnitsPost) and at the end of the turn, after the units have moved
// (CvGame::updateMoves; FFH2 casts only there). As in FFH2, cast is called without the command (added by Trait Workshop)
void CvPlayerAI::AI_doSpells()
{
	PROFILE_FUNC();

	std::vector<int> aiUnits;
	CvUnit* pLoopUnit;
	int iSpell;
	int iLoop;
	uint iI;

	if (GC.getNumSpellInfos() == 0)
	{
		return;
	}

	// The units are collected first, as spells create and kill units. Of a human player, only the units that the AI moves (bAIControl of
	// the promotions)
	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (!isHuman() || pLoopUnit->isAIControl())
		{
			aiUnits.push_back(pLoopUnit->getID());
		}
	}

	for (iI = 0; iI < aiUnits.size(); iI++)
	{
		pLoopUnit = getUnit(aiUnits[iI]);

		if (pLoopUnit == NULL || pLoopUnit->isDelayedDeath())
		{
			continue;
		}

		iSpell = static_cast<CvUnitAI*>(pLoopUnit)->AI_chooseSpell();

		if (iSpell != NO_SPELL)
		{
			pLoopUnit->cast(iSpell);
		}
	}
}

// Spells (added by Trait Workshop; the text keys are the same as FFH2 where FFH2 has them)
void CvGameTextMgr::parseSpellHelp(CvWStringBuffer &szBuffer, SpellTypes eSpell, const wchar* pcNewline)
{
	if (NO_SPELL == eSpell)
	{
		return;
	}

	CvSpellInfo& kSpell = GC.getSpellInfo(eSpell);
	int aiAddPromotions[3] = {kSpell.getAddPromotionType1(), kSpell.getAddPromotionType2(), kSpell.getAddPromotionType3()};
	int aiRemovePromotions[3] = {kSpell.getRemovePromotionType1(), kSpell.getRemovePromotionType2(), kSpell.getRemovePromotionType3()};
	int iSummonDuration;
	int iI;

	if (kSpell.isGlobal())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_GLOBAL"));
	}

	// Prerequisites

	if (kSpell.getCivilizationPrereq() != NO_CIVILIZATION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CIVILIZATION_PREREQ", GC.getCivilizationInfo((CivilizationTypes)kSpell.getCivilizationPrereq()).getTextKeyWide()));
	}

	if (kSpell.getTechPrereq() != NO_TECH)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_TECH_PREREQ", GC.getTechInfo((TechTypes)kSpell.getTechPrereq()).getTextKeyWide()));
	}

	if (kSpell.getStateReligionPrereq() != NO_RELIGION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_STATE_RELIGION_PREREQ", GC.getReligionInfo((ReligionTypes)kSpell.getStateReligionPrereq()).getTextKeyWide()));
	}

	if (kSpell.getUnitPrereq() != NO_UNIT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_UNIT_PREREQ", GC.getUnitInfo((UnitTypes)kSpell.getUnitPrereq()).getTextKeyWide()));
	}

	if (kSpell.getUnitCombatPrereq() != NO_UNITCOMBAT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_UNIT_PREREQ", GC.getUnitCombatInfo((UnitCombatTypes)kSpell.getUnitCombatPrereq()).getTextKeyWide()));
	}

	if (kSpell.getUnitClassPrereq() != NO_UNITCLASS)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_UNIT_PREREQ", GC.getUnitClassInfo((UnitClassTypes)kSpell.getUnitClassPrereq()).getTextKeyWide()));
	}

	if (kSpell.getPromotionPrereq1() != NO_PROMOTION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_PROMOTION_PREREQ", GC.getPromotionInfo((PromotionTypes)kSpell.getPromotionPrereq1()).getTextKeyWide()));
	}

	if (kSpell.getPromotionPrereq2() != NO_PROMOTION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_PROMOTION_PREREQ", GC.getPromotionInfo((PromotionTypes)kSpell.getPromotionPrereq2()).getTextKeyWide()));
	}

	if (kSpell.getCasterMinLevel() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CASTER_MIN_LEVEL", kSpell.getCasterMinLevel()));
	}

	if (kSpell.getBuildingClassOwnedPrereq() != NO_BUILDINGCLASS)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_BUILDINGCLASS_OWNED_PREREQ", GC.getBuildingClassInfo((BuildingClassTypes)kSpell.getBuildingClassOwnedPrereq()).getTextKeyWide()));
	}

	if (kSpell.getBuildingPrereq() != NO_BUILDING)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_BUILDING_PREREQ", GC.getBuildingInfo((BuildingTypes)kSpell.getBuildingPrereq()).getTextKeyWide()));
	}

	if (kSpell.getCorporationPrereq() != NO_CORPORATION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CORPORATION_PREREQ", GC.getCorporationInfo((CorporationTypes)kSpell.getCorporationPrereq()).getTextKeyWide()));
	}

	if (kSpell.getFeatureOrPrereq1() != NO_FEATURE)
	{
		szBuffer.append(pcNewline);
		if (kSpell.getFeatureOrPrereq2() == NO_FEATURE)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_FEATURE_PREREQ", GC.getFeatureInfo((FeatureTypes)kSpell.getFeatureOrPrereq1()).getTextKeyWide()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_FEATURE2_PREREQ", GC.getFeatureInfo((FeatureTypes)kSpell.getFeatureOrPrereq1()).getTextKeyWide(), GC.getFeatureInfo((FeatureTypes)kSpell.getFeatureOrPrereq2()).getTextKeyWide()));
		}
	}

	if (kSpell.getImprovementPrereq() != NO_IMPROVEMENT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMPROVEMENT_PREREQ", GC.getImprovementInfo((ImprovementTypes)kSpell.getImprovementPrereq()).getTextKeyWide()));
	}

	if (kSpell.getPromotionInStackPrereq() != NO_PROMOTION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_PROMOTION_IN_STACK_PREREQ", GC.getPromotionInfo((PromotionTypes)kSpell.getPromotionInStackPrereq()).getTextKeyWide()));
	}

	if (kSpell.getUnitInStackPrereq() != NO_UNIT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_UNIT_IN_STACK_PREREQ", GC.getUnitInfo((UnitTypes)kSpell.getUnitInStackPrereq()).getTextKeyWide()));
	}

	if (kSpell.isCasterNoDuration())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CASTER_NO_DURATION"));
	}

	// Effects

	// The turns of a summoned unit are those of the active player (the help is shown for its units; 1 without a player in the game,
	// as in the Civilopedia opened from the main menu)
	if (kSpell.getCreateUnitType() != NO_UNIT)
	{
		szBuffer.append(pcNewline);

		if (kSpell.getCreateUnitNum() == 1)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SUMMON_UNIT", GC.getUnitInfo((UnitTypes)kSpell.getCreateUnitType()).getTextKeyWide()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SUMMON_UNIT_MULTIPLE", kSpell.getCreateUnitNum(), GC.getUnitInfo((UnitTypes)kSpell.getCreateUnitType()).getTextKeyWide()));
		}

		if (kSpell.isPermanentUnitCreate())
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SUMMON_UNIT_PERMANENT"));
		}
		else
		{
			iSummonDuration = 1;

			if (GC.getGameINLINE().getActivePlayer() != NO_PLAYER && GET_PLAYER(GC.getGameINLINE().getActivePlayer()).isAlive())
			{
				iSummonDuration += GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getSummonDuration();
			}

			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SUMMON_UNIT_DURATION", iSummonDuration));
		}

		if (kSpell.isCopyCastersPromotions())
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_COPY_CASTERS_PROMOTIONS"));
		}

		if (kSpell.getCreateUnitPromotion() != NO_PROMOTION)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CREATE_UNIT_PROMOTION", GC.getPromotionInfo((PromotionTypes)kSpell.getCreateUnitPromotion()).getTextKeyWide()));
		}
	}

	for (iI = 0; iI < 3; iI++)
	{
		if (aiAddPromotions[iI] != NO_PROMOTION)
		{
			szBuffer.append(pcNewline);

			if (kSpell.isBuffCasterOnly())
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_ADD_PROMOTION_CASTER", GC.getPromotionInfo((PromotionTypes)aiAddPromotions[iI]).getTextKeyWide()));
			}
			else if (kSpell.getRange() <= 0)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_ADD_PROMOTION", GC.getPromotionInfo((PromotionTypes)aiAddPromotions[iI]).getTextKeyWide()));
			}
			else
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_ADD_PROMOTION_AT_RANGE", GC.getPromotionInfo((PromotionTypes)aiAddPromotions[iI]).getTextKeyWide(), kSpell.getRange()));
			}
		}
	}

	for (iI = 0; iI < 3; iI++)
	{
		if (aiRemovePromotions[iI] != NO_PROMOTION)
		{
			szBuffer.append(pcNewline);

			if (kSpell.isBuffCasterOnly())
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_REMOVE_PROMOTION_CASTER", GC.getPromotionInfo((PromotionTypes)aiRemovePromotions[iI]).getTextKeyWide()));
			}
			else if (kSpell.getRange() <= 0)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_REMOVE_PROMOTION", GC.getPromotionInfo((PromotionTypes)aiRemovePromotions[iI]).getTextKeyWide()));
			}
			else
			{
				szBuffer.append(gDLL->getText("TXT_KEY_SPELL_REMOVE_PROMOTION_AT_RANGE", GC.getPromotionInfo((PromotionTypes)aiRemovePromotions[iI]).getTextKeyWide(), kSpell.getRange()));
			}
		}
	}

	if (kSpell.getDamage() > 0)
	{
		szBuffer.append(pcNewline);

		if (kSpell.getDamageLimit() >= GC.getMAX_HIT_POINTS())
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_DAMAGE_LETHAL", kSpell.getDamage(), kSpell.getRange()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_DAMAGE", kSpell.getDamage(), kSpell.getDamageLimit(), kSpell.getRange()));
		}
	}

	if (kSpell.getImmobileTurns() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMMOBILE_TURNS", kSpell.getImmobileTurns(), kSpell.getRange()));
	}

	// Which units in range are affected
	if (kSpell.getDamage() > 0 || kSpell.getImmobileTurns() > 0 || (!kSpell.isBuffCasterOnly() && (aiAddPromotions[0] != NO_PROMOTION || aiAddPromotions[1] != NO_PROMOTION || aiAddPromotions[2] != NO_PROMOTION || aiRemovePromotions[0] != NO_PROMOTION || aiRemovePromotions[1] != NO_PROMOTION || aiRemovePromotions[2] != NO_PROMOTION)))
	{
		if (kSpell.isImmuneTeam())
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMMUNE_TEAM"));
		}

		if (kSpell.isImmuneEnemy())
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMMUNE_ENEMY"));
		}

		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMMUNE_NEUTRAL"));

		if (kSpell.isImmuneFlying())
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IMMUNE_FLYING"));
		}
	}

	if (kSpell.getConvertUnitType() != NO_UNIT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CONVERT_UNIT", GC.getUnitInfo((UnitTypes)kSpell.getConvertUnitType()).getTextKeyWide()));
	}

	if (kSpell.getCreateBuildingType() != NO_BUILDING)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CREATE_BUILDING", GC.getBuildingInfo((BuildingTypes)kSpell.getCreateBuildingType()).getTextKeyWide()));
	}

	if (kSpell.getCreateFeatureType() != NO_FEATURE)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CREATE_FEATURE", GC.getFeatureInfo((FeatureTypes)kSpell.getCreateFeatureType()).getTextKeyWide()));
	}

	if (kSpell.getCreateImprovementType() != NO_IMPROVEMENT)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CREATE_IMPROVEMENT", GC.getImprovementInfo((ImprovementTypes)kSpell.getCreateImprovementType()).getTextKeyWide()));
	}

	if (kSpell.getSpreadReligion() != NO_RELIGION)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SPREAD_RELIGION", GC.getReligionInfo((ReligionTypes)kSpell.getSpreadReligion()).getTextKeyWide()));
	}

	if (kSpell.getChangePopulation() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_CHANGE_POPULATION", kSpell.getChangePopulation()));
	}

	if (kSpell.getCost() < 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_GAIN_GOLD", -(kSpell.getCost())));
	}

	if (wcslen(kSpell.getHelp()) > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(kSpell.getHelp());
	}

	// Where and how

	if (kSpell.isAdjacentToWaterOnly())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_ADJACENT_TO_WATER_ONLY"));
	}

	if (kSpell.isInBordersOnly() && kSpell.isInCityOnly())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IN_BORDERS_AND_CITY_ONLY"));
	}
	else if (kSpell.isInBordersOnly())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IN_BORDERS_ONLY"));
	}
	else if (kSpell.isInCityOnly())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_IN_CITY_ONLY"));
	}

	if (kSpell.isRemoveHasCasted())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_REMOVE_HAS_CASTED"));
	}

	if (kSpell.getCost() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_COST", kSpell.getCost()));
	}

	if (kSpell.getDelay() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_DELAY", kSpell.getDelay()));
	}

	if (kSpell.getMiscastChance() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_MISCAST_CHANCE", kSpell.getMiscastChance()));
	}

	if (kSpell.isSacrificeCaster())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_SPELL_SACRIFICE_CASTER"));
	}
}

// The help of a spell in the Civilopedia (spell stage 4, added by Trait Workshop). As setPromotionHelp, the name comes first
// except in the Civilopedia text, where the page shows the name
void CvGameTextMgr::setSpellHelp(CvWStringBuffer &szBuffer, SpellTypes eSpell, bool bCivilopediaText)
{
	CvWString szTempBuffer;

	if (NO_SPELL == eSpell)
	{
		return;
	}

	if (!bCivilopediaText)
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR("COLOR_HIGHLIGHT_TEXT"), GC.getSpellInfo(eSpell).getDescription());
		szBuffer.append(szTempBuffer);
	}

	parseSpellHelp(szBuffer, eSpell);
}

// Spells with iDelay take effect when the delay ends, after all the units have started the turn: a unit summoned
// here does not start the turn again (added by Trait Workshop)
void CvPlayer::doDelayedSpells()
{
	int iLoop;

	std::vector<IDInfo> aDelayedCasters;
	CvUnit* pLoopUnit;
	uint iI;

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (pLoopUnit->getDelayedSpell() != NO_SPELL)
		{
			aDelayedCasters.push_back(pLoopUnit->getIDInfo());
		}
	}

	for (iI = 0; iI < aDelayedCasters.size(); iI++)
	{
		pLoopUnit = ::getUnit(aDelayedCasters[iI]);

		if (pLoopUnit != NULL)
		{
			pLoopUnit->doDelayedSpell();
		}
	}
}

// Summoned units that disappear (CvUnit::getDuration) are free (added by Trait Workshop, same as FFH2)
void CvPlayer::addFreeSummonedUnits(int& iFreeUnits, int& iFreeMilitaryUnits) const
{
	CvUnit* pLoopUnit;
	int iLoop;
	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (pLoopUnit->getDuration() > 0)
		{
			iFreeUnits++;

			if (pLoopUnit->getUnitInfo().isMilitarySupport())
			{
				iFreeMilitaryUnits++;
			}
		}
	}
}
