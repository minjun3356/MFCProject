#include "pch.h"
#include "framework.h"
#include "ViewPane.h"
#include "Resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CViewPane::CViewPane() noexcept
{
	m_pDataForm = nullptr;
	m_pGraphForm = nullptr;
}

CViewPane::~CViewPane()
{
}

BEGIN_MESSAGE_MAP(CViewPane, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

int CViewPane::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	// 탭 컨트롤을 생성합니다.
	if (!m_wndTabs.Create(CMFCTabCtrl::STYLE_FLAT, CRect(0, 0, 0, 0), this, 1))
	{
		TRACE0("탭 컨트롤을 만들 수 없습니다.\n");
		return -1;
	}

	// 탭에 표시될 두 개의 Form을 생성합니다.
	m_pDataForm = new CDataForm();
	m_pDataForm->Create(IDD_DATA_FORM, &m_wndTabs);
	m_pGraphForm = new CGraphForm();
	m_pGraphForm->Create(IDD_GRAPH_FORM, &m_wndTabs);

	// 탭을 추가하고 Form 윈도우를 연결합니다.
	m_wndTabs.AddTab(m_pDataForm, _T("데이터 조회"), 0);
	m_wndTabs.AddTab(m_pGraphForm, _T("그래프 조회"), 1);

	return 0;
}

void CViewPane::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	// 탭 컨트롤의 크기를 Pane 크기에 맞게 조절합니다.
	if (m_wndTabs.GetSafeHwnd())
	{
		m_wndTabs.SetWindowPos(nullptr, 0, 0, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
	}
}