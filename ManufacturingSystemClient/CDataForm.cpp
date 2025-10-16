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
#include <set> // 중복 없는 카테고리를 뽑기 위해 추가
#include <algorithm>
#include <map>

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
	DDX_Control(pDX, IDC_COMBO_A_LINE, m_comboALine);
	DDX_Control(pDX, IDC_COMBO_B_LINE, m_comboBLine);
	DDX_Control(pDX, IDC_COMBO_A_COMPONENT, m_comboAComponent);
	DDX_Control(pDX, IDC_COMBO_B_COMPONENT, m_comboBComponent);
	DDX_Control(pDX, IDC_STATIC_LOGO, m_ctrlLogo);

}

// <<< 메시지 맵 수정 >>>
BEGIN_MESSAGE_MAP(CDataForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_ADD_ALL, &CDataForm::OnBnClickedButtonAddAll)
	ON_BN_CLICKED(IDC_BUTTON_ADD_SELECTED, &CDataForm::OnBnClickedButtonAddSelected)	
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
	ON_CBN_SELCHANGE(IDC_COMBO_A_LINE, &CDataForm::OnSelchangeComboALine)
	ON_CBN_SELCHANGE(IDC_COMBO_B_LINE, &CDataForm::OnSelchangeComboBLine)
	ON_CBN_SELCHANGE(IDC_COMBO_A_COMPONENT, &CDataForm::OnSelchangeComboAComponent)
	ON_CBN_SELCHANGE(IDC_COMBO_B_COMPONENT, &CDataForm::OnSelchangeComboBComponent)
END_MESSAGE_MAP()

// CDataForm 메시지 처리기 (OnInitDialog 부터 GetFullPath 까지의 코드는 이전과 동일)

