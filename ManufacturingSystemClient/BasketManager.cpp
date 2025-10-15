#include "pch.h"
#include "BasketManager.h"

CString CBasketManager::GetFullPath(CTreeCtrl* pTree, HTREEITEM hItem)
{
    CString strPath = _T("");
    CString strTemp = _T("");
    if (hItem == NULL) return strPath;
    while (hItem != NULL)
    {
        strTemp = pTree->GetItemText(hItem);
        if (strPath.IsEmpty())
        {
            strPath = strTemp;
        }
        else
        {
            strPath = strTemp + _T(" ") + strPath;
        }
        hItem = pTree->GetParentItem(hItem);
    }
    return strPath;
}

void CBasketManager::AddAllToBasket(CListCtrl* pBasketList, CTreeCtrl* pTree, HTREEITEM hSelectedItem)
{
    if (hSelectedItem == NULL)
    {
        AfxMessageBox(_T("먼저 기간을 선택해주세요."));
        return;
    }
    CString strItemText = GetFullPath(pTree, hSelectedItem);
    CString strBasketItem;
    strBasketItem.Format(_T("[%s] 전체 데이터"), strItemText);
    pBasketList->InsertItem(0, strBasketItem);
}

void CBasketManager::AddSelectedToBasket(CListCtrl* pBasketList, CListCtrl* pListA, CListCtrl* pListB, CTreeCtrl* pTree, HTREEITEM hSelectedItem)
{
    if (hSelectedItem == NULL)
    {
        AfxMessageBox(_T("먼저 기간을 선택해주세요."));
        return;
    }
    CString strDateText = GetFullPath(pTree, hSelectedItem);

    for (int i = 0; i < pListA->GetItemCount(); i++)
    {
        if (pListA->GetCheck(i))
        {
            CString strProductText = pListA->GetItemText(i, 0);
            CString strBasketItem;
            strBasketItem.Format(_T("[%s] A-Line %s 데이터"), strDateText, strProductText);
            pBasketList->InsertItem(0, strBasketItem);
        }
    }

    for (int i = 0; i < pListB->GetItemCount(); i++)
    {
        if (pListB->GetCheck(i))
        {
            CString strProductText = pListB->GetItemText(i, 0);
            CString strBasketItem;
            strBasketItem.Format(_T("[%s] B-Line %s 데이터"), strDateText, strProductText);
            pBasketList->InsertItem(0, strBasketItem);
        }
    }
}

void CBasketManager::DeleteSelectedFromBasket(CListCtrl* pBasketList)
{
    for (int i = pBasketList->GetItemCount() - 1; i >= 0; i--)
    {
        if (pBasketList->GetItemState(i, LVIS_SELECTED) == LVIS_SELECTED)
        {
            pBasketList->DeleteItem(i);
        }
    }
}