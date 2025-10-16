#pragma once
#include "afxdialogex.h"
#include <opencv2/opencv.hpp>
#include <sw/redis++/redis++.h>
#include <vector>
#include <string>

// UI 업데이트를 위한 사용자 정의 메시지 ID
#define WM_USER_UPDATE_FRAME (WM_USER + 101)

// Redis 구독을 위한 쓰레드 함수 선언
UINT RedisSubscriberThread(LPVOID pParam);

// CMonitoringForm 대화 상자
class CMonitoringForm : public CDialogEx
{
	DECLARE_DYNAMIC(CMonitoringForm)

public:
	CMonitoringForm(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CMonitoringForm();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MONITORING_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnUpdateFrame(WPARAM wParam, LPARAM lParam);
};