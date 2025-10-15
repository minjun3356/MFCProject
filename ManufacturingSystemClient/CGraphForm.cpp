#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "CGraphForm.h"
#include "afxdialogex.h"

// GDI+ 라이브러리 사용을 위한 설정
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;


// CGraphForm 대화 상자

IMPLEMENT_DYNAMIC(CGraphForm, CDialogEx)

CGraphForm::CGraphForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GRAPH_FORM, pParent)
{
	// GDI+ 초기화
	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
}

CGraphForm::~CGraphForm()
{
	// GDI+ 해제
	GdiplusShutdown(m_gdiplusToken);
}

void CGraphForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGraphForm, CDialogEx)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CGraphForm 메시지 처리기

BOOL CGraphForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	return TRUE;
}

void CGraphForm::OnPaint()
{
	CPaintDC dc(this);
	DrawDashboard(&dc); // 대시보드 그리기 함수 호출
}

// --- 여러 그래프를 그리는 메인 함수 ---
void CGraphForm::DrawDashboard(CDC* pDC)
{
	Graphics graphics(pDC->m_hDC);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias); // 부드럽게 그리기

	CRect rect;
	GetClientRect(&rect); // CGraphForm 자신의 크기를 가져옵니다.

	// 전체 배경색
	SolidBrush backBrush(Color(255, 255, 255, 255));
	graphics.FillRectangle(&backBrush, 0, 0, rect.Width(), rect.Height());

	// --- 화면 영역 분할 ---
	CRect rectTopLeft(0, 0, rect.Width() / 2, rect.Height() / 2);
	CRect rectTopRight(rect.Width() / 2, 0, rect.Width(), rect.Height() / 2);
	CRect rectBottom(0, rect.Height() / 2, rect.Width(), rect.Height());

	// --- 각 영역에 그래프 그리기 ---
	DrawGoalCharts(graphics, rectTopLeft);
	DrawDefectRateCharts(graphics, rectTopRight);
	DrawLineChart(graphics, rectBottom); // <<< 수정된 함수 호출
}

// --- 1. 왼쪽 위에 두 개의 도넛 차트 그리기 ---
void CGraphForm::DrawGoalCharts(Graphics& graphics, const CRect& rect)
{
	// 왼쪽 위 영역을 다시 반으로 나누어 두 개의 차트 공간을 만듭니다.
	CRect rectDaily(rect.left, rect.top, rect.left + rect.Width() / 2, rect.bottom);
	CRect rectWeekly(rect.left + rect.Width() / 2, rect.top, rect.right, rect.bottom);

	// 샘플 데이터
	float dailyRate = 95.5f;
	float weeklyRate = 89.2f;

	// 헬퍼 함수를 호출하여 각각의 도넛 차트를 그립니다.
	DrawSingleDonutChart(graphics, rectDaily, _T("일일 목표 달성률"), dailyRate, Color(255, 99, 132, 255)); // 파란색 계열
	DrawSingleDonutChart(graphics, rectWeekly, _T("주간 목표 달성률"), weeklyRate, Color(255, 77, 184, 112)); // 녹색 계열
}

// --- 도넛 차트 하나를 그리는 헬퍼 함수 ---
void CGraphForm::DrawSingleDonutChart(Graphics& graphics, const CRect& rect, CString title, float percentage, Gdiplus::Color color)
{
	// 폰트 설정
	FontFamily fontFamily(L"Arial");
	Gdiplus::Font titleFont(&fontFamily, 12, FontStyleBold, UnitPixel);
	Gdiplus::Font percentFont(&fontFamily, 18, FontStyleBold, UnitPixel);
	SolidBrush textBrush(Color(255, 0, 0, 0));
	StringFormat format;
	format.SetAlignment(StringAlignmentCenter);
	format.SetLineAlignment(StringAlignmentCenter);

	// 제목 그리기
	PointF titlePoint((REAL)(rect.left + rect.Width() / 2), (REAL)(rect.top + 20));
	graphics.DrawString((const WCHAR*)title, -1, &titleFont, titlePoint, &format, &textBrush);

	// 차트 영역 계산
	int diameter = min(rect.Width(), rect.Height()) - 60;
	int holeSize = diameter / 2;
	Rect pieRect(rect.left + (rect.Width() - diameter) / 2,
		rect.top + (rect.Height() - diameter) / 2,
		diameter,
		diameter);

	// 배경(전체 100%) 원 그리기 (회색)
	SolidBrush backPieBrush(Color(255, 224, 224, 224));
	graphics.FillPie(&backPieBrush, pieRect, 0.0f, 360.0f);

	// 달성률 그리기 (지정된 색상)
	SolidBrush forePieBrush(color);
	graphics.FillPie(&forePieBrush, pieRect, -90.0f, percentage * 3.6f);

	// 가운데 구멍 뚫기 (흰색)
	SolidBrush holeBrush(Color(255, 255, 255, 255));
	graphics.FillEllipse(&holeBrush,
		pieRect.X + (diameter - holeSize) / 2,
		pieRect.Y + (diameter - holeSize) / 2,
		holeSize,
		holeSize);

	// 가운데 텍스트(%) 그리기
	CString strRate;
	strRate.Format(_T("%.1f%%"), percentage);
	PointF percentPoint((REAL)pieRect.GetLeft() + (REAL)pieRect.Width / 2.0f, (REAL)pieRect.GetTop() + (REAL)pieRect.Height / 2.0f);
	graphics.DrawString((const WCHAR*)strRate, -1, &percentFont, percentPoint, &format, &textBrush);
}


