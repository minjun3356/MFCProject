#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "CDataForm.h"
#include "DataManager.h"
#include "EmailDialog.h"
#include "afxdialogex.h"
#include "MainFrm.h"
#include <cstdlib>
#include <ctime>
#include <atlstr.h>
#include <afxdb.h>
#include "CUserSelectDlg.h"
#include "CAdminAuthDlg.h"
#include "CFactoryControlDlg.h"
// CDataForm 대화 상자

IMPLEMENT_DYNAMIC(CDataForm, CDialogEx)

// <<< 생성자 수정 >>>
CDataForm::CDataForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DATA_FORM, pParent)
{
	// 정렬 상태 변수 초기화
	m_nSortColumnA = -1;
	m_bSortAscendingA = true;
	m_nSortColumnB = -1;
	m_bSortAscendingB = true;

	m_hUserSelectedItem = NULL; // 선택된 아이템 핸들을 NULL로 초기화
			// m_bDialogInitialized = false; // 초기화 플래그를 false로 설정
}

CDataForm::~CDataForm()
{
}

void CDataForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DATE_TREE, m_ctrlDateTree);
	DDX_Control(pDX, IDC_LIST_A_LINE, m_ctrlListALine);
	DDX_Control(pDX, IDC_LIST_B_LINE, m_ctrlListBLine);
	DDX_Control(pDX, IDC_BASKET_LIST, m_ctrlBasketList);
	DDX_Control(pDX, IDC_EDIT_SEARCH, m_ctrlEditSearch);
}

// <<< 메시지 맵 수정 >>>
BEGIN_MESSAGE_MAP(CDataForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_ADD_ALL, &CDataForm::OnBnClickedButtonAddAll)
	ON_BN_CLICKED(IDC_BUTTON_ADD_SELECTED, &CDataForm::OnBnClickedButtonAddSelected)
	ON_BN_CLICKED(IDC_BUTTON_VIEW_DATA, &CDataForm::OnBnClickedButtonViewData)
	ON_BN_CLICKED(IDC_BUTTON_SEND_MAIL, &CDataForm::OnBnClickedButtonSendMail)
	ON_NOTIFY(TVN_SELCHANGED, IDC_DATE_TREE, &CDataForm::OnTvnSelchangedDateTree)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_SELECTED, &CDataForm::OnBnClickedButtonDeleteSelected)
	ON_NOTIFY(LVN_KEYDOWN, IDC_BASKET_LIST, &CDataForm::OnLvnKeydownBasketList)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT_FILE, &CDataForm::OnBnClickedButtonExportFile)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_A_LINE, &CDataForm::OnLvnColumnClickListALine)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_B_LINE, &CDataForm::OnLvnColumnClickListBLine)
	ON_BN_CLICKED(IDC_BUTTON_USER_SELECT, &CDataForm::OnBnClickedButtonUserSelect)
	ON_BN_CLICKED(IDC_BUTTON_FACTORY_CONTROL, &CDataForm::OnBnClickedButtonFactoryControl)
	ON_EN_CHANGE(IDC_EDIT_SEARCH, &CDataForm::OnEnChangeEditSearch)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_BASKET_LIST, &CDataForm::OnNMCustomdrawBasketList)
END_MESSAGE_MAP()

// CDataForm 메시지 처리기 (OnInitDialog 부터 GetFullPath 까지의 코드는 이전과 동일)

