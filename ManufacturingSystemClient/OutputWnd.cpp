#include "pch.h"
#include "framework.h"

#include "OutputWnd.h"
#include "Resource.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COutputWnd

COutputWnd::COutputWnd() noexcept
{
}

COutputWnd::~COutputWnd()
{
}

BEGIN_MESSAGE_MAP(COutputWnd, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

int COutputWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// 탭 창을 만듭니다.
	if (!m_wndTabs.Create(CMFCTabCtrl::STYLE_FLAT, rectDummy, this, 1))
	{
		TRACE0("출력 창을 만들 수 없습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	// 출력 창을 만듭니다.
	const DWORD dwStyle = LBS_NOINTEGRALHEIGHT | WS_CHILD | WS_VISIBLE | WS_HSCROLL | WS_VSCROLL;

	if (!m_wndOutputBuild.Create(dwStyle, rectDummy, &m_wndTabs, 2) ||
		!m_wndOutputDebug.Create(dwStyle, rectDummy, &m_wndTabs, 3) ||
		!m_wndOutputFind.Create(dwStyle, rectDummy, &m_wndTabs, 4) ||
		!m_wndOutputLog.Create(dwStyle, rectDummy, &m_wndTabs, 5)) // <<< 5번 ID로 시스템 로그 창 생성
	{
		TRACE0("출력 창을 만들 수 없습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	UpdateFonts();

	// 탭에 창을 연결합니다.
	m_wndTabs.AddTab(&m_wndOutputBuild, _T("빌드"), (UINT)0);
	m_wndTabs.AddTab(&m_wndOutputDebug, _T("디버그"), (UINT)1);
	m_wndTabs.AddTab(&m_wndOutputFind, _T("결과 찾기"), (UINT)2);
	m_wndTabs.AddTab(&m_wndOutputLog, _T("시스템 로그"), (UINT)3); // <<< 시스템 로그 탭 추가

	// =================================================================
	// ** 2단계 추가: 파일에서 과거 로그를 불러오는 코드 **
	// =================================================================
	try
	{
		// '읽기' 모드로 로그 파일을 엽니다.
		CStdioFile logFile(_T("system_log.txt"), CFile::modeRead | CFile::typeText);

		CString strLine;
		// 파일의 끝까지 한 줄씩 읽어서 리스트 박스에 추가합니다.
		while (logFile.ReadString(strLine))
		{
			m_wndOutputLog.AddString(strLine);
		}

		logFile.Close();

		// 스크롤을 항상 맨 아래로 이동시켜 최신 로그가 보이게 합니다.
		int nCount = m_wndOutputLog.GetCount();
		if (nCount > 0)
		{
			m_wndOutputLog.SetTopIndex(nCount - 1);
		}
	}
	catch (CFileException* e)
	{
		// 파일이 없거나 읽기 오류가 발생해도 프로그램은 정상 실행됩니다.
		// (첫 실행 시에는 파일이 없는 것이 정상이므로 오류 메시지를 보여줄 필요는 없습니다.)
		e->Delete();
	}
	// =================================================================

	return 0;
}

void COutputWnd::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	// Tab 컨트롤은 전체 클라이언트 영역을 처리해야 합니다.
	m_wndTabs.SetWindowPos(nullptr, -1, -1, cx, cy, SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
}

void COutputWnd::AdjustHorzScroll(CListBox& wndListBox)
{
	CClientDC dc(this);
	CFont* pOldFont = dc.SelectObject(&afxGlobalData.fontRegular);

	int cxExtentMax = 0;

	for (int i = 0; i < wndListBox.GetCount(); i++)
	{
		CString strItem;
		wndListBox.GetText(i, strItem);

		cxExtentMax = max(cxExtentMax, (int)dc.GetTextExtent(strItem).cx);
	}

	wndListBox.SetHorizontalExtent(cxExtentMax);
	dc.SelectObject(pOldFont);
}

void COutputWnd::FillBuildWindow()
{
	m_wndOutputBuild.AddString(_T("여기에 빌드 출력이 표시됩니다."));
	m_wndOutputBuild.AddString(_T("출력이 목록 뷰 행에 표시되지만"));
	m_wndOutputBuild.AddString(_T("표시 방법을 원하는 대로 변경할 수 있습니다."));
}

void COutputWnd::FillDebugWindow()
{
	m_wndOutputDebug.AddString(_T("여기에 디버그 출력이 표시됩니다."));
}

void COutputWnd::FillFindWindow()
{
	m_wndOutputFind.AddString(_T("여기에 찾기 출력이 표시됩니다."));
}

void COutputWnd::UpdateFonts()
{
	m_wndOutputBuild.SetFont(&afxGlobalData.fontRegular);
	m_wndOutputDebug.SetFont(&afxGlobalData.fontRegular);
	m_wndOutputFind.SetFont(&afxGlobalData.fontRegular);
	m_wndOutputLog.SetFont(&afxGlobalData.fontRegular); // <<< 로그 창 폰트 설정 추가
}

// +++ 로그 추가 함수 구현 +++
void COutputWnd::AddLog(const CString& strLog)
{
	// =================================================================
	// ** 최종 수정 코드 **
	// =================================================================

	// 1. 날짜와 시간이 모두 포함된 최종 로그 메시지를 딱 한 번만 만듭니다.
	CTime t = CTime::GetCurrentTime();
	CString strFinalMessage;
	strFinalMessage.Format(_T("[%s] %s"), t.Format(_T("%Y-%m-%d %H:%M:%S")), strLog);

	// 2. 완성된 메시지를 리스트 박스(화면)에 추가합니다.
	m_wndOutputLog.AddString(strFinalMessage);
	m_wndOutputLog.SetTopIndex(m_wndOutputLog.GetCount() - 1);

	// 3. 동일하게 완성된 메시지를 파일에 저장합니다.
	try
	{
		CStdioFile logFile(_T("system_log.txt"), CFile::modeCreate | CFile::modeNoTruncate | CFile::modeWrite | CFile::typeText);
		logFile.SeekToEnd();
		logFile.WriteString(strFinalMessage + _T("\n")); // 여기에 strFinalMessage를 사용합니다.
		logFile.Close();
	}
	catch (CFileException* e)
	{
		e->ReportError();
		e->Delete();
	}
	// =================================================================

	// 로그가 추가되면 시스템 로그 탭을 활성화하여 바로 보여줌
	m_wndTabs.SetActiveTab(3);
}


/////////////////////////////////////////////////////////////////////////////
// COutputList1

COutputList::COutputList() noexcept
{
}

COutputList::~COutputList()
{
}

BEGIN_MESSAGE_MAP(COutputList, CListBox)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_COMMAND(ID_EDIT_CLEAR, OnEditClear)
	ON_COMMAND(ID_VIEW_OUTPUTWND, OnViewOutput)
	ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()
/////////////////////////////////////////////////////////////////////////////
// COutputList 메시지 처리기

void COutputList::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CMenu menu;
	menu.LoadMenu(IDR_OUTPUT_POPUP);

	CMenu* pSumMenu = menu.GetSubMenu(0);

	if (AfxGetMainWnd()->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
	{
		CMFCPopupMenu* pPopupMenu = new CMFCPopupMenu;

		if (!pPopupMenu->Create(this, point.x, point.y, (HMENU)pSumMenu->m_hMenu, FALSE, TRUE))
			return;

		((CMDIFrameWndEx*)AfxGetMainWnd())->OnShowPopupMenu(pPopupMenu);
		UpdateDialogControls(this, FALSE);
	}

	SetFocus();
}

void COutputList::OnEditCopy()
{
	MessageBox(_T("출력 복사"));
}

void COutputList::OnEditClear()
{
	MessageBox(_T("출력 지우기"));
}

void COutputList::OnViewOutput()
{
	CDockablePane* pParentBar = DYNAMIC_DOWNCAST(CDockablePane, GetOwner());
	CMDIFrameWndEx* pMainFrame = DYNAMIC_DOWNCAST(CMDIFrameWndEx, GetTopLevelFrame());

	if (pMainFrame != nullptr && pParentBar != nullptr)
	{
		pMainFrame->SetFocus();
		pMainFrame->ShowPane(pParentBar, FALSE, FALSE, FALSE);
		pMainFrame->RecalcLayout();

	}
}