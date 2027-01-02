#pragma once

// CvExtraTrainedUnits.h (added by Trait Workshop)
//
// ExtraTrainedUnits of the traits and the buildings: units that come with a unit trained in a city. See CvExtraTrainedUnits.cpp.

#ifndef CV_EXTRA_TRAINED_UNITS_H
#define CV_EXTRA_TRAINED_UNITS_H

class CvXMLLoadUtility;
class FDataStreamBase;

// One ExtraTrainedUnit, in CvExtraTrainedUnits.cpp: a type with vectors here is more than the compiler can take in CyInfoInterface3.cpp
// (docs/code-layout.md)
struct CvExtraTrainedUnit;

class CvExtraTrainedUnitList
{
public:
	CvExtraTrainedUnitList();
	CvExtraTrainedUnitList(const CvExtraTrainedUnitList& kOther);
	~CvExtraTrainedUnitList();
	CvExtraTrainedUnitList& operator=(const CvExtraTrainedUnitList& kOther);

	void read(CvXMLLoadUtility* pXML);
	void read(FDataStreamBase* pStream);
	void write(FDataStreamBase* pStream) const;
	void clear();
	void resolveUnits(const char* szOwner);	// after the units are loaded

	bool isEmpty() const;
	int getNumEntries() const;
	const CvExtraTrainedUnit& getEntry(int iEntry) const;
	int getCostPercent(int iUnit) const;
	int getUnitsPercent(int iUnit) const;	// extra units for 100 trained units

protected:
	CvExtraTrainedUnit* m_paEntries;
	int m_iNumEntries;

	void setNumEntries(int iNum);
};

// The traits and the buildings, after all infos are loaded (called by resolveTraitWorkshopTypes)
void resolveExtraTrainedUnits();

#endif