BOOL CDataForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_ctrlEditSearch.SetCueBanner(_T("ex) [2025년] 전체 데이터"));

	srand((unsigned int)time(NULL));

	// --- UI 컨트롤 초기화 코드 ---
	HTREEITEM h2024 = m_ctrlDateTree.InsertItem(_T("2024년"));
	HTREEITEM h2024_8 = m_ctrlDateTree.InsertItem(_T("8월"), h2024);
	m_ctrlDateTree.InsertItem(_T("15일"), h2024_8);
	m_ctrlDateTree.InsertItem(_T("16일"), h2024_8);

	HTREEITEM h2025 = m_ctrlDateTree.InsertItem(_T("2025년"));

	HTREEITEM h2025_9 = m_ctrlDateTree.InsertItem(_T("9월"), h2025);
	m_ctrlDateTree.InsertItem(_T("27일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("28일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("29일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("30일"), h2025_9);

	HTREEITEM h2025_10 = m_ctrlDateTree.InsertItem(_T("10월"), h2025);
	m_ctrlDateTree.InsertItem(_T("1일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("2일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("13일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("14일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("15일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("16일"), h2025_10);

	m_ctrlDateTree.Expand(h2024, TVE_EXPAND);
	m_ctrlDateTree.Expand(h2025, TVE_EXPAND);

	m_ctrlListALine.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);
	m_ctrlListBLine.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);
	m_ctrlBasketList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	m_ctrlBasketList.InsertColumn(0, _T("요청 항목"), LVCFMT_LEFT, 320);

	SetProductViewColumns();

			// 모든 초기화가 끝난 후, 트리 컨트롤의 자동 선택을 해제합니다.
			//m_ctrlDateTree.SelectItem(NULL);

	return TRUE;
}

void CDataForm::UpdateOriginalBasketData()
{
	// 기존 원본 데이터를 모두 지웁니다.
	m_originalBasketData.RemoveAll();

	// m_ctrlBasketList의 모든 아이템을 순회하며 원본 데이터 배열에 추가합니다.
	for (int i = 0; i < m_ctrlBasketList.GetItemCount(); i++)
	{
		// 0번째 열의 텍스트를 가져와 원본 데이터 배열에 저장합니다.
		m_originalBasketData.Add(m_ctrlBasketList.GetItemText(i, 0));
	}
}

void CDataForm::SetProductViewColumns()
{
	while (m_ctrlListALine.DeleteColumn(0));
	while (m_ctrlListBLine.DeleteColumn(0));

	// A-Line 컬럼 설정
	m_ctrlListALine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);    // device_name
	m_ctrlListALine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100); // component_name
	m_ctrlListALine.InsertColumn(2, _T("생산량"), LVCFMT_RIGHT, 50);
	m_ctrlListALine.InsertColumn(3, _T("불량"), LVCFMT_RIGHT, 50);
	m_ctrlListALine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 50);

	// B-Line 컬럼 설정
	m_ctrlListBLine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);    // device_name
	m_ctrlListBLine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100); // component_name
	m_ctrlListBLine.InsertColumn(2, _T("생산량"), LVCFMT_RIGHT, 50);
	m_ctrlListBLine.InsertColumn(3, _T("불량"), LVCFMT_RIGHT, 50);
	m_ctrlListBLine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 50);
}


void CDataForm::SetSummaryViewColumns(CString strHeader)
{
	while (m_ctrlListALine.DeleteColumn(0));
	while (m_ctrlListBLine.DeleteColumn(0));

	// A-Line 컬럼 설정
	m_ctrlListALine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(2, strHeader, LVCFMT_RIGHT, 80); // "월 총생산량" 또는 "년 총생산량"
	m_ctrlListALine.InsertColumn(3, _T("총 불량"), LVCFMT_RIGHT, 80);
	m_ctrlListALine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 80);

	// B-Line 컬럼 설정
	m_ctrlListBLine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(2, strHeader, LVCFMT_RIGHT, 80);
	m_ctrlListBLine.InsertColumn(3, _T("총 불량"), LVCFMT_RIGHT, 80);
	m_ctrlListBLine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 80);
}


void CDataForm::OnTvnSelchangedDateTree(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	*pResult = 0;

	// 사용자가 선택한 아이템을 멤버 변수에 저장합니다.
	if ((pNMTreeView->action & TVC_BYMOUSE) || (pNMTreeView->action & TVC_BYKEYBOARD))
	{
		// 사용자가 선택한 아이템을 멤버 변수에 저장합니다.
		m_hUserSelectedItem = pNMTreeView->itemNew.hItem;
	}

	if (m_hUserSelectedItem == NULL) return;

	m_ctrlListALine.DeleteAllItems();
	m_ctrlListBLine.DeleteAllItems();

	// GetSelectedItem() 대신 멤버 변수를 사용합니다.
	UpdateDataView(m_hUserSelectedItem);
}

