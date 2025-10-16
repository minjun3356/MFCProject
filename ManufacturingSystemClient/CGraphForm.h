#pragma once
#include "afxdialogex.h"
#include <afxdb.h>

namespace Gdiplus
{
	class Graphics;
	class Color;
}

class CGraphForm : public CDialogEx
{
	DECLARE_DYNAMIC(CGraphForm)

public:
	CGraphForm(CWnd* pParent = nullptr);
	virtual ~CGraphForm();

	void LoadDataFromDB();

	int m_dailyProductionCount;
	int m_dailyDefectCount;
	int m_monthlyProductionCount;
	int m_monthlyDefectCount;

	// --- 1단계 추가: 꺾은선 그래프용 데이터 변수 ---
	int m_hourlyProduction[24]; // 시간대별 생산량
	int m_hourlyDefects[24];    // 시간대별 불량품 수
	// --- 여기까지 ---

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GRAPH_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

	ULONG_PTR m_gdiplusToken;

	void DrawDashboard(CDC* pDC);
	void DrawProductionCharts(Gdiplus::Graphics& graphics, const CRect& rect);
	void DrawProductionDonutChart(Gdiplus::Graphics& graphics, const CRect& rect, CString title, int productionCount, int defectCount, Gdiplus::Color color);
	void DrawLineChart(Gdiplus::Graphics& graphics, const CRect& rect);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};