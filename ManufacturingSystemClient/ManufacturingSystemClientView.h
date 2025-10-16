#pragma once

#include "CDataForm.h"
#include "CGraphForm.h"
#include "CMonitoringForm.h" // <<< 새로 추가
#include "ManufacturingSystemClientDoc.h"

class CManufacturingSystemClientView : public CFormView
{
protected: // serialization에서만 만들어집니다.
	CManufacturingSystemClientView() noexcept;
	DECLARE_DYNCREATE(CManufacturingSystemClientView)

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MANUFACTURINGSYSTEMCLIENT_FORM };
#endif

public:
	CManufacturingSystemClientDoc* GetDocument() const;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual void OnInitialUpdate(); // 생성 후 처음 호출되었습니다.

public:
	virtual ~CManufacturingSystemClientView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	// 탭 컨트롤 및 탭에 표시될 다이얼로그 멤버 변수
	CTabCtrl m_wndTab;
	CDataForm* m_pDataForm;
	CGraphForm* m_pGraphForm;
	CMonitoringForm* m_pMonitoringForm; // <<< 새로 추가

protected:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTcnSelchangeMainTab(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG
inline CManufacturingSystemClientDoc* CManufacturingSystemClientView::GetDocument() const
{
	return reinterpret_cast<CManufacturingSystemClientDoc*>(m_pDocument);
}
#endif