void CDataForm::UpdateDataView(HTREEITEM hSelectedItem)
{
	HTREEITEM hParent = m_ctrlDateTree.GetParentItem(hSelectedItem);
	HTREEITEM hGrandParent = (hParent != NULL) ? m_ctrlDateTree.GetParentItem(hParent) : NULL;

	int nYear, nMonth, nDay;
	CString strValue;

	if (hGrandParent != NULL) // 일(Day) 노드 선택
	{
		SetProductViewColumns();
		nYear = _ttoi(m_ctrlDateTree.GetItemText(hGrandParent));
		nMonth = _ttoi(m_ctrlDateTree.GetItemText(hParent));
		nDay = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

		CDatabase db;
		CRecordset rs(&db);
		CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;");
		CString sql;

		try
		{
			// 1. DB 연결
			db.Open(NULL, FALSE, FALSE, sDsn);

			// 2. SQL 쿼리 생성 (예: 2025년 8월 15일)
			CString strDate;
			strDate.Format(_T("%04d-%02d-%02d"), nYear, nMonth, nDay);
			sql.Format(_T("SELECT device_name, component_name,quantity, defective, total FROM components_daily_snapshot WHERE snap_date = '%s'"), strDate);

			// 3. 쿼리 실행
			rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

			// 4. 리스트 컨트롤 채우기
			int a_line_index = 0;
			int b_line_index = 0;

			while (!rs.IsEOF()) // 결과가 끝날 때까지 반복
			{
				CString deviceName, componentName, quantity, defective, total;
				rs.GetFieldValue(_T("device_name"), deviceName);
				rs.GetFieldValue(_T("component_name"), componentName);
				rs.GetFieldValue(_T("quantity"), quantity);
				rs.GetFieldValue(_T("defective"), defective);
				rs.GetFieldValue(_T("total"), total);

				if (deviceName == _T("노트북") || deviceName == _T("TV")) // 이 부분은 실제 이름에 맞게 수정
				{
					// 변경 1: deviceName을 첫 컬럼(0)에 표시
					int nIndex = m_ctrlListALine.InsertItem(a_line_index++, deviceName);
					// 변경 2: componentName을 두 번째 컬럼(1)에 표시
					m_ctrlListALine.SetItemText(nIndex, 1, componentName);
					// 변경 3: 나머지 데이터 컬럼 인덱스 1씩 밀림
					m_ctrlListALine.SetItemText(nIndex, 2, quantity);
					m_ctrlListALine.SetItemText(nIndex, 3, defective);
					m_ctrlListALine.SetItemText(nIndex, 4, total);
					m_ctrlListALine.SetItemText(nIndex, 5, _T("0"));
				}
				else // 그 외에는 B-Line
				{
					int nIndex = m_ctrlListBLine.InsertItem(b_line_index++, deviceName);
					m_ctrlListBLine.SetItemText(nIndex, 1, componentName);
					m_ctrlListBLine.SetItemText(nIndex, 2, quantity);
					m_ctrlListBLine.SetItemText(nIndex, 3, defective);
					m_ctrlListBLine.SetItemText(nIndex, 4, total);
					m_ctrlListBLine.SetItemText(nIndex, 5, _T("0"));
				}

				rs.MoveNext();
			}
		}

		catch (CDBException* e)
		{
			AfxMessageBox(_T("DB 조회 중 오류 발생: ") + e->m_strError);
			e->Delete();
		}

		// 5. DB 연결 해제
		if (rs.IsOpen()) rs.Close();
		if (db.IsOpen()) db.Close();


		// A라인 데이터
	}
	else if (hParent != NULL) // 월(Month) 노드 선택
	{
		SetSummaryViewColumns(_T("월 총생산량"));
		nYear = _ttoi(m_ctrlDateTree.GetItemText(hParent));
		nMonth = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

		// 2. DB 연동 코드
		CDatabase db;
		CRecordset rs(&db);
		CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;");
		CString sql;

		try
		{
			db.Open(NULL, FALSE, FALSE, sDsn);

			// 3. 월별 집계 SQL 쿼리 생성
			sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot ")
				_T("FROM components_daily_snapshot ")
				_T("WHERE YEAR(snap_date) = %d AND MONTH(snap_date) = %d ")
				_T("GROUP BY device_name, component_name"), nYear, nMonth);

			rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

			// 4. 리스트 컨트롤 채우기
			int a_line_index = 0;
			int b_line_index = 0;
			while (!rs.IsEOF())
			{
				CString deviceName, componentName, quantity, defective, total;
				rs.GetFieldValue(_T("device_name"), deviceName);
				rs.GetFieldValue(_T("component_name"), componentName);
				rs.GetFieldValue(_T("qty"), quantity);
				rs.GetFieldValue(_T("def"), defective);
				rs.GetFieldValue(_T("tot"), total);

				// device_name 값에 따라 A/B 라인 구분
				if (deviceName.Find(_T("노트북")) != -1 || deviceName.Find(_T("TV")) != -1)
				{
					int nIndex = m_ctrlListALine.InsertItem(a_line_index++, deviceName);
					m_ctrlListALine.SetItemText(nIndex, 1, componentName);
					m_ctrlListALine.SetItemText(nIndex, 2, quantity);
					m_ctrlListALine.SetItemText(nIndex, 3, defective);
					m_ctrlListALine.SetItemText(nIndex, 4, total);
				}
				else
				{
					int nIndex = m_ctrlListBLine.InsertItem(b_line_index++, deviceName);
					m_ctrlListBLine.SetItemText(nIndex, 1, componentName);
					m_ctrlListBLine.SetItemText(nIndex, 2, quantity);
					m_ctrlListBLine.SetItemText(nIndex, 3, defective);
					m_ctrlListBLine.SetItemText(nIndex, 4, total);
				}
				rs.MoveNext();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("데이터베이스 조회 중 오류가 발생했습니다.\n") + e->m_strError);
			e->Delete();
		}

		if (rs.IsOpen()) rs.Close();
		if (db.IsOpen()) db.Close();
	}
	else // 년(Year) 노드 선택
	{
		SetSummaryViewColumns(_T("년 총생산량"));
		nYear = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

		// 2. DB 연동 코드
		CDatabase db;
		CRecordset rs(&db);
		CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;");
		CString sql;

		try
		{
			db.Open(NULL, FALSE, FALSE, sDsn);

			// 3. 년별 집계 SQL 쿼리 생성
			sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot ")
				_T("FROM components_daily_snapshot ")
				_T("WHERE YEAR(snap_date) = %d ")
				_T("GROUP BY device_name, component_name"), nYear);

			rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

			// 4. 리스트 컨트롤 채우기
			int a_line_index = 0;
			int b_line_index = 0;
			while (!rs.IsEOF())
			{
				CString deviceName, componentName, quantity, defective, total;
				rs.GetFieldValue(_T("device_name"), deviceName);
				rs.GetFieldValue(_T("component_name"), componentName);
				rs.GetFieldValue(_T("qty"), quantity);
				rs.GetFieldValue(_T("def"), defective);
				rs.GetFieldValue(_T("tot"), total);

				// device_name 값에 따라 A/B 라인 구분
				if (deviceName.Find(_T("TV")) != -1 || deviceName.Find(_T("노트북")) != -1)
				{
					int nIndex = m_ctrlListALine.InsertItem(a_line_index++, deviceName);
					m_ctrlListALine.SetItemText(nIndex, 1, componentName);
					m_ctrlListALine.SetItemText(nIndex, 2, quantity);
					m_ctrlListALine.SetItemText(nIndex, 3, defective);
					m_ctrlListALine.SetItemText(nIndex, 4, total);
				}
				else
				{
					int nIndex = m_ctrlListBLine.InsertItem(b_line_index++, deviceName);
					m_ctrlListBLine.SetItemText(nIndex, 1, componentName);
					m_ctrlListBLine.SetItemText(nIndex, 2, quantity);
					m_ctrlListBLine.SetItemText(nIndex, 3, defective);
					m_ctrlListBLine.SetItemText(nIndex, 4, total);
				}
				rs.MoveNext();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("데이터베이스 조회 중 오류가 발생했습니다.\n") + e->m_strError);
			e->Delete();
		}

		if (rs.IsOpen()) rs.Close();
		if (db.IsOpen()) db.Close();
	}
}

