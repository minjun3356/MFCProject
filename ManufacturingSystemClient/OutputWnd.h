#pragma once

/////////////////////////////////////////////////////////////////////////////
// COutputList 창

class COutputList : public CListBox
{
	// 생성입니다.
public:
	COutputList() noexcept;

	// 구현입니다.
public:
	virtual ~COutputList();

protected:
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnEditCopy();
	afx_msg void OnEditClear();
	afx_msg void OnViewOutput();

	DECLARE_MESSAGE_MAP()
};

class COutputWnd : public CDockablePane
{
	// 생성입니다.
public:
	COutputWnd() noexcept;

	void UpdateFonts();
	void AddLog(const CString& strLog); // <<< 로그 추가 함수 선언

	// 특성입니다.
protected:
	CMFCTabCtrl	m_wndTabs;

	COutputList m_wndOutputBuild;
	COutputList m_wndOutputDebug;
	COutputList m_wndOutputFind;
	COutputList m_wndOutputLog; // <<< 로그 탭을 위한 멤버 변수 추가

protected:
	void FillBuildWindow();
	void FillDebugWindow();
	void FillFindWindow();

	void AdjustHorzScroll(CListBox& wndListBox);

	// 구현입니다.
public:
	virtual ~COutputWnd();

protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

	DECLARE_MESSAGE_MAP()
};