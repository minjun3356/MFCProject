#pragma once
#include "afxdialogex.h"

// GDI+ 네임스페이스 사용을 위해 추가
namespace Gdiplus
{
	class Graphics;
	class Color;
}

// CGraphForm 대화 상자

class CGraphForm : public CDialogEx
{
	DECLARE_DYNAMIC(CGraphForm)

public:
	CGraphForm(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CGraphForm();

	// 1. DB 조회 함수 선언
	void LoadDataFromDB();

	// 2. 그래프 데이터 저장을 위한 멤버 변수 선언
	float m_dailyGoalRate;
	float m_weeklyGoalRate;
	float m_dailyDefectRates[3];
	float m_weeklyDefectRates[3];
	int m_hourlyProduction[24];
	int m_hourlyDefects[24];

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GRAPH_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	// GDI+ 토큰
	ULONG_PTR m_gdiplusToken;

	// --- 아래에 새로운 함수 선언들을 추가/수정했습니다 ---
	void DrawDashboard(CDC* pDC);
	void DrawGoalCharts(Gdiplus::Graphics& graphics, const CRect& rect);
	void DrawSingleDonutChart(Gdiplus::Graphics& graphics, const CRect& rect, CString title, float percentage, Gdiplus::Color color);
	void DrawDefectRateCharts(Gdiplus::Graphics& graphics, const CRect& rect);
	void DrawSingleBarChart(Gdiplus::Graphics& graphics, const CRect& rect, CString title, float data[], Gdiplus::Color colors[]);
	void DrawLineChart(Gdiplus::Graphics& graphics, const CRect& rect); // <<< 수정된 함수 선언


	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};