#pragma once

// CvStartBias.h (added by Trait Workshop)
//
// The start bias of the civilization and the traits of a player (CvStartBias.cpp), for CvPlayer::findStartingPlot.

#ifndef CV_START_BIAS_H
#define CV_START_BIAS_H

#include "CvInfos.h"

class CvPlayer;
class CvPlot;

// Start bias of the civilization and the traits of a player (added by Trait Workshop), summed once before the plots are compared
struct StartBias
{
	int iCoastal;
	int iRiver;
	int iLake;
	std::vector<StartBiasLatitude> aLatitudes;	// a bonus only on a land area that can hold a city
	int iHillTerrain;
	int iPeakTerrain;
	std::vector<int> aiTerrain;
	std::vector<int> aiFeature;
	std::vector<int> aiBonus;
};

bool buildStartBias(const CvPlayer& kPlayer, StartBias& kBias);
int getStartBiasPercent(const CvPlot* pPlot, const StartBias& kBias);

#endif
