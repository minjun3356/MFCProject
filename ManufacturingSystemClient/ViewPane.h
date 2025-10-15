#pragma once

#include "CDataForm.h"
#include "CGraphForm.h"

class CViewPane : public CDockablePane
{
public:
	CViewPane() noexcept;
	virtual ~CViewPane();

protected:
	CMFCTabCtrl	m_wndTabs;
	CDataForm* m_pDataForm;
	CGraphForm* m_pGraphForm;

	DECLARE_MESSAGE_MAP()
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};