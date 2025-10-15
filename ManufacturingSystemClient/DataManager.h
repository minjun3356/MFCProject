#pragma once
#include <vector>

// 데이터를 담을 구조체 정의
struct ProductData {
    CString name;
    int production;
    int defects;
    int total;
    int discarded;
};

struct SummaryData {
    CString period; // 예: "15일", "8월"
    int totalProduction;
    int totalDefects;
    int totalDiscarded;
};

class CDataManager
{
public:
    CDataManager() {}
    ~CDataManager() {}

    // --- 기존 데이터 생성 함수들 ---
    void GetProductDataForDay(int nYear, int nMonth, int nDay, std::vector<ProductData>& lineA, std::vector<ProductData>& lineB);
    void GetSummaryDataForMonth(int nYear, int nMonth, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB);
    void GetSummaryDataForYear(int nYear, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB);

    // +++ 통신 시뮬레이션 함수 선언 (이 부분이 추가되었습니다) +++
    bool RequestData(const std::vector<CString>& items, CString& reason);
//    bool SendMail(const std::vector<CString>& items, const CString& toRecipient, CString& reason);

    bool SendMail(const CString& attachmentPath, const CString& toRecipient, CString& reason);

};
