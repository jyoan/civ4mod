// CvLiberation.cpp (added by Trait Workshop)
//
// The cities given back and held. A trait reacts to a liberation by OnCityLiberated of its Actions, PyOnCityLiberated or
// Liberation (CvPlayer::doLiberationTraits). The names of the cities given back that had been taken by conquest are kept.
// Agendas of the leaders: the attitude toward a player for each city it has given back (AGENDA_LIBERATED_CITIES) and for each
// city it holds that it took by conquest from an enemy it is at war with (AGENDA_OCCUPIED_CITIES), no further from 0 than
// iMaxAttitudeChange.
// The AI gives back a city it conquers when its leader has LiberateAttitudeThreshold, or a trait of it reacts to a liberation
// (AI_liberateCity).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvInfos.h"
#include "CvGameCoreUtils.h"


// --- CvPlayer

// CvCity::liberate: this player gave pCity to eLiberatedPlayer; bConquest: it had taken it by conquest
void CvPlayer::doCityLiberated(CvCity* pCity, PlayerTypes eLiberatedPlayer, bool bConquest)
{
	if (bConquest)
	{
		m_aszLiberatedCities.push_back(pCity->getNameKey());
	}

	doTraitPythonHook(TRAIT_PYHOOK_CITY_LIBERATED, CvTraitHookArgs().addCity(pCity).addInt(eLiberatedPlayer).addInt(bConquest));
}

int CvPlayer::getNumLiberations() const
{
	return (int)m_aszLiberatedCities.size();
}

// The name keys of the cities this player holds that it took by conquest from an enemy it is at war with
void CvPlayer::getOccupiedCityNames(std::vector<CvWString>& aszNames) const
{
	CvCity* pLoopCity;
	PlayerTypes eOriginalOwner;
	int iLoop;

	aszNames.clear();
	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		eOriginalOwner = pLoopCity->getOriginalOwner();
		if (eOriginalOwner != NO_PLAYER && eOriginalOwner != BARBARIAN_PLAYER && pLoopCity->isAcquiredByConquest()
			&& atWar(getTeam(), GET_PLAYER(eOriginalOwner).getTeam()))
		{
			aszNames.push_back(pLoopCity->getNameKey());
		}
	}
}

// The name keys of the cities that an agenda counts for this player
void CvPlayer::getAgendaCityNames(AgendaTypes eAgenda, std::vector<CvWString>& aszNames) const
{
	aszNames.clear();

	switch (eAgenda)
	{
	case AGENDA_LIBERATED_CITIES:
		aszNames = m_aszLiberatedCities;
		break;
	case AGENDA_OCCUPIED_CITIES:
		getOccupiedCityNames(aszNames);
		break;
	default:
		break;
	}
}

int CvPlayer::getNumOccupiedCities() const
{
	std::vector<CvWString> aszNames;

	getOccupiedCityNames(aszNames);
	return (int)aszNames.size();
}


// --- CvPlayerAI

// AI_conquerCity: gives pCity back. True if it did: pCity is gone then. Only as the popup of a human offers it (a team mate, a
// vassal or open borders), with open borders to a player it likes as much as LiberateAttitudeThreshold
bool CvPlayerAI::AI_liberateCity(CvCity* pCity)
{
	int iThreshold = GC.getLeaderHeadInfo(getPersonalityType()).getLiberateAttitudeThreshold();
	PlayerTypes ePlayer;

	// A leader without LiberateAttitudeThreshold does it only for a trait that reacts to it, from cautious on
	if (iThreshold == NO_ATTITUDE)
	{
		if (!hasTraitEvent(TRAIT_PYHOOK_CITY_LIBERATED) && getLiberationGreatGenerals() <= 0 && getLiberationAttitudeChange() <= 0)
		{
			return false;
		}
		iThreshold = ATTITUDE_CAUTIOUS;
	}

	ePlayer = pCity->getLiberationPlayer(true);
	if (ePlayer == NO_PLAYER || ePlayer == getID())
	{
		return false;
	}

	const TeamTypes eOtherTeam = GET_PLAYER(ePlayer).getTeam();

	if (eOtherTeam != getTeam() && !GET_TEAM(eOtherTeam).isVassal(getTeam()))
	{
		if (!GET_TEAM(getTeam()).isOpenBorders(eOtherTeam) || AI_getAttitude(ePlayer) < iThreshold)
		{
			return false;
		}
	}

	pCity->liberate(true);
	return true;
}

// AI_getAttitudeVal: one of the Agendas of the leader of this player toward ePlayer
int CvPlayerAI::AI_getAgendaAttitude(PlayerTypes ePlayer, AgendaTypes eAgenda) const
{
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(getPersonalityType());
	std::vector<CvWString> aszNames;
	int iValue;
	int iMax;

	// The cities are counted only for a leader that cares
	if (kLeader.getAgendaAttitudeChange(eAgenda) == 0)
	{
		return 0;
	}

	GET_PLAYER(ePlayer).getAgendaCityNames(eAgenda, aszNames);
	iValue = kLeader.getAgendaAttitudeChange(eAgenda) * (int)aszNames.size();
	iMax = kLeader.getAgendaMaxAttitudeChange(eAgenda);

	return ((iMax >= 0) ? range(iValue, -iMax, iMax) : iValue);	// -1: no limit
}

// All of them
int CvPlayerAI::AI_getAgendaAttitude(PlayerTypes ePlayer) const
{
	int iAttitude = 0;
	int iI;

	for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
	{
		iAttitude += AI_getAgendaAttitude(ePlayer, (AgendaTypes)iI);
	}

	return iAttitude;
}
