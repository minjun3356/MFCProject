#include "pch.h"
#include "DataPresenter.h"

void CDataPresenter::SetProductViewColumns(CListCtrl* pListA, CListCtrl* pListB)
{
    while (pListA->DeleteColumn(0));
    while (pListB->DeleteColumn(0));

    pListA->InsertColumn(0, _T("Á¦Ç°¸í"), LVCFMT_CENTER, 100);
    pListA->InsertColumn(1, _T("»ý»ê·®"), LVCFMT_RIGHT, 50);
    pListA->InsertColumn(2, _T("ºÒ·®"), LVCFMT_RIGHT, 50);
    pListA->InsertColumn(3, _T("ÇÕ°è"), LVCFMT_RIGHT, 50);
    pListA->InsertColumn(4, _T("Æó±â"), LVCFMT_RIGHT, 50);

    pListB->InsertColumn(0, _T("Á¦Ç°¸í"), LVCFMT_CENTER, 100);
    pListB->InsertColumn(1, _T("»ý»ê·®"), LVCFMT_RIGHT, 50);
    pListB->InsertColumn(2, _T("ºÒ·®"), LVCFMT_RIGHT, 50);
    pListB->InsertColumn(3, _T("ÇÕ°è"), LVCFMT_RIGHT, 50);
    pListB->InsertColumn(4, _T("Æó±â"), LVCFMT_RIGHT, 50);
}

void CDataPresenter::SetSummaryViewColumns(CListCtrl* pListA, CListCtrl* pListB, const CString& strHeader)
{
    while (pListA->DeleteColumn(0));
    while (pListB->DeleteColumn(0));

    pListA->InsertColumn(0, strHeader, LVCFMT_CENTER, 100);
    pListA->InsertColumn(1, _T("ÃÑ»ý»ê·®"), LVCFMT_RIGHT, 80);
    pListA->InsertColumn(2, _T("ÃÑºÒ·®"), LVCFMT_RIGHT, 80);
    pListA->InsertColumn(3, _T("ÃÑÆó±â"), LVCFMT_RIGHT, 80);

    pListB->InsertColumn(0, strHeader, LVCFMT_CENTER, 100);
    pListB->InsertColumn(1, _T("ÃÑ»ý»ê·®"), LVCFMT_RIGHT, 80);
    pListB->InsertColumn(2, _T("ÃÑºÒ·®"), LVCFMT_RIGHT, 80);
    pListB->InsertColumn(3, _T("ÃÑÆó±â"), LVCFMT_RIGHT, 80);
}

void CDataPresenter::DisplayProductData(CListCtrl* pList, const std::vector<ProductData>& data)
{
    CString strValue;
    pList->DeleteAllItems();
    for (int i = 0; i < data.size(); ++i)
    {
        int nIndex = pList->InsertItem(i, data[i].name);
        strValue.Format(_T("%d"), data[i].production); pList->SetItemText(nIndex, 1, strValue);
        strValue.Format(_T("%d"), data[i].defects);    pList->SetItemText(nIndex, 2, strValue);
        strValue.Format(_T("%d"), data[i].total);      pList->SetItemText(nIndex, 3, strValue);
        strValue.Format(_T("%d"), data[i].discarded);  pList->SetItemText(nIndex, 4, strValue);
    }
}

void CDataPresenter::DisplaySummaryData(CListCtrl* pList, const std::vector<SummaryData>& data)
{
    CString strValue;
    pList->DeleteAllItems();
    for (int i = 0; i < data.size(); ++i)
    {
        int nIndex = pList->InsertItem(i, data[i].period);
        strValue.Format(_T("%d"), data[i].totalProduction); pList->SetItemText(nIndex, 1, strValue);
        strValue.Format(_T("%d"), data[i].totalDefects);    pList->SetItemText(nIndex, 2, strValue);
        strValue.Format(_T("%d"), data[i].totalDiscarded);  pList->SetItemText(nIndex, 3, strValue);
    }
}