void CDataForm::OnBnClickedButtonAddAll()
{
	if (m_hUserSelectedItem == NULL)
	{
		AfxMessageBox(_T("전송 바구니에 담을 날짜를 먼저 선택해주세요."));
		return;
	}

	CString strItemText = GetFullPath(m_hUserSelectedItem);
	CString strBasketItem;

	// '일' 단위를 선택했는지 여부와 상관없이 항상 '전체 데이터'로 표시합니다.
	strBasketItem.Format(_T("[%s] 전체 데이터"), strItemText);

	m_ctrlBasketList.InsertItem(0, strBasketItem);

	UpdateOriginalBasketData();

	// 작업 완료 후, 트리 선택 상태를 초기화합니다.
	m_ctrlDateTree.SelectItem(NULL);
	m_hUserSelectedItem = NULL;
}

void CDataForm::OnBnClickedButtonAddSelected()
{
	if (m_hUserSelectedItem == NULL)
	{
		AfxMessageBox(_T("먼저 왼쪽 트리에서 기간을 선택해주세요."));
		return;
	}

	bool bIsAnyItemSelected = false;
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		if (m_ctrlListALine.GetCheck(i))
		{
			bIsAnyItemSelected = true;
			break;
		}
	}
	if (!bIsAnyItemSelected)
	{
		for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
		{
			if (m_ctrlListBLine.GetCheck(i))
			{
				bIsAnyItemSelected = true;
				break;
			}
		}
	}
	if (!bIsAnyItemSelected)
	{
		AfxMessageBox(_T("전송 바구니에 담을 항목을 체크박스로 선택해주세요."));
		return;
	}

	CString strDateText = GetFullPath(m_hUserSelectedItem);

	// A-Line 처리
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		if (m_ctrlListALine.GetCheck(i))
		{
			// 1. '생산품'(0번 컬럼)과 '생산 부품'(1번 컬럼) 텍스트를 모두 가져옵니다.
			CString strProductText = m_ctrlListALine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListALine.GetItemText(i, 1);
			CString strBasketItem;
			// 2. 두 정보를 조합하여 상세한 이름으로 만듭니다.
			strBasketItem.Format(_T("[%s] A-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);
			m_ctrlBasketList.InsertItem(0, strBasketItem);
		}
	}

	// B-Line 처리
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		if (m_ctrlListBLine.GetCheck(i))
		{
			// 1. '생산품'(0번 컬럼)과 '생산 부품'(1번 컬럼) 텍스트를 모두 가져옵니다.
			CString strProductText = m_ctrlListBLine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListBLine.GetItemText(i, 1);
			CString strBasketItem;
			// 2. 두 정보를 조합하여 상세한 이름으로 만듭니다.
			strBasketItem.Format(_T("[%s] B-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);
			m_ctrlBasketList.InsertItem(0, strBasketItem);
		}
	}

	UpdateOriginalBasketData();

	// 체크박스 해제
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		m_ctrlListALine.SetCheck(i, FALSE);
	}
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		m_ctrlListBLine.SetCheck(i, FALSE);
	}
}

