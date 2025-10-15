#include "pch.h"
#include "FileExporter.h"

bool CFileExporter::ExportToCSV(CListCtrl* pBasketList, CString& out_filePath)
{
    int nItemCount = pBasketList->GetItemCount();
    if (nItemCount == 0)
    {
        AfxMessageBox(_T("내보낼 항목이 없습니다."));
        return false;
    }

    // 1. 다른 이름으로 저장 대화상자 열기
    CFileDialog dlg(FALSE, _T("csv"), _T("report.csv"),
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||"));

    if (dlg.DoModal() != IDOK)
    {
        return false; // 사용자가 취소
    }

    out_filePath = dlg.GetPathName();
    CStdioFile file;

    // 2. 파일 열기 시도
    if (!file.Open(out_filePath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
    {
        AfxMessageBox(_T("파일을 생성하는 데 실패했습니다."));
        return false; // 파일 열기 실패
    }

    // 3. CSV 파일 내용 작성 (지금은 바구니 내용만 그대로 씁니다)
    file.WriteString(_T("sep=,\n")); // Excel에서 바로 열리도록 처리
    file.WriteString(_T("요청 항목\n"));

    for (int i = 0; i < nItemCount; i++)
    {
        CString strItem = pBasketList->GetItemText(i, 0);
        file.WriteString(strItem + _T("\n"));
    }

    // 4. 파일 닫기
    file.Close();

    return true; // 성공
}