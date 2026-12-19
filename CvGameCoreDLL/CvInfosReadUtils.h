#pragma once

// CvInfosReadUtils.h (added by Trait Workshop)
//
// XML reading helpers shared by the info files (CvInfos.cpp, CvInfoTags.cpp, CvTraitInfo.cpp, CvSpellInfo.cpp). They are
// defined in CvInfoTags.cpp.

#ifndef CV_INFOS_READ_UTILS_H
#define CV_INFOS_READ_UTILS_H

class CvXMLLoadUtility;
class FDataStreamBase;
struct BuildingChange;

void readTypeList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, std::vector<int>& aiTypes);
void readTypeList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, std::vector<CvString>& aszTypes);
void readTypeValueList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szValueTag, int iNumInfos, std::vector<int>& aiValues);
void readTypeStringValueList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szValueTag, std::vector<CvString>& aszTypes, std::vector<int>& aiValues);
void readYieldChanges(CvXMLLoadUtility* pXML, const TCHAR* szTag, int** ppiChanges);
void readYieldChanges(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szYieldsTag, std::vector<CvString>& aszTypes, std::vector< std::vector<int> >& aaiYields, bool bCommerce = false);
void resolveYieldChanges(const TCHAR* szListTag, const std::vector<CvString>& aszTypes, const std::vector< std::vector<int> >& aaiYields, int iNumInfos, std::vector< std::vector<int> >& aaiYieldChanges, int iNumValues = NUM_YIELD_TYPES, const TCHAR* szFile = "CIV4TraitInfos.xml");
void readCommerceChanges(CvXMLLoadUtility* pXML, const TCHAR* szTag, int** ppiChanges);
void readUpgradeAnywhereUnitCombats(CvXMLLoadUtility* pXML, bool** ppabUpgradeAnywhere, bool** ppabExcludeEnemy);

// The lists of the tags in the XML and in the cache of the infos (the read and write functions of CvInfos.cpp)
void readBuildingChanges(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szSourceTag, const TCHAR* szValueTag, int iSourceType, int iEffect, std::vector<BuildingChange>& aChanges);
void readBuildingChanges(FDataStreamBase* stream, std::vector<BuildingChange>& aChanges);
void writeBuildingChanges(FDataStreamBase* stream, const std::vector<BuildingChange>& aChanges);
void readIntTable(FDataStreamBase* stream, std::vector< std::vector<int> >& aaiTable, int iNumColumns);
void writeIntTable(FDataStreamBase* stream, const std::vector< std::vector<int> >& aaiTable, int iNumColumns);
void readOptionalArray(FDataStreamBase* stream, int** ppiArray, int iNum, bool bInStream);
void readPrereqOrTraits(CvXMLLoadUtility* pXML, std::vector<int>& aiPrereqOrTraits);
void readPrereqOrTraits(FDataStreamBase* stream, std::vector<int>& aiPrereqOrTraits);
void writePrereqOrTraits(FDataStreamBase* stream, const std::vector<int>& aiPrereqOrTraits);
void readSettledSpecialists(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, std::vector<int>& aiTypes, std::vector<int>& aiNums);
void readSettledSpecialists(FDataStreamBase* stream, std::vector<int>& aiTypes, std::vector<int>& aiNums);
void writeSettledSpecialists(FDataStreamBase* stream, const std::vector<int>& aiTypes, const std::vector<int>& aiNums);
void readTransformChanges(CvXMLLoadUtility* pXML, const char* szListTag, const char* szItemTag, const char* szFromTag, const char* szToTag, int iKind, std::vector< std::pair<int, int> >& aChanges);
void readTransformChanges(FDataStreamBase* stream, std::vector< std::pair<int, int> >& aChanges);
void writeTransformChanges(FDataStreamBase* stream, const std::vector< std::pair<int, int> >& aChanges);

#endif