void CDataForm::OnBnClickedButtonViewData()
{
	int nItemCount = m_ctrlBasketList.GetItemCount();
	if (nItemCount == 0)
	{
		AfxMessageBox(_T("조회할 항목을 먼저 바구니에 담아주세요."));
		return;
	}
	CString strMessage = _T("다음 항목들의 데이터를 서버에 요청합니다:\n\n");
	for (int i = 0; i < nItemCount; i++)
	{
		strMessage += m_ctrlBasketList.GetItemText(i, 0) + _T("\n");
	}
	AfxMessageBox(strMessage);

	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (pMainFrame != nullptr)
	{
		COutputWnd* pOutputWnd = pMainFrame->GetOutputWnd();
		if (pOutputWnd != nullptr)
		{
			pOutputWnd->AddLog(_T("데이터 조회를 성공적으로 완료했습니다."));
		}
	}

	m_ctrlBasketList.DeleteAllItems();
}

void CDataForm::OnBnClickedButtonSendMail()
{
	int nItemCount = m_ctrlBasketList.GetItemCount();
	if (nItemCount == 0)
	{
		AfxMessageBox(_T("전송할 항목을 먼저 바구니에 담아주세요."));
		return;
	}

	// 1) 이메일 입력 다이얼로그 표시
	CEmailDialog emailDlg;
	if (emailDlg.DoModal() != IDOK) {
		return; // 사용자가 취소
	}

	// 2) 바구니 항목 수집
	std::vector<CString> mailItems;
	mailItems.reserve(nItemCount);
	for (int i = 0; i < nItemCount; i++)
		mailItems.push_back(m_ctrlBasketList.GetItemText(i, 0));

	// 3) 메일 전송
	CDataManager dataManager;
	CString strReason;
	if (dataManager.SendMail(mailItems, emailDlg.m_recipient, strReason))
	{
		AfxMessageBox(_T("메일을 성공적으로 발송했습니다."));
		m_ctrlBasketList.DeleteAllItems(); // 성공 시 비우기
	}
	else
	{
		CString strMessage;
		strMessage.Format(_T("메일 발송에 실패했습니다.\n\n이유: %s"), strReason);
		AfxMessageBox(strMessage);
	}

	// 4) 로그 출력(기존 유지)
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	if (pMainFrame != nullptr)
	{
		COutputWnd* pOutputWnd = pMainFrame->GetOutputWnd();
		if (pOutputWnd != nullptr)
			pOutputWnd->AddLog(_T("메일 전송이 시도되었습니다."));
	}
}


CString CDataForm::GetFullPath(HTREEITEM hItem)
{
	CString strPath = _T("");
	CString strTemp = _T("");
	if (hItem == NULL) return strPath;
	while (hItem != NULL)
	{
		strTemp = m_ctrlDateTree.GetItemText(hItem);
		if (strPath.IsEmpty())
		{
			strPath = strTemp;
		}
		else
		{
			strPath = strTemp + _T(" ") + strPath;
		}
		hItem = m_ctrlDateTree.GetParentItem(hItem);
	}
	return strPath;
}

void CDataForm::OnBnClickedButtonDeleteSelected()
{
	for (int i = m_ctrlBasketList.GetItemCount() - 1; i >= 0; i--)
	{
		if (m_ctrlBasketList.GetItemState(i, LVIS_SELECTED) == LVIS_SELECTED)
		{
			m_ctrlBasketList.DeleteItem(i);
		}
	}
}

