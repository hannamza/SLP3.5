#include "stdafx.h"
#include "AutoInsertOTManager.h"


CAutoInsertOTManager::CAutoInsertOTManager()
{
	m_bMappingDataLoaded = FALSE;
	m_ocotMap.reserve(MAX_EQUIP_INFO_ITEM_COUNT);
	m_ocotVec.reserve(MAX_EQUIP_INFO_ITEM_COUNT);
	m_ocotExEqualVec.reserve(MAX_EQUIP_INFO_ITEM_COUNT);
	m_ocotExIncludVec.reserve(MAX_EQUIP_INFO_ITEM_COUNT);
}


CAutoInsertOTManager::~CAutoInsertOTManager()
{
}

BOOL CAutoInsertOTManager::ParsingOCOTMappingFile(CExcelWrapper* xls)
{
	CString strSheetName = _T("");
	CString strOutputContent = _T("");
	CString strOutputType = _T("");
	CString strCompareType = _T("");

	int nSheetCnt = xls->GetSheetCount();

	for (int nSheet = 0; nSheet < nSheetCnt; nSheet++)
	{
		if (xls->SetWorkSheetChange(nSheet + 1) == FALSE)
			continue;
		strSheetName = xls->GetSheetName(nSheet + 1);

		if (strSheetName.CompareNoCase(EXCEL_SHEET_OCOT_MAPPING) == 0)
		{
			// 데이터 초기화
			m_ocotMap.clear();
			m_ocotVec.clear();

			//헤더 이후부터
			for (int nRow = EXCEL_ENUM_OCOT_MAPPING_SHEET::ROW_LIST_START; nRow < MAX_ROM_OUTPUT_TYPE_COUNT + EXCEL_ENUM_OCOT_MAPPING_SHEET::ROW_LIST_START; nRow++)
			{
				strOutputContent = xls->GetItemText(nRow, EXCEL_ENUM_OCOT_MAPPING_SHEET::COLUMN_OUTPUT_CONTENT);
				strOutputContent.Trim();

				//출력 내용이 기준이므로 이 값이 없으면 리스트가 더이상 없다고 판단하고 루프 종료
				if (strOutputContent.IsEmpty())
					break;

				strOutputType = xls->GetItemText(nRow, EXCEL_ENUM_OCOT_MAPPING_SHEET::COLUMN_OUTPUT_TYPE);
				strOutputType.Trim();
				strCompareType = xls->GetItemText(nRow, EXCEL_ENUM_OCOT_MAPPING_SHEET::COLUMN_COMPARE_TYPE);
				int nCompareType = _wtoi(strCompareType);

				if (nCompareType == OMCT_EQUAL)
				{
					m_ocotMap[strOutputContent] = strOutputType;
				}
				else if (nCompareType == OMCT_INCLUDE)
				{
					auto pair = std::make_pair(strOutputContent, strOutputType);
					m_ocotVec.push_back(pair);
				}
			}
		}

		if (strSheetName.CompareNoCase(EXCEL_SHEET_OCOT_MAPPING_EXCEPTION) == 0)
		{
			// 데이터 초기화
			m_ocotExEqualVec.clear();
			m_ocotExIncludVec.clear();

			//헤더 이후부터
			for (int nRow = EXCEL_ENUM_OCOT_EXCEPTION_SHEET::ROW_LIST_START; nRow < MAX_ROM_OUTPUT_TYPE_COUNT + EXCEL_ENUM_OCOT_EXCEPTION_SHEET::ROW_LIST_START; nRow++)
			{
				strOutputContent = xls->GetItemText(nRow, EXCEL_ENUM_OCOT_EXCEPTION_SHEET::COLUMN_OUTPUT_CONTENT);
				strOutputContent.Trim();

				//출력 내용이 기준이므로 이 값이 없으면 리스트가 더이상 없다고 판단하고 루프 종료
				if (strOutputContent.IsEmpty())
					break;

				strCompareType = xls->GetItemText(nRow, EXCEL_ENUM_OCOT_EXCEPTION_SHEET::COLUMN_COMPARE_TYPE);
				int nCompareType = _wtoi(strCompareType);

				if (nCompareType == OMCT_EQUAL)
				{
					m_ocotExEqualVec.push_back(strOutputContent);
				}
				else if (nCompareType == OMCT_INCLUDE)
				{
					m_ocotExIncludVec.push_back(strOutputContent);
				}
			}
		}
	}

	return TRUE;
}

void CAutoInsertOTManager::SetMappingDataLoaded(BOOL bLoaded)
{
	m_bMappingDataLoaded = bLoaded;
}

BOOL CAutoInsertOTManager::GetMappingDataLoaded()
{
	return m_bMappingDataLoaded;
}

BOOL CAutoInsertOTManager::CheckAutoInsertOutputTypeException(CString strOutputContent)
{
	// 일치 비교를 먼저 수행 후 못찾으면 포함 비교를 수행
	for (auto item : m_ocotExEqualVec)
	{
		if (item.Compare(strOutputContent) == 0)
		{
			return TRUE;
		}
	}

	for (auto item : m_ocotExIncludVec)
	{
		if (strOutputContent.Find(item) != -1)
		{
			return TRUE;
		}
	}

	return FALSE;
}

std::pair<BOOL, CString> CAutoInsertOTManager::CheckAutoInsertOutputType(CString strOutputContent)
{
	auto ret = std::make_pair(FALSE, _T(""));

	// 일치 비교를 먼저 수행 후 못찾으면 포함 비교를 수행
	auto iter = m_ocotMap.find(strOutputContent);
	if (iter != m_ocotMap.end())
	{
		ret.first = TRUE;			// 찾기 결과
		ret.second = iter->second;	// 출력 타입

		return ret;
	}
	else
	{
		for (auto item : m_ocotVec)
		{
			CString strItem = _T("");
			strItem = item.first;

			if (strOutputContent.Find(strItem) != -1)
			{
				ret.first = TRUE;
				ret.second = item.second;

				return ret;
			}
		}
	}

	return ret;
}