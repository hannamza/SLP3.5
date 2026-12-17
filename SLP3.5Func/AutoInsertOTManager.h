#pragma once
class CAutoInsertOTManager : public TSingleton<CAutoInsertOTManager>
{
public:
	CAutoInsertOTManager();
	~CAutoInsertOTManager();

private:
	// valuable

	// Output Content - Output Type map (1대1 매칭)
	std::unordered_map<CString, CString, CStringHash> m_ocotMap;

	// Output Content - Output Type vector (문자열 포함 여부)
	std::vector<std::pair<CString, CString>> m_ocotVec;

	// Output Content - Output Type exception vector (1대1 매칭)
	std::vector<CString> m_ocotExEqualVec;

	// Output Content - Output Type exception vector (문자열 포함 여부)
	std::vector<CString> m_ocotExIncludVec;

	// 기본 데이터가 로드되었는지 여부
	BOOL m_bMappingDataLoaded;

	// mathod
public:
	// Output Content - Output Type mapping file parsing
	BOOL ParsingOCOTMappingFile(CExcelWrapper* xls);

	// 기본 데이터가 로드되었는지 여부 set
	void SetMappingDataLoaded(BOOL bLoaded);

	// 기본 데이터가 로드되었는지 여부 get
	BOOL GetMappingDataLoaded();

	// 출력 타입 자동 입력 예외에 해당하는 지 여부
	BOOL CheckAutoInsertOutputTypeException(CString strOutputContent);

	// 출력 타입 자동 입력에 해당하는 지 여부
	std::pair<BOOL, CString> CheckAutoInsertOutputType(CString strOutputContent);
};