void CDataForm::OnLvnKeydownBasketList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if (pLVKeyDow->wVKey == VK_DELETE)
	{
		OnBnClickedButtonDeleteSelected();
	}
	*pResult = 0;
}

void CDataForm::OnBnClickedButtonExportFile()
{
	int nItemCount = m_ctrlBasketList.GetItemCount();
	if (nItemCount == 0)
	{
		AfxMessageBox(_T("내보낼 항목이 없습니다."));
		return;
	}

	CString strFilter = _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||");
	CFileDialog dlg(FALSE, _T("csv"), _T("ExportedData.csv"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, strFilter, this);

	if (dlg.DoModal() == IDOK)
	{
		CString strFilePath = dlg.GetPathName();
		CFile file;
		CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();

		if (file.Open(strFilePath, CFile::modeCreate | CFile::modeWrite))
		{
			const unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
			file.Write(bom, sizeof(bom));

			for (int i = 0; i < nItemCount; i++)
			{
				CString strItem = m_ctrlBasketList.GetItemText(i, 0);
				strItem += _T("\r\n");

				CT2A utf8Str(strItem, CP_UTF8);

				file.Write((LPCSTR)utf8Str, strlen((LPCSTR)utf8Str));
			}
			file.Close();

			if (pMainFrame != nullptr)
			{
				COutputWnd* pOutputWnd = pMainFrame->GetOutputWnd();
				if (pOutputWnd != nullptr)
				{
					pOutputWnd->AddLog(_T("파일 내보내기를 성공적으로 완료했습니다: ") + strFilePath);
				}
			}
			m_ctrlBasketList.DeleteAllItems();
		}
		else
		{
			if (pMainFrame != nullptr)
			{
				COutputWnd* pOutputWnd = pMainFrame->GetOutputWnd();
				if (pOutputWnd != nullptr)
				{
					pOutputWnd->AddLog(_T("파일 내보내기에 실패했습니다. 파일을 쓸 수 없습니다."));
				}
			}
			AfxMessageBox(_T("파일을 저장하는 데 실패했습니다."));
		}
	}
}


// <<< 아래 3개의 함수가 새로 추가되었습니다. >>>

// 리스트 컨트롤의 항목들을 비교하기 위한 콜백 함수
int CALLBACK CDataForm::CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	// 정렬에 필요한 정보들을 가져옵니다.
	CListCtrl* pListCtrl = (CListCtrl*)lParamSort;
	int nSortColumn = (int)(pListCtrl->GetDlgCtrlID() == IDC_LIST_A_LINE ?
		((CDataForm*)pListCtrl->GetParent())->m_nSortColumnA : ((CDataForm*)pListCtrl->GetParent())->m_nSortColumnB);
	bool bAscending = (pListCtrl->GetDlgCtrlID() == IDC_LIST_A_LINE ?
		((CDataForm*)pListCtrl->GetParent())->m_bSortAscendingA : ((CDataForm*)pListCtrl->GetParent())->m_bSortAscendingB);

	CString strItem1 = pListCtrl->GetItemText(lParam1, nSortColumn);
	CString strItem2 = pListCtrl->GetItemText(lParam2, nSortColumn);

	int result = 0;
	// 첫 번째 열(제품명)은 문자열로, 나머지는 숫자로 비교합니다.
	if (nSortColumn == 0)
	{
		result = strItem1.Compare(strItem2);
	}
	else
	{
		int num1 = _ttoi(strItem1);
		int num2 = _ttoi(strItem2);
		if (num1 < num2) result = -1;
		else if (num1 > num2) result = 1;
		else result = 0;
	}

	return bAscending ? result : -result; // 정렬 방향에 따라 결과 반환
}


// A-Line 리스트 컨트롤의 헤더를 클릭했을 때 호출되는 함수
void CDataForm::OnLvnColumnClickListALine(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (m_nSortColumnA == pNMLV->iSubItem)
	{
		// 같은 열을 다시 클릭하면 정렬 순서 변경
		m_bSortAscendingA = !m_bSortAscendingA;
	}
	else
	{
		// 다른 열을 클릭하면 오름차순으로 초기화
		m_nSortColumnA = pNMLV->iSubItem;
		m_bSortAscendingA = true;
	}

	// SortItemsEx 함수를 사용하여 정렬 수행
	m_ctrlListALine.SortItemsEx(CompareFunc, (DWORD_PTR)&m_ctrlListALine);

	*pResult = 0;
}

