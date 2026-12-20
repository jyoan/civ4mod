## Sid Meier's Civilization 4
## CvSpellInterface.py (added by Trait Workshop; the same structure as FFH2)
##
## The DLL calls canCast, cast and miscast here for the spells of Assets/XML/Units/CIV4SpellInfos.xml.
## PyRequirement, PyResult and PyMiscast of a spell are Python expressions evaluated here, where pCaster is the casting
## unit (CyUnit) and eSpell is the spell. Write common functions below and give them values in the XML, e.g.
##   <PyRequirement>reqNotHasPromotion(pCaster, 'PROMOTION_X')</PyRequirement>
##   <PyResult>spellGainGold(pCaster, 25)</PyResult>
##
## PyRequirement returns True when the spell can be cast. It is also called each time the action buttons are
## drawn (separately on each computer), so it must not change the game.
## PyResult and PyMiscast (when the spell is miscast, instead of its effects) are called on every computer of a
## multiplayer game: use CyGame().getSorenRandNum for random numbers.
## To kill the caster, use the delayed kill: pCaster.kill(True, -1)
## The common functions of CvHookUtils.py (gainGold, createUnits, addPromotion, ...) can be used too.

from CvPythonExtensions import *
from CvHookUtils import *

gc = CyGlobalContext()

def canCast(argsList):
	pCaster, eSpell = argsList
	spell = gc.getSpellInfo(eSpell)
	return evalHook(spell.getType(), 'PyRequirement', spell.getPyRequirement(), globals(), locals())

def cast(argsList):
	pCaster, eSpell = argsList
	spell = gc.getSpellInfo(eSpell)
	evalHook(spell.getType(), 'PyResult', spell.getPyResult(), globals(), locals())

def miscast(argsList):
	pCaster, eSpell = argsList
	spell = gc.getSpellInfo(eSpell)
	evalHook(spell.getType(), 'PyMiscast', spell.getPyMiscast(), globals(), locals())

## Common functions for PyRequirement

def reqNotHasPromotion(pCaster, szPromotion):
	"True if the caster does not have the promotion yet"
	return not pCaster.isHasPromotion(gc.getInfoTypeForString(szPromotion))

def reqInWarEnemyCity(pCaster):
	"True if the caster is in a city of a team at war with its team, and the war can be ended (not a vassal, no trait forbids peace). The AI also needs to be doing no better in the war than the other team (war success)"
	pPlot = pCaster.plot()
	if not pPlot.isCity():
		return False
	eOtherTeam = pPlot.getTeam()
	pTeam = gc.getTeam(pCaster.getTeam())
	if not (pTeam.isAtWar(eOtherTeam) and pTeam.canChangeWarPeace(eOtherTeam)):
		return False
	if not gc.getPlayer(pCaster.getOwner()).isHuman():
		if pTeam.AI_getWarSuccess(eOtherTeam) > gc.getTeam(eOtherTeam).AI_getWarSuccess(pCaster.getTeam()):
			return False
	return True

## Common functions for PyResult and PyMiscast

def spellAddPromotion(pCaster, szPromotion):
	"The caster gains the promotion"
	pCaster.setHasPromotion(gc.getInfoTypeForString(szPromotion), True)

def spellGainGold(pCaster, iGold):
	"The owner of the caster gains gold"
	gc.getPlayer(pCaster.getOwner()).changeGold(iGold)

def spellToggleFreeTrait(pCaster, szTrait):
	"The owner of the caster is given the trait, or loses it when it was given (not the traits of the leader or civilization)"
	pPlayer = gc.getPlayer(pCaster.getOwner())
	eTrait = gc.getInfoTypeForString(szTrait)
	if pPlayer.getFreeTraitCount(eTrait) > 0:
		pPlayer.changeFreeTraitCount(eTrait, -1)
	else:
		pPlayer.changeFreeTraitCount(eTrait, 1)

def spellForcePeaceWithCityOwner(pCaster):
	"Peace between the team of the caster and the team of the owner of its city; the caster dies (sacrifice)"
	gc.getTeam(pCaster.getTeam()).makePeace(pCaster.plot().getTeam())
	pCaster.kill(True, -1)

def spellToggleForcedCivics(lszCivics):
	"Forces the civics as passed resolutions do, or stops forcing them if the first one is forced (for tests of bNoForcedCivics)"
	iChange = 1
	if CyGame().isForceCivic(gc.getInfoTypeForString(lszCivics[0])):
		iChange = -1
	for szCivic in lszCivics:
		CyGame().changeForceCivicCount(gc.getInfoTypeForString(szCivic), iChange)

def spellDamageCaster(pCaster, iDamage):
	"The caster takes damage (it dies at 100, with a delay)"
	pCaster.changeDamage(iDamage, PlayerTypes.NO_PLAYER)
