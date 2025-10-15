#pragma once
#include "afxdialogex.h"
#include "resource.h"

class CEmailDialog : public CDialogEx {
    DECLARE_DYNAMIC(CEmailDialog)
public:
    CEmailDialog(CWnd* pParent = nullptr)
        : CDialogEx(IDD_EMAIL_DIALOG, pParent) {
    }

    virtual ~CEmailDialog() {}

    CString m_recipient; // 사용자가 입력한 이메일

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_EMAIL_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX) {
        CDialogEx::DoDataExchange(pDX);
        DDX_Text(pDX, IDC_EDIT_RECIPIENT, m_recipient);
    }

    virtual BOOL OnInitDialog() {
        CDialogEx::OnInitDialog();
        // 편의상 초기값(원하면 비워두세요)
        if (m_recipient.IsEmpty()) m_recipient = _T("");
        UpdateData(FALSE);
        return TRUE;
    }

    DECLARE_MESSAGE_MAP()
    afx_msg void OnOK() {
        UpdateData(TRUE);
        // 아주 간단한 형식 검증(필요하면 정규식으로 강화 가능)
        int at = m_recipient.Find(_T('@'));
        int dot = m_recipient.ReverseFind(_T('.'));
        if (at <= 0 || dot <= at + 1 || dot == m_recipient.GetLength() - 1) {
            AfxMessageBox(_T("올바른 이메일 주소를 입력하세요."));
            return;
        }
        CDialogEx::OnOK();
    }
};