// B-Line 리스트 컨트롤의 헤더를 클릭했을 때 호출되는 함수
void CDataForm::OnLvnColumnClickListBLine(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (m_nSortColumnB == pNMLV->iSubItem)
	{
		m_bSortAscendingB = !m_bSortAscendingB;
	}
	else
	{
		m_nSortColumnB = pNMLV->iSubItem;
		m_bSortAscendingB = true;
	}

	m_ctrlListBLine.SortItemsEx(CompareFunc, (DWORD_PTR)&m_ctrlListBLine);

	*pResult = 0;
}
void CDataForm::OnBnClickedButtonUserSelect()
{
	CAdminAuthDlg authDlg;
	if (authDlg.DoModal() == IDOK)
	{
		// 2. 사용자가 입력한 비밀번호를 가져옵니다. (ID 가져오는 코드 삭제)
		CString strPassword = authDlg.m_strPassword;

		// 3. 입력값 유효성 검사 (비밀번호만 확인)
		if (strPassword.IsEmpty())
		{
			AfxMessageBox(_T("비밀번호를 입력해주세요."));
			return;
		}

		// --- DB에서 해당 정보와 일치하는 관리자 계정이 있는지 확인 ---
		CDatabase db;
		CRecordset rs(&db);
		try
		{
			// DB 연결
			CString sDsn;
			sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;"));
			db.OpenEx(sDsn, CDatabase::noOdbcDialog);

			// SQL Injection 방지를 위한 따옴표 처리
			strPassword.Replace(_T("'"), _T("''"));

			// 4. 비밀번호가 일치하고 role이 'admin'인 사용자가 있는지 확인하는 SELECT 쿼리 (WHERE 조건 변경)
			CString strSQL;
			strSQL.Format(_T("SELECT * FROM users WHERE password_hash = '%s' AND role = 'admin'"),
				strPassword);

			rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

			// 5. 쿼리 결과 확인
			if (rs.IsEOF())
			{
				// 결과가 없으면 인증 실패
				AfxMessageBox(_T("비밀번호가 잘못되었거나 관리자 계정이 아닙니다."), MB_ICONERROR);
			}
			else
			{
				// 결과가 있으면 인증 성공!
				AfxMessageBox(_T("관리자 인증에 성공했습니다."));

				// 사용자 관리 다이얼로그(CUserSelectDlg)를 엽니다.
				CUserSelectDlg userSelectDlg;
				userSelectDlg.DoModal();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("DB 오류: ") + e->m_strError);
			e->Delete();
		}

		// 리소스 정리
		if (rs.IsOpen())
			rs.Close();
		if (db.IsOpen())
			db.Close();
	}
}

void CDataForm::OnBnClickedButtonFactoryControl()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CAdminAuthDlg authDlg;
	if (authDlg.DoModal() == IDOK)
	{
		// 2. 사용자가 입력한 비밀번호를 가져옵니다. (ID 가져오는 코드 삭제)
		CString strPassword = authDlg.m_strPassword;

		// 3. 입력값 유효성 검사 (비밀번호만 확인)
		if (strPassword.IsEmpty())
		{
			AfxMessageBox(_T("비밀번호를 입력해주세요."));
			return;
		}

		// --- DB에서 해당 정보와 일치하는 관리자 계정이 있는지 확인 ---
		CDatabase db;
		CRecordset rs(&db);
		try
		{
			// DB 연결
			CString sDsn;
			sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;"));
			db.OpenEx(sDsn, CDatabase::noOdbcDialog);

			// SQL Injection 방지를 위한 따옴표 처리
			strPassword.Replace(_T("'"), _T("''"));

			// 4. 비밀번호가 일치하고 role이 'admin'인 사용자가 있는지 확인하는 SELECT 쿼리 (WHERE 조건 변경)
			CString strSQL;
			strSQL.Format(_T("SELECT * FROM users WHERE password_hash = '%s' AND role = 'admin'"),
				strPassword);

			rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

			// 5. 쿼리 결과 확인
			if (rs.IsEOF())
			{
				// 결과가 없으면 인증 실패
				AfxMessageBox(_T("비밀번호가 잘못되었거나 관리자 계정이 아닙니다."), MB_ICONERROR);
			}
			else
			{
				// 결과가 있으면 인증 성공!
				AfxMessageBox(_T("관리자 인증에 성공했습니다."));

				// 사용자 관리 다이얼로그(CUserSelectDlg)를 엽니다.
				CFactoryControlDlg factoryDlg;
				factoryDlg.DoModal();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("DB 오류: ") + e->m_strError);
			e->Delete();
		}

		// 리소스 정리
		if (rs.IsOpen())
			rs.Close();
		if (db.IsOpen())
			db.Close();
	}

}