// --- 2. 오른쪽 위에 두 개의 막대 그래프 그리기 ---
void CGraphForm::DrawDefectRateCharts(Graphics& graphics, const CRect& rect)
{
	// 오른쪽 위 영역을 다시 반으로 나누어 두 개의 차트 공간을 만듭니다.
	CRect rectDaily(rect.left, rect.top, rect.left + rect.Width() / 2, rect.bottom);
	CRect rectWeekly(rect.left + rect.Width() / 2, rect.top, rect.right, rect.bottom);

	// 샘플 데이터
	float dailyData[] = { 5.2f, 12.1f, 3.5f }; // 일일 불량률
	float weeklyData[] = { 4.8f, 10.5f, 4.1f }; // 주간 불량률
	Color colors[] = { Color(255, 255, 102, 102), Color(255, 102, 178, 255), Color(255, 102, 255, 102) };

	// 헬퍼 함수를 호출하여 각각의 막대 그래프를 그립니다.
	DrawSingleBarChart(graphics, rectDaily, _T("일일 제품별 불량률"), dailyData, colors);
	DrawSingleBarChart(graphics, rectWeekly, _T("주간 제품별 불량률"), weeklyData, colors);
}

// --- 막대 그래프 하나를 그리는 헬퍼 함수 ---
void CGraphForm::DrawSingleBarChart(Graphics& graphics, const CRect& rect, CString title, float data[], Gdiplus::Color colors[])
{
	CString labels[] = { _T("CPU"), _T("GPU"), _T("RAM") };

	// 폰트 설정
	FontFamily fontFamily(L"Arial");
	Gdiplus::Font titleFont(&fontFamily, 12, FontStyleBold, UnitPixel);
	Gdiplus::Font labelFont(&fontFamily, 10, FontStyleRegular, UnitPixel);
	SolidBrush textBrush(Color(255, 0, 0, 0));
	StringFormat centerFormat, rightFormat;
	centerFormat.SetAlignment(StringAlignmentCenter);
	rightFormat.SetAlignment(StringAlignmentFar);

	// 제목 그리기
	PointF titlePoint((REAL)(rect.left + rect.Width() / 2), (REAL)(rect.top + 20));
	graphics.DrawString((const WCHAR*)title, -1, &titleFont, titlePoint, &centerFormat, &textBrush);

	// Y축 및 막대 위치 계산
	int barWidth = 25;
	int spacing = 15;
	int chartHeight = rect.Height() - 70;
	int bottomY = rect.bottom - 30;
	int leftX = rect.left + 40; // Y축을 그릴 왼쪽 여백
	int startX = leftX + 10;

	// Y축 선 그리기
	Pen axisPen(Color(255, 128, 128, 128), 1);
	graphics.DrawLine(&axisPen, leftX, rect.top + 35, leftX, bottomY);

	// Y축 눈금 및 레이블 그리기
	int maxRate = 15; // 최대 불량률 15%로 가정
	int tickCount = 3; // 5, 10, 15% 세 개의 눈금
	for (int i = 1; i <= tickCount; ++i)
	{
		float rate = (float)i * (maxRate / tickCount);
		int yPos = bottomY - (int)(rate / maxRate * chartHeight);

		graphics.DrawLine(&axisPen, leftX - 5, yPos, leftX, yPos);

		CString strRate;
		strRate.Format(_T("%.0f%%"), rate);
		PointF ratePoint((REAL)(leftX - 7), (REAL)(yPos - 7));
		graphics.DrawString((const WCHAR*)strRate, -1, &labelFont, ratePoint, &rightFormat, &textBrush);
	}

	// 막대 그래프 그리기
	for (int i = 0; i < 3; ++i)
	{
		int barHeight = (int)(data[i] / maxRate * chartHeight);
		int currentX = startX + i * (barWidth + spacing);

		SolidBrush brush(colors[i]);
		graphics.FillRectangle(&brush, currentX, bottomY - barHeight, barWidth, barHeight);

		// X축 레이블 그리기
		PointF pointF((REAL)currentX + barWidth / 2, (REAL)(bottomY + 5));
		graphics.DrawString((const WCHAR*)labels[i], -1, &labelFont, pointF, &centerFormat, &textBrush);
	}
}

