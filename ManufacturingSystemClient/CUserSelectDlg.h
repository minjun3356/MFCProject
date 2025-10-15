#pragma once
#include <afxdialogex.h>


// CUserSelectDlg 대화 상자

class CUserSelectDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CUserSelectDlg)

public:
	CUserSelectDlg(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CUserSelectDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_UserSelect };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	CListCtrl m_userList;
	afx_msg void OnBnClickedButtonUserSelect();
	afx_msg void OnBnClickedButtonAddUser();
	afx_msg void OnBnClickedButtonDeleteUser();
	afx_msg void OnBnClickedButtonRollChange();	
	CString m_strSearchKeyword;
	afx_msg void OnBnClickedButtonUserSearch();
	afx_msg void OnBnClickedButtonShowAll();
	void LoadUserList(CString strWhereClause = _T(""));
};