void CDataForm::OnEnChangeEditSearch()
{
	CString searchText;
	m_ctrlEditSearch.GetWindowText(searchText);

	// 화면 업데이트를 잠시 멈춰 깜빡임을 방지합니다.
	m_ctrlBasketList.SetRedraw(FALSE);

	// '전송 바구니' 리스트를 모두 비웁니다.
	m_ctrlBasketList.DeleteAllItems();

	// 검색어가 비어있으면 원본 데이터로 전체 복구합니다.
	if (searchText.IsEmpty())
	{
		for (INT_PTR i = 0; i < m_originalBasketData.GetSize(); i++)
		{
			m_ctrlBasketList.InsertItem(i, m_originalBasketData.GetAt(i));
		}
	}
	else // 검색어가 있으면 필터링을 수행합니다.
	{
		CString lowerSearchText = searchText;
		lowerSearchText.MakeLower();

		int nFilteredItemIndex = 0;
		for (INT_PTR i = 0; i < m_originalBasketData.GetSize(); i++)
		{
			CString originalText = m_originalBasketData.GetAt(i);
			CString lowerOriginalText = originalText;
			lowerOriginalText.MakeLower();

			if (lowerOriginalText.Find(lowerSearchText) != -1)
			{
				m_ctrlBasketList.InsertItem(nFilteredItemIndex++, originalText);
			}
		}
	}

	// 화면 업데이트를 다시 시작하고, 변경된 내용을 그리도록 합니다.
	m_ctrlBasketList.SetRedraw(TRUE);
	m_ctrlBasketList.Invalidate();
}

void CDataForm::OnNMCustomdrawBasketList(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMLVCUSTOMDRAW* pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);
	*pResult = CDRF_DODEFAULT;

	if (pLVCD->nmcd.dwDrawStage == CDDS_PREPAINT)
	{
		*pResult = CDRF_NOTIFYITEMDRAW;
	}
	else if (pLVCD->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
	{
		*pResult = CDRF_NOTIFYSUBITEMDRAW;
	}
	else if (pLVCD->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM))
	{
		CDC* pDC = CDC::FromHandle(pLVCD->nmcd.hdc);
		CRect rcItem;
		m_ctrlBasketList.GetSubItemRect(pLVCD->nmcd.dwItemSpec, pLVCD->iSubItem, LVIR_LABEL, rcItem);

		// 배경을 항상 흰색으로 칠합니다.
		pDC->FillSolidRect(&rcItem, RGB(255, 255, 255));
		pDC->SetBkMode(TRANSPARENT);

		CString searchText;
		m_ctrlEditSearch.GetWindowText(searchText);
		CString itemText = m_ctrlBasketList.GetItemText(pLVCD->nmcd.dwItemSpec, pLVCD->iSubItem);

		// 검색어가 있을 경우에만 하이라이팅 처리
		if (!searchText.IsEmpty())
		{
			CString lowerItemText = itemText;
			CString lowerSearchText = searchText;
			lowerItemText.MakeLower();
			lowerSearchText.MakeLower();
			int findPos = lowerItemText.Find(lowerSearchText);

			if (findPos != -1)
			{
				CString strBefore = itemText.Left(findPos);
				CString strHighlight = itemText.Mid(findPos, searchText.GetLength());
				CString strAfter = itemText.Mid(findPos + searchText.GetLength());

				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(strBefore, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				CSize sizeBefore = pDC->GetTextExtent(strBefore);
				rcItem.left += sizeBefore.cx;
				pDC->SetTextColor(RGB(0, 0, 255));
				pDC->DrawText(strHighlight, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				CSize sizeHighlight = pDC->GetTextExtent(strHighlight);
				rcItem.left += sizeHighlight.cx;
				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(strAfter, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				*pResult = CDRF_SKIPDEFAULT;
			}
			else
			{
				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(itemText, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
				*pResult = CDRF_SKIPDEFAULT;
			}
		}
		else
		{
			pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
			pDC->DrawText(itemText, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
			*pResult = CDRF_SKIPDEFAULT;
		}

		// <<-- 수정된 부분 시작 -->>
		// 현재 아이템이 포커스(선택)를 가지고 있다면, 점선 테두리를 그립니다.
		if (pLVCD->nmcd.uItemState & CDIS_FOCUS)
		{
			// 첫 번째 칸(Subitem 0)을 그릴 때만 전체 행에 대한 테두리를 한 번 그려줍니다.
			if (pLVCD->iSubItem == 0)
			{
				CRect rcFocus;
				// GetItemRect를 사용하여 '전체 행'의 영역을 가져옵니다.
				m_ctrlBasketList.GetItemRect(pLVCD->nmcd.dwItemSpec, &rcFocus, LVIR_BOUNDS);
				pDC->DrawFocusRect(&rcFocus);
			}
		}
	}
}