// --- 3. 아래쪽에 꺾은선 그래프 그리기 (수정됨) ---
void CGraphForm::DrawLineChart(Graphics& graphics, const CRect& rect)
{
	// 샘플 데이터 (24시간)
	int productionData[] = { 10, 12, 11, 15, 20, 30, 50, 80, 120, 130, 110, 90, 85, 88, 95, 115, 100, 70, 60, 40, 35, 20, 15, 10 };
	int defectData[] = { 1, 0, 1, 2, 2, 3, 5, 8, 10, 11, 9, 8, 7, 9, 11, 12, 8, 5, 6, 4, 3, 2, 1, 1 };
	const int dataCount = 24;

	// 폰트 및 펜 설정
	FontFamily fontFamily(L"Arial");
	Gdiplus::Font titleFont(&fontFamily, 14, FontStyleBold, UnitPixel);
	Gdiplus::Font labelFont(&fontFamily, 10, FontStyleRegular, UnitPixel);
	SolidBrush textBrush(Color(255, 0, 0, 0));
	StringFormat centerFormat, rightFormat;
	centerFormat.SetAlignment(StringAlignmentCenter);
	rightFormat.SetAlignment(StringAlignmentFar);
	Pen axisPen(Color(255, 180, 180, 180));
	Pen productionPen(Color(255, 99, 132, 255), 2.0f); // 생산량 선 (파란색)
	Pen defectPen(Color(255, 255, 99, 132), 2.0f);   // 불량품 선 (빨간색)

	// 제목 그리기
	PointF titlePoint((REAL)(rect.left + rect.Width() / 2), (REAL)(rect.top + 20));
	graphics.DrawString(L"시간대별 생산량 및 불량품 추이", -1, &titleFont, titlePoint, &centerFormat, &textBrush);

	// 차트 영역 계산
	int chartHeight = rect.Height() - 80;
	int chartWidth = rect.Width() - 80;
	int bottomY = rect.bottom - 40;
	int leftX = rect.left + 50;

	// X, Y축 그리기
	graphics.DrawLine(&axisPen, leftX, rect.top + 40, leftX, bottomY); // Y축
	graphics.DrawLine(&axisPen, leftX, bottomY, rect.right - 30, bottomY); // X축

	// Y축 눈금 그리기 (최대 생산량 기준)
	int maxProduction = 150;
	for (int i = 1; i <= 3; i++)
	{
		int value = i * (maxProduction / 3);
		int yPos = bottomY - (int)((float)value / maxProduction * chartHeight);
		CString strValue;
		strValue.Format(_T("%d"), value);
		PointF valuePoint((REAL)(leftX - 7), (REAL)(yPos - 7));
		graphics.DrawString((const WCHAR*)strValue, -1, &labelFont, valuePoint, &rightFormat, &textBrush);
	}

	// X축 눈금 그리기 (6시간 간격)
	float xInterval = (float)chartWidth / (dataCount - 1);
	for (int i = 0; i < dataCount; i += 6)
	{
		int xPos = leftX + (int)(i * xInterval);
		CString strLabel;
		strLabel.Format(_T("%d시"), i);
		PointF labelPoint((REAL)xPos, (REAL)(bottomY + 5));
		graphics.DrawString((const WCHAR*)strLabel, -1, &labelFont, labelPoint, &centerFormat, &textBrush);
	}

	// 데이터 포인트 배열 생성
	PointF* productionPoints = new PointF[dataCount];
	PointF* defectPoints = new PointF[dataCount];
	for (int i = 0; i < dataCount; i++)
	{
		float x = (float)(leftX + i * xInterval);
		float yProduction = (float)(bottomY - ((float)productionData[i] / maxProduction * chartHeight));
		float yDefect = (float)(bottomY - ((float)defectData[i] / maxProduction * chartHeight));
		productionPoints[i] = PointF(x, yProduction);
		defectPoints[i] = PointF(x, yDefect);
	}

	// 선 그리기
	graphics.DrawLines(&productionPen, productionPoints, dataCount);
	graphics.DrawLines(&defectPen, defectPoints, dataCount);

	delete[] productionPoints;
	delete[] defectPoints;
}