#pragma once
#include "DataManager.h" // DataManager의 구조체를 사용하기 위해 포함

class CDataPresenter
{
public:
    void SetProductViewColumns(CListCtrl* pListA, CListCtrl* pListB);
    void SetSummaryViewColumns(CListCtrl* pListA, CListCtrl* pListB, const CString& strHeader);

    void DisplayProductData(CListCtrl* pList, const std::vector<ProductData>& data);
    void DisplaySummaryData(CListCtrl* pList, const std::vector<SummaryData>& data);
};