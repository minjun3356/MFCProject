#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "CMonitoringForm.h"
#include "afxdialogex.h"

// Redis 구독을 위한 백그라운드 쓰레드 함수
UINT RedisSubscriberThread(LPVOID pParam)
{
    CWnd* pMainWnd = (CWnd*)pParam;

    try {
        // 라즈베리파이의 IP 주소로 Redis 서버에 연결
        sw::redis::Redis redis("tcp://192.168.0.37"); // <<-- 라즈베리파이 IP로 반드시 변경!

        auto sub = redis.subscriber();
        sub.subscribe("camera:live");

        sub.on_message([pMainWnd](std::string channel, std::string msg) {
            std::vector<uchar> buffer(msg.begin(), msg.end());
            cv::Mat frame = cv::imdecode(buffer, cv::IMREAD_COLOR);

            if (!frame.empty()) {
                cv::Mat* pFrame = new cv::Mat(frame.clone());
                pMainWnd->PostMessage(WM_USER_UPDATE_FRAME, (WPARAM)pFrame);
            }
            });

        while (true) {
            sub.consume();
        }
    }
    catch (const sw::redis::Error& e) {
        CString errorMsg;
        errorMsg.Format(_T("Redis 연결 오류: %s"), CString(e.what()));
        AfxMessageBox(errorMsg);
    }
    return 0;
}


IMPLEMENT_DYNAMIC(CMonitoringForm, CDialogEx)

CMonitoringForm::CMonitoringForm(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_MONITORING_FORM, pParent)
{
}

CMonitoringForm::~CMonitoringForm()
{
}

void CMonitoringForm::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMonitoringForm, CDialogEx)
    ON_MESSAGE(WM_USER_UPDATE_FRAME, &CMonitoringForm::OnUpdateFrame)
END_MESSAGE_MAP()


BOOL CMonitoringForm::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    AfxBeginThread(RedisSubscriberThread, this);
    return TRUE;
}

LRESULT CMonitoringForm::OnUpdateFrame(WPARAM wParam, LPARAM lParam)
{
    cv::Mat* pFrame = (cv::Mat*)wParam;
    CStatic* pPic = (CStatic*)GetDlgItem(IDC_PICTURE_STREAM);

    if (pPic && pPic->GetSafeHwnd() && pFrame)
    {
        CDC* pDC = pPic->GetDC();
        CRect rect;
        pPic->GetClientRect(&rect);

        cv::Mat resizedFrame;
        cv::resize(*pFrame, resizedFrame, cv::Size(rect.Width(), rect.Height()));

        BITMAPINFO bmi = { 0 };
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = resizedFrame.cols;
        bmi.bmiHeader.biHeight = -resizedFrame.rows;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 24;
        bmi.bmiHeader.biCompression = BI_RGB;

        StretchDIBits(pDC->GetSafeHdc(), 0, 0, rect.Width(), rect.Height(),
            0, 0, resizedFrame.cols, resizedFrame.rows, resizedFrame.data,
            &bmi, DIB_RGB_COLORS, SRCCOPY);

        pPic->ReleaseDC(pDC);
    }

    delete pFrame;
    return 0;
}