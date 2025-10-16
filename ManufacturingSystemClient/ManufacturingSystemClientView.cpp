#include "pch.h"
#include "framework.h"
#include "ManufacturingSystemClient.h"

#include "ManufacturingSystemClientDoc.h"
#include "ManufacturingSystemClientView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CManufacturingSystemClientView

IMPLEMENT_DYNCREATE(CManufacturingSystemClientView, CFormView)

BEGIN_MESSAGE_MAP(CManufacturingSystemClientView, CFormView)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_MAIN_TAB, &CManufacturingSystemClientView::OnTcnSelchangeMainTab)
END_MESSAGE_MAP()

// CManufacturingSystemClientView 생성/소멸

CManufacturingSystemClientView::CManufacturingSystemClientView() noexcept
	: CFormView(IDD_MANUFACTURINGSYSTEMCLIENT_FORM)
{
	m_pDataForm = nullptr;
	m_pGraphForm = nullptr;
	m_pMonitoringForm = nullptr; // <<< 초기화 추가
}

CManufacturingSystemClientView::~CManufacturingSystemClientView()
{
}

void CManufacturingSystemClientView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAIN_TAB, m_wndTab);
}

void CManufacturingSystemClientView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

	// 탭 컨트롤에 탭 이름 추가
	m_wndTab.InsertItem(0, _T("데이터 조회"));
	m_wndTab.InsertItem(1, _T("그래프 조회"));
	m_wndTab.InsertItem(2, _T("실시간 모니터링")); // <<< 탭 추가

	// 탭 영역에 맞게 윈도우 크기를 가져옵니다.
	CRect rect;
	m_wndTab.GetClientRect(&rect);
	rect.top += 22; // 탭 높이만큼 아래로 이동

	// 데이터 폼을 생성하고 탭에 연결합니다.
	m_pDataForm = new CDataForm();
	m_pDataForm->Create(IDD_DATA_FORM, &m_wndTab);
	m_pDataForm->MoveWindow(&rect);
	m_pDataForm->ShowWindow(SW_SHOW); // 첫 탭이므로 보여줍니다.

	// 그래프 폼을 생성하고 탭에 연결합니다.
	m_pGraphForm = new CGraphForm();
	m_pGraphForm->Create(IDD_GRAPH_FORM, &m_wndTab);
	m_pGraphForm->MoveWindow(&rect);
	m_pGraphForm->ShowWindow(SW_HIDE); // 처음에는 숨겨둡니다.

	// --- 모니터링 폼 생성 추가 ---
	m_pMonitoringForm = new CMonitoringForm();
	m_pMonitoringForm->Create(IDD_MONITORING_FORM, &m_wndTab);
	m_pMonitoringForm->MoveWindow(&rect);
	m_pMonitoringForm->ShowWindow(SW_HIDE);
}

// CManufacturingSystemClientView 진단
#ifdef _DEBUG
void CManufacturingSystemClientView::AssertValid() const
{
	CFormView::AssertValid();
}

void CManufacturingSystemClientView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CManufacturingSystemClientDoc* CManufacturingSystemClientView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CManufacturingSystemClientDoc)));
	return (CManufacturingSystemClientDoc*)m_pDocument;
}
#endif //_DEBUG

// CManufacturingSystemClientView 메시지 처리기

void CManufacturingSystemClientView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	if (m_wndTab.GetSafeHwnd())
	{
		m_wndTab.MoveWindow(0, 0, cx, cy);

		CRect rect;
		m_wndTab.GetClientRect(&rect);
		rect.top += 22; // 탭 높이만큼 아래로 이동

		if (m_pDataForm && m_pDataForm->GetSafeHwnd())
			m_pDataForm->MoveWindow(&rect);
		if (m_pGraphForm && m_pGraphForm->GetSafeHwnd())
			m_pGraphForm->MoveWindow(&rect);
		if (m_pMonitoringForm && m_pMonitoringForm->GetSafeHwnd()) m_pMonitoringForm->MoveWindow(&rect); // <<< 추가
	}
}

// 탭 선택이 변경될 때 호출되는 함수
void CManufacturingSystemClientView::OnTcnSelchangeMainTab(NMHDR* pNMHDR, LRESULT* pResult)
{
	int nIndex = m_wndTab.GetCurSel();

	if (m_pDataForm) m_pDataForm->ShowWindow(SW_HIDE);
	if (m_pGraphForm) m_pGraphForm->ShowWindow(SW_HIDE);
	if (m_pMonitoringForm) m_pMonitoringForm->ShowWindow(SW_HIDE);

	if (nIndex == 0 && m_pDataForm) m_pDataForm->ShowWindow(SW_SHOW);
	else if (nIndex == 1 && m_pGraphForm)
	{
		// =================================================================
		// ** 3단계 수정 코드 **
		// '그래프 조회' 탭을 누를 때마다 DB에서 데이터를 새로고침합니다.
		// =================================================================
		m_pGraphForm->LoadDataFromDB(); // <<-- DB 조회 함수 호출!
		// =================================================================

		m_pGraphForm->ShowWindow(SW_SHOW);
	}
	else if (nIndex == 2 && m_pMonitoringForm) m_pMonitoringForm->ShowWindow(SW_SHOW);

	*pResult = 0;
}