#pragma once

class CBasketManager
{
public:
    CString GetFullPath(CTreeCtrl* pTree, HTREEITEM hItem);
    void AddAllToBasket(CListCtrl* pBasketList, CTreeCtrl* pTree, HTREEITEM hSelectedItem);
    void AddSelectedToBasket(CListCtrl* pBasketList, CListCtrl* pListA, CListCtrl* pListB, CTreeCtrl* pTree, HTREEITEM hSelectedItem);
    void DeleteSelectedFromBasket(CListCtrl* pBasketList);
};