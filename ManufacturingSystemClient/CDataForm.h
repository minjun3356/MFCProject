// CDataForm.h
#pragma once

#include "ManufacturingSystemClientDoc.h"
#include <afxcoll.h> // CStringArray를 사용하기 위해 추가

// CDataForm 대화 상자

class CDataForm : public CDialogEx
{
	DECLARE_DYNAMIC(CDataForm)

public:
	CDataForm(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDataForm();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DATA_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

private:
	// UI 컨트롤 멤버 변수
	CTreeCtrl m_ctrlDateTree;
	CListCtrl m_ctrlListALine;
	CListCtrl m_ctrlListBLine;
	CListCtrl m_ctrlBasketList;

	// --- 검색 기능에 필요한 멤버 변수 ---
	CEdit m_ctrlEditSearch;       // IDC_EDIT_SEARCH 컨트롤 변수
	CStringArray m_originalBasketData; // '전송 바구니' 원본 데이터 저장용
	HTREEITEM m_hUserSelectedItem; // 사용자가 '직접' 선택한 트리 아이템을 저장
	bool m_bDialogInitialized; // 다이얼로그 초기화 완료 플래그

	// 헬퍼 함수
	CString GetFullPath(HTREEITEM hItem);
	void UpdateDataView(HTREEITEM hSelectedItem);
	void SetProductViewColumns();
	void SetSummaryViewColumns(CString strHeader);
	void UpdateOriginalBasketData(); // <<-- 이 함수 선언이 추가되었습니다.

	// --- 정렬 관련 멤버 변수 추가 ---
	int m_nSortColumnA;
	bool m_bSortAscendingA;
	int m_nSortColumnB;
	bool m_bSortAscendingB;

	// --- 정렬에 사용될 static 콜백 함수 ---
	static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

public:
	// 메시지 맵 함수
	afx_msg void OnBnClickedButtonAddAll();
	afx_msg void OnBnClickedButtonAddSelected();
	afx_msg void OnBnClickedButtonViewData();
	afx_msg void OnBnClickedButtonSendMail();
	afx_msg void OnTvnSelchangedDateTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonDeleteSelected();
	afx_msg void OnLvnKeydownBasketList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonExportFile();
	// --- 리스트 컨트롤 헤더 클릭 메시지 핸들러 추가 ---
	afx_msg void OnLvnColumnClickListALine(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLvnColumnClickListBLine(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonUserSelect();
	afx_msg void OnBnClickedButtonFactoryControl();
	afx_msg void OnEnChangeEditSearch();
	afx_msg void OnNMCustomdrawBasketList(NMHDR* pNMHDR, LRESULT* pResult);
};