BOOL CDataForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 리소스(IDB_COMPANY_LOGO)를 컨트롤(IDC_STATIC_LOGO)에 강제로 표시합니다.
	m_ctrlLogo.SetBitmap(LoadBitmap(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDB_COMPANY_LOGO))); // <<-- 이 한 줄만 추가해주세요.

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

	m_originalDataA.clear();
	m_originalDataB.clear();

	CDatabase db;
	CRecordset rs(&db);
	CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=Moble;OPTION=3;");
	CString sql;

	try
	{
		db.OpenEx(sDsn, CDatabase::noOdbcDialog);

		if (hGrandParent != NULL) // 일(Day) 노드를 선택한 경우
		{
			SetProductViewColumns();
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hGrandParent));
			int nMonth = _ttoi(m_ctrlDateTree.GetItemText(hParent));
			int nDay = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			// --- 1단계 핵심: 오늘 날짜와 선택한 날짜 비교 ---
			CTime selectedDate(nYear, nMonth, nDay, 0, 0, 0);
			CTime currentDate = CTime::GetCurrentTime();

			// 날짜만 비교하기 위해 시간 정보는 0으로 설정
			CTime today(currentDate.GetYear(), currentDate.GetMonth(), currentDate.GetDay(), 0, 0, 0);

			if (selectedDate == today)
			{
				// *** 2단계에서 이 부분을 채울 예정입니다. ***
				// '오늘 날짜'일 경우: snapshot 데이터와 detection_log 데이터를 모두 조회하여 합산합니다.
				// '오늘 날짜'일 경우: snapshot 데이터와 detection_log 데이터를 모두 조회하여 합산합니다.

				// 1. 데이터를 임시 저장하고 합산하기 위한 map을 선언합니다.
				//    (Key: "제품명|부품명", Value: 데이터 구조체)
				std::map<CString, CDataFormViewData> dailyDataMap;

				// 2. 먼저 'snapshot' 테이블에서 오늘 자 데이터를 가져와 map에 저장합니다.
				sql = _T("SELECT device_name, component_name, quantity, defective, total FROM components_daily_snapshot WHERE snap_date = CURDATE()");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("quantity"), data.sQuantity);
					rs.GetFieldValue(_T("defective"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					dailyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 3. 다음으로 'detection_log' 테이블에서 실시간 데이터를 가져옵니다.
				//    (참고: device_name은 detection_log에 없으므로 product_name으로 대체합니다)
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					// 4. map에 있는 기존 데이터에 실시간 데이터를 더해줍니다.
					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(dailyDataMap[key].sQuantity);
						dailyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(dailyDataMap[key].sDefective);
						dailyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}

					// device_name, component_name이 map에 없었을 경우를 대비해 설정
					dailyDataMap[key].sDeviceName = productName;
					dailyDataMap[key].sComponentName = componentName;

					rs.MoveNext();
				}
				rs.Close();

				// 5. 합산이 완료된 map의 데이터를 최종적으로 m_originalDataA/B 벡터에 옮깁니다.
				// 5. 합산이 완료된 map의 데이터를 최종적으로 m_originalDataA/B 벡터에 옮깁니다.
				for (std::map<CString, CDataFormViewData>::iterator it = dailyDataMap.begin(); it != dailyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second; // val 대신 it->second 사용
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective); // Total 재계산

					if (finalData.sDeviceName == _T("노트북") || finalData.sDeviceName == _T("TV"))
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// '과거 날짜'일 경우: 기존 로직대로 snapshot 데이터만 조회합니다.
				CString strDate;
				strDate.Format(_T("%04d-%02d-%02d"), nYear, nMonth, nDay);
				sql.Format(_T("SELECT device_name, component_name, quantity, defective, total FROM components_daily_snapshot WHERE snap_date = '%s'"), strDate);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("quantity"), data.sQuantity);
					rs.GetFieldValue(_T("defective"), data.sDefective);
					rs.GetFieldValue(_T("total"), data.sTotal);

					if (data.sDeviceName == _T("노트북") || data.sDeviceName == _T("TV"))
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
		}
		else if (hParent != NULL) // 월(Month) 노드를 선택한 경우	
		{
			SetSummaryViewColumns(_T("월 총생산량"));
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hParent));
			int nMonth = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			// =================================================================
			// ** 월간 보기 실시간 데이터 연동 코드 **
			// =================================================================
			CTime currentDate = CTime::GetCurrentTime();
			bool isCurrentMonth = (nYear == currentDate.GetYear() && nMonth == currentDate.GetMonth());

			if (isCurrentMonth)
			{
				// '현재 월'일 경우: snapshot의 과거 데이터와 detection_log의 오늘 데이터를 합산
				std::map<CString, CDataFormViewData> monthlyDataMap;

				// 1. 'snapshot'에서 이번 달의 어제까지 데이터를 가져와 map에 저장
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND MONTH(snap_date) = %d AND DAY(snap_date) < DAY(CURDATE()) GROUP BY device_name, component_name"), nYear, nMonth);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					monthlyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 2. 'detection_log'에서 오늘 자 실시간 데이터를 가져와 map에 더해줌
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(monthlyDataMap[key].sQuantity);
						monthlyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(monthlyDataMap[key].sDefective);
						monthlyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}
					monthlyDataMap[key].sDeviceName = productName;
					monthlyDataMap[key].sComponentName = componentName;
					rs.MoveNext();
				}
				rs.Close();

				// 3. 합산이 완료된 map 데이터를 최종 벡터에 옮김
				for (std::map<CString, CDataFormViewData>::iterator it = monthlyDataMap.begin(); it != monthlyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second;
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective);

					if (finalData.sDeviceName.Find(_T("노트북")) != -1 || finalData.sDeviceName.Find(_T("TV")) != -1)
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// '과거 월'일 경우: 기존 로직대로 snapshot 데이터만 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND MONTH(snap_date) = %d GROUP BY device_name, component_name"), nYear, nMonth);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);
					rs.GetFieldValue(_T("tot"), data.sTotal);

					if (data.sDeviceName.Find(_T("노트북")) != -1 || data.sDeviceName.Find(_T("TV")) != -1)
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
			// =================================================================
			}
		else // 년(Year) 노드를 선택한 경우
		{
			SetSummaryViewColumns(_T("년 총생산량"));
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			// =================================================================
			// ** 연간 보기 실시간 데이터 연동 코드 **
			// =================================================================
			CTime currentDate = CTime::GetCurrentTime();
			bool isCurrentYear = (nYear == currentDate.GetYear());

			if (isCurrentYear)
			{
				// '현재 연도'일 경우: snapshot의 과거 데이터와 detection_log의 오늘 데이터를 합산
				std::map<CString, CDataFormViewData> yearlyDataMap;

				// 1. 'snapshot'에서 올해의 어제까지 데이터를 가져와 map에 저장
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND snap_date < CURDATE() GROUP BY device_name, component_name"), nYear);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					yearlyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 2. 'detection_log'에서 오늘 자 실시간 데이터를 가져와 map에 더해줌
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(yearlyDataMap[key].sQuantity);
						yearlyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(yearlyDataMap[key].sDefective);
						yearlyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}
					yearlyDataMap[key].sDeviceName = productName;
					yearlyDataMap[key].sComponentName = componentName;
					rs.MoveNext();
				}
				rs.Close();

				// 3. 합산이 완료된 map 데이터를 최종 벡터에 옮김
				for (std::map<CString, CDataFormViewData>::iterator it = yearlyDataMap.begin(); it != yearlyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second;
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective);

					if (finalData.sDeviceName.Find(_T("TV")) != -1 || finalData.sDeviceName.Find(_T("노트북")) != -1)
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// '과거 연도'일 경우: 기존 로직대로 snapshot 데이터만 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot FROM components_daily_snapshot WHERE YEAR(snap_date) = %d GROUP BY device_name, component_name"), nYear);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);
					rs.GetFieldValue(_T("tot"), data.sTotal);

					if (data.sDeviceName.Find(_T("TV")) != -1 || data.sDeviceName.Find(_T("노트북")) != -1)
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
		}
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("DB 조회 중 오류 발생: ") + e->m_strError);
		e->Delete();
	}

	if (db.IsOpen()) db.Close();

	PopulateCategoryCombos();
}

bool CompareKoreanFirst(const CString& a, const CString& b)
{
	return lstrcmpiW(a, b) < 0;
}

void CDataForm::PopulateCategoryCombos()
{
	m_comboALine.ResetContent();
	m_comboBLine.ResetContent();

	std::set<CString> setCategoriesA, setCategoriesB;
	for (const auto& data : m_originalDataA)
	{
		setCategoriesA.insert(data.sDeviceName);
	}
	for (const auto& data : m_originalDataB)
	{
		setCategoriesB.insert(data.sDeviceName);
	}

	std::vector<CString> vecCategoriesA(setCategoriesA.begin(), setCategoriesA.end());
	std::vector<CString> vecCategoriesB(setCategoriesB.begin(), setCategoriesB.end());

	std::sort(vecCategoriesA.begin(), vecCategoriesA.end(), CompareKoreanFirst);
	std::sort(vecCategoriesB.begin(), vecCategoriesB.end(), CompareKoreanFirst);

	m_comboALine.AddString(_T("전체"));
	m_comboBLine.AddString(_T("전체"));

	for (const auto& category : vecCategoriesA)
	{
		m_comboALine.AddString(category);
	}
	for (const auto& category : vecCategoriesB)
	{
		m_comboBLine.AddString(category);
	}

	m_comboALine.SetCurSel(0);
	m_comboBLine.SetCurSel(0);

	// <<-- 중요: 연쇄 호출 -->>
	// '생산품' 콤보 박스를 다 채운 후, '전체'를 기준으로 '생산 부품' 콤보 박스를 채우고 최종 필터를 적용합니다.
	PopulateComponentCombos(m_comboAComponent, m_originalDataA, _T(""));
	PopulateComponentCombos(m_comboBComponent, m_originalDataB, _T(""));
	ApplyFilter();
}

// A-Line 콤보 박스의 선택이 변경되었을 때 호출되는 이벤트 핸들러
void CDataForm::OnSelchangeComboALine()
{
	// 1. 선택된 '생산품'에 맞는 '생산 부품' 목록으로 두 번째 콤보 박스를 채웁니다.
	CString selectedProduct;
	int nCurSel = m_comboALine.GetCurSel();
	if (nCurSel > 0) // '전체'가 아닐 경우
	{
		m_comboALine.GetLBText(nCurSel, selectedProduct);
	}
	PopulateComponentCombos(m_comboAComponent, m_originalDataA, selectedProduct);

	// 2. 최종 필터를 적용합니다.
	ApplyFilter();
}

// B-Line 콤보 박스의 선택이 변경되었을 때 호출되는 이벤트 핸들러
void CDataForm::OnSelchangeComboBLine()
{
	CString selectedProduct;
	int nCurSel = m_comboBLine.GetCurSel();
	if (nCurSel > 0)
	{
		m_comboBLine.GetLBText(nCurSel, selectedProduct);
	}
	PopulateComponentCombos(m_comboBComponent, m_originalDataB, selectedProduct);
	ApplyFilter();
}

void CDataForm::OnSelchangeComboAComponent()
{
	// 필터만 다시 적용하면 됩니다.
	ApplyFilter();
}

void CDataForm::OnSelchangeComboBComponent()
{
	// 필터만 다시 적용하면 됩니다.
	ApplyFilter();
}

void CDataForm::PopulateComponentCombos(CComboBox& componentCombo, const std::vector<CDataFormViewData>& originalData, const CString& selectedProduct)
{
	componentCombo.ResetContent();

	std::set<CString> setComponents;
	for (const auto& data : originalData)
	{
		// 선택된 '생산품'이 없거나('전체'와 동일) 일치하는 경우에만 부품을 추출
		if (selectedProduct.IsEmpty() || data.sDeviceName == selectedProduct)
		{
			setComponents.insert(data.sComponentName);
		}
	}

	std::vector<CString> vecComponents(setComponents.begin(), setComponents.end());
	std::sort(vecComponents.begin(), vecComponents.end(), CompareKoreanFirst);

	componentCombo.AddString(_T("전체"));
	for (const auto& component : vecComponents)
	{
		componentCombo.AddString(component);
	}
	componentCombo.SetCurSel(0);
}

void CDataForm::ApplyFilter()
{
	// --- A-Line 필터링 ---
	m_ctrlListALine.SetRedraw(FALSE);
	m_ctrlListALine.DeleteAllItems();

	CString selectedProductA, selectedComponentA;
	int nProductSelA = m_comboALine.GetCurSel();
	int nComponentSelA = m_comboAComponent.GetCurSel();

	// '전체'가 아닌 경우에만 선택된 텍스트를 가져옴
	if (nProductSelA > 0) m_comboALine.GetLBText(nProductSelA, selectedProductA);
	if (nComponentSelA > 0) m_comboAComponent.GetLBText(nComponentSelA, selectedComponentA);

	int nIndexA = 0;
	for (const auto& data : m_originalDataA)
	{
		// 2단계 필터 조건: 생산품과 생산 부품이 모두 일치하거나 '전체'인 경우
		bool bProductMatch = (nProductSelA == 0 || data.sDeviceName == selectedProductA);
		bool bComponentMatch = (nComponentSelA == 0 || data.sComponentName == selectedComponentA);

		if (bProductMatch && bComponentMatch)
		{
			m_ctrlListALine.InsertItem(nIndexA, data.sDeviceName);
			m_ctrlListALine.SetItemText(nIndexA, 1, data.sComponentName);
			m_ctrlListALine.SetItemText(nIndexA, 2, data.sQuantity);
			m_ctrlListALine.SetItemText(nIndexA, 3, data.sDefective);
			m_ctrlListALine.SetItemText(nIndexA, 4, data.sTotal);
			nIndexA++;
		}
	}
	m_ctrlListALine.SetRedraw(TRUE);
	m_ctrlListALine.Invalidate();


	// --- B-Line 필터링 (A-Line과 동일한 로직) ---
	m_ctrlListBLine.SetRedraw(FALSE);
	m_ctrlListBLine.DeleteAllItems();

	CString selectedProductB, selectedComponentB;
	int nProductSelB = m_comboBLine.GetCurSel();
	int nComponentSelB = m_comboBComponent.GetCurSel();

	if (nProductSelB > 0) m_comboBLine.GetLBText(nProductSelB, selectedProductB);
	if (nComponentSelB > 0) m_comboBComponent.GetLBText(nComponentSelB, selectedComponentB);

	int nIndexB = 0;
	for (const auto& data : m_originalDataB)
	{
		bool bProductMatch = (nProductSelB == 0 || data.sDeviceName == selectedProductB);
		bool bComponentMatch = (nComponentSelB == 0 || data.sComponentName == selectedComponentB);

		if (bProductMatch && bComponentMatch)
		{
			m_ctrlListBLine.InsertItem(nIndexB, data.sDeviceName);
			m_ctrlListBLine.SetItemText(nIndexB, 1, data.sComponentName);
			m_ctrlListBLine.SetItemText(nIndexB, 2, data.sQuantity);
			m_ctrlListBLine.SetItemText(nIndexB, 3, data.sDefective);
			m_ctrlListBLine.SetItemText(nIndexB, 4, data.sTotal);
			nIndexB++;
		}
	}
	m_ctrlListBLine.SetRedraw(TRUE);
	m_ctrlListBLine.Invalidate();
}

void CDataForm::OnBnClickedButtonAddAll()
{
	if (m_hUserSelectedItem == NULL)
	{
		AfxMessageBox(_T("전송 바구니에 담을 날짜를 먼저 선택해주세요."));
		return;
	}
	CString strDateText = GetFullPath(m_hUserSelectedItem);

	// =================================================================
	// ** 중복 방지 기능 추가 **
	// =================================================================
	CString strBasketItem;
	strBasketItem.Format(_T("[%s] 전체 데이터"), strDateText);

	// 1. '전송 바구니'에 이미 똑같은 항목이 있는지 검사합니다.
	for (int i = 0; i < m_ctrlBasketList.GetItemCount(); i++)
	{
		if (m_ctrlBasketList.GetItemText(i, 0) == strBasketItem)
		{
			AfxMessageBox(strBasketItem + _T("\n\n항목은 중복된 데이터라서 추가하지 않았습니다."));
			return; // 중복이므로 함수를 종료합니다.
		}
	}
	// =================================================================

	// 2. 중복이 아닐 경우에만 UI 리스트와 실제 데이터에 추가합니다.
	m_ctrlBasketList.InsertItem(0, strBasketItem);

	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		BasketData data = { strDateText, _T("A-Line"),
							m_ctrlListALine.GetItemText(i, 0), m_ctrlListALine.GetItemText(i, 1),
							m_ctrlListALine.GetItemText(i, 2), m_ctrlListALine.GetItemText(i, 3),
							m_ctrlListALine.GetItemText(i, 4) };
		m_basketItems.push_back(data);
	}
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		BasketData data = { strDateText, _T("B-Line"),
							m_ctrlListBLine.GetItemText(i, 0), m_ctrlListBLine.GetItemText(i, 1),
							m_ctrlListBLine.GetItemText(i, 2), m_ctrlListBLine.GetItemText(i, 3),
							m_ctrlListBLine.GetItemText(i, 4) };
		// '전체 데이터'를 식별하기 위해 product 필드를 비워둡니다.
		data.product = _T("");
		m_basketItems.push_back(data);
	}

	UpdateOriginalBasketData();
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

	// ... (체크박스 선택 여부 확인 코드는 기존과 동일) ...
	bool bIsAnyItemSelected = false;
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++) { if (m_ctrlListALine.GetCheck(i)) { bIsAnyItemSelected = true; break; } }
	if (!bIsAnyItemSelected) { for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++) { if (m_ctrlListBLine.GetCheck(i)) { bIsAnyItemSelected = true; break; } } }
	if (!bIsAnyItemSelected) { AfxMessageBox(_T("전송 바구니에 담을 항목을 체크박스로 선택해주세요.")); return; }

	CString strDateText = GetFullPath(m_hUserSelectedItem);

	// =================================================================
	// ** 중복 방지 기능 추가 **
	// =================================================================
	CStringArray duplicatedItems; // 중복된 항목의 이름을 저장할 목록

	// --- A-Line 처리 ---
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		if (m_ctrlListALine.GetCheck(i))
		{
			CString strProductText = m_ctrlListALine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListALine.GetItemText(i, 1);
			CString strBasketItem;
			strBasketItem.Format(_T("[%s] A-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);

			// 1. 중복 검사
			bool isDuplicated = false;
			for (int j = 0; j < m_ctrlBasketList.GetItemCount(); j++)
			{
				if (m_ctrlBasketList.GetItemText(j, 0) == strBasketItem)
				{
					isDuplicated = true;
					duplicatedItems.Add(strBasketItem); // 중복 목록에 추가
					break;
				}
			}

			// 2. 중복이 아닐 경우에만 추가
			if (!isDuplicated)
			{
				m_ctrlBasketList.InsertItem(0, strBasketItem);

				BasketData data;
				data.date = strDateText;
				data.line = _T("A-Line");
				data.product = m_ctrlListALine.GetItemText(i, 0);
				data.component = m_ctrlListALine.GetItemText(i, 1);
				data.quantity = m_ctrlListALine.GetItemText(i, 2);
				data.defective = m_ctrlListALine.GetItemText(i, 3);
				data.total = m_ctrlListALine.GetItemText(i, 4);
				m_basketItems.push_back(data);
			}
		}
	}

	// --- B-Line 처리 (A-Line과 동일) ---
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		if (m_ctrlListBLine.GetCheck(i))
		{
			CString strProductText = m_ctrlListBLine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListBLine.GetItemText(i, 1);
			CString strBasketItem;
			strBasketItem.Format(_T("[%s] B-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);

			bool isDuplicated = false;
			for (int j = 0; j < m_ctrlBasketList.GetItemCount(); j++)
			{
				if (m_ctrlBasketList.GetItemText(j, 0) == strBasketItem)
				{
					isDuplicated = true;
					duplicatedItems.Add(strBasketItem);
					break;
				}
			}

			if (!isDuplicated)
			{
				m_ctrlBasketList.InsertItem(0, strBasketItem);

				BasketData data;
				data.date = strDateText;
				data.line = _T("B-Line");
				data.product = m_ctrlListBLine.GetItemText(i, 0);
				data.component = m_ctrlListBLine.GetItemText(i, 1);
				data.quantity = m_ctrlListBLine.GetItemText(i, 2);
				data.defective = m_ctrlListBLine.GetItemText(i, 3);
				data.total = m_ctrlListBLine.GetItemText(i, 4);
				m_basketItems.push_back(data);
			}
		}
	}

	// 3. 중복된 항목이 있었으면 사용자에게 알려줍니다.
	if (duplicatedItems.GetSize() > 0)
	{
		CString message = _T("다음 항목은 중복된 데이터라서 추가하지 않았습니다:\n\n");
		for (INT_PTR i = 0; i < duplicatedItems.GetSize(); i++)
		{
			message += duplicatedItems.GetAt(i) + _T("\n");
		}
		AfxMessageBox(message);
	}
	// =================================================================

	UpdateOriginalBasketData();

	// 체크박스 해제
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++) m_ctrlListALine.SetCheck(i, FALSE);
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++) m_ctrlListBLine.SetCheck(i, FALSE);
}


void CDataForm::OnBnClickedButtonSendMail()
{
	// 1. 파일 선택 대화상자를 엽니다.
	CString strFilter = _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||");
	CFileDialog fileDlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, strFilter, this);

	if (fileDlg.DoModal() != IDOK)
	{
		return;
	}
	CString strAttachmentPath = fileDlg.GetPathName();

	// 2. 이메일 주소를 입력받는 대화상자를 엽니다.
	CEmailDialog emailDlg;
	if (emailDlg.DoModal() != IDOK)
	{
		return;
	}

	// =================================================================
	// ** 로그 기록 기능 추가 **
	// =================================================================
	// 3. 로그를 기록할 출력 창의 포인터를 미리 가져옵니다.
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	COutputWnd* pOutputWnd = nullptr;
	if (pMainFrame != nullptr)
	{
		pOutputWnd = pMainFrame->GetOutputWnd();
	}
	// =================================================================

	// 4. DataManager를 통해 메일 발송을 시도합니다.
	CDataManager dataManager;
	CString strReason;
	if (dataManager.SendMail(strAttachmentPath, emailDlg.m_recipient, strReason))
	{
		AfxMessageBox(_T("메일을 성공적으로 발송했습니다."));

		// --- 성공 로그 기록 ---
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			// AddLog 함수가 시간을 자동으로 찍어주므로 메시지만 전달합니다.
			logMessage.Format(_T("메일 전송 성공. 수신자: %s, 첨부파일: %s"), emailDlg.m_recipient, strAttachmentPath);
			pOutputWnd->AddLog(logMessage);
		}
	}
	else
	{
		CString strMessage;
		strMessage.Format(_T("메일 발송에 실패했습니다.\n\n이유: %s"), strReason);
		AfxMessageBox(strMessage);

		// --- 실패 로그 기록 ---
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("메일 전송 실패. 수신자: %s, 사유: %s"), emailDlg.m_recipient, strReason);
			pOutputWnd->AddLog(logMessage);
		}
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
	// =================================================================
	// ** 검색 중 삭제 버그 수정 코드 **
	// =================================================================

	// 1. 삭제할 항목들의 '텍스트'를 임시로 저장할 목록을 만듭니다.
	CStringArray itemsToDelete;
	POSITION pos = m_ctrlBasketList.GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		while (pos)
		{
			int nItem = m_ctrlBasketList.GetNextSelectedItem(pos);
			itemsToDelete.Add(m_ctrlBasketList.GetItemText(nItem, 0));
		}
	}

	// 삭제할 항목이 없으면 함수를 종료합니다.
	if (itemsToDelete.IsEmpty())
	{
		return;
	}

	// 2. '실제 데이터'인 m_basketItems 벡터에서 삭제할 항목들을 찾아서 제거합니다.
	//    (뒤에서부터 순회해야 인덱스가 꼬이지 않습니다.)
	for (int i = m_basketItems.size() - 1; i >= 0; i--)
	{
		const auto& item = m_basketItems[i];
		CString itemText; // UI에 표시되는 것과 동일한 형식의 텍스트를 만듭니다.

		// '전체 데이터'인지 개별 데이터인지 형식에 따라 텍스트를 재구성합니다.
		if (item.product.IsEmpty()) // '전체 데이터' 형식일 경우
		{
			itemText.Format(_T("[%s] 전체 데이터"), item.date);
		}
		else // 개별 데이터 형식일 경우
		{
			itemText.Format(_T("[%s] %s %s (%s) 데이터"), item.date, item.line, item.product, item.component);
		}

		// 재구성한 텍스트가 삭제 목록에 있는지 확인합니다.
		for (INT_PTR j = 0; j < itemsToDelete.GetSize(); j++)
		{
			if (itemText == itemsToDelete.GetAt(j))
			{
				// 일치하면 실제 데이터 벡터에서 삭제하고 다음 항목으로 넘어갑니다.
				m_basketItems.erase(m_basketItems.begin() + i);
				break;
			}
		}
	}

	// 3. '검색용 원본 데이터'인 m_originalBasketData도 동일한 방식으로 정리합니다.
	for (int i = m_originalBasketData.GetCount() - 1; i >= 0; i--)
	{
		CString itemText = m_originalBasketData.GetAt(i);
		for (INT_PTR j = 0; j < itemsToDelete.GetSize(); j++)
		{
			if (itemText == itemsToDelete.GetAt(j))
			{
				m_originalBasketData.RemoveAt(i);
				break;
			}
		}
	}

	// 4. 마지막으로, 현재 검색창의 텍스트를 기준으로 화면을 완전히 새로고침합니다.
	OnEnChangeEditSearch();
	// =================================================================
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
	// 1. '진짜' 데이터 바구니(m_basketItems)가 비어있는지 확인합니다.
	if (m_basketItems.empty())
	{
		AfxMessageBox(_T("내보낼 항목이 없습니다. 먼저 항목을 바구니에 담아주세요."));
		return;
	}

	// 2. 파일 저장 대화상자를 엽니다.
	CString strFilter = _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||");
	CFileDialog dlg(FALSE, _T("csv"), _T("ExportedData.csv"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, strFilter, this);

	if (dlg.DoModal() != IDOK)
	{
		return; // 사용자가 취소를 누르면 함수 종료
	}

	// =================================================================
	// ** 로그 기록 기능 추가 **
	// =================================================================
	// 3. 로그를 기록할 출력 창의 포인터를 미리 가져옵니다.
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	COutputWnd* pOutputWnd = nullptr;
	if (pMainFrame != nullptr)
	{
		pOutputWnd = pMainFrame->GetOutputWnd();
	}
	// =================================================================


	// 4. CSV 파일을 생성하고 데이터를 씁니다.
	CFile file;
	if (file.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite))
	{
		// 한글 깨짐 방지를 위한 BOM 추가
		const unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
		file.Write(bom, sizeof(bom));

		// CSV 파일의 헤더(첫 번째 줄)를 씁니다.
		CString strHeaderLine = _T("날짜,라인,생산품,생산 부품,생산량,불량,합계\r\n");
		CT2A utf8Header(strHeaderLine, CP_UTF8);
		file.Write((LPCSTR)utf8Header, strlen((LPCSTR)utf8Header));

		// m_basketItems 벡터에 저장된 모든 상세 데이터를 한 줄씩 CSV 형식으로 씁니다.
		for (const auto& item : m_basketItems)
		{
			CString date = item.date; date.Replace(_T("\""), _T("\"\""));
			CString product = item.product; product.Replace(_T("\""), _T("\"\""));
			CString component = item.component; component.Replace(_T("\""), _T("\"\""));

			CString strLine;
			strLine.Format(_T("\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"\r\n"),
				date, item.line, product, component, item.quantity, item.defective, item.total);

			CT2A utf8Line(strLine, CP_UTF8);
			file.Write((LPCSTR)utf8Line, strlen((LPCSTR)utf8Line));
		}

		file.Close();

		AfxMessageBox(_T("CSV 파일 내보내기를 완료했으며, 요청 바구니를 비웠습니다."));

		// --- 성공 로그 기록 ---
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			// AddLog 함수가 시간을 자동으로 찍어주므로 메시지만 전달합니다.
			logMessage.Format(_T("파일 내보내기 성공. 경로: %s"), dlg.GetPathName());
			pOutputWnd->AddLog(logMessage);
		}

		// 작업 완료 후, UI 바구니와 실제 데이터 바구니를 모두 비웁니다.
		m_ctrlBasketList.DeleteAllItems();
		m_basketItems.clear();
	}
	else
	{
		AfxMessageBox(_T("파일을 저장하는 데 실패했습니다."));

		// --- 실패 로그 기록 ---
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("파일 내보내기 실패. 경로: %s"), dlg.GetPathName());
			pOutputWnd->AddLog(logMessage);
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
