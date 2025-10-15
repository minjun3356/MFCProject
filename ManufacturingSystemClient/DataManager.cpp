#include "pch.h"
#include "DataManager.h"
#include "curl/curl.h"
#include <Wincrypt.h>
#include <vector> // std::vector를 사용하기 위해 포함

// --- 통신 테스트를 위한 제어 변수 ---
#pragma comment(lib, "Crypt32.lib")
// true로 바꾸면 항상 성공, false로 바꾸면 항상 실패합니다.
const bool bForceSuccess = true;

// 메일 본문을 메모리에 저장하기 위한 구조체와 콜백 함수
struct upload_status {
    const char* data;
    size_t bytes_left;
};

static size_t payload_source(void* ptr, size_t size, size_t nmemb, void* userp) {
    struct upload_status* upload_ctx = (struct upload_status*)userp;
    const char* data = upload_ctx->data;
    size_t room = size * nmemb;

    if (upload_ctx->bytes_left) {
        size_t to_copy = (upload_ctx->bytes_left < room) ? upload_ctx->bytes_left : room;
        memcpy(ptr, data, to_copy);
        upload_ctx->data += to_copy;
        upload_ctx->bytes_left -= to_copy;
        return to_copy;
    }

    return 0;
}

static CStringA Base64Encode(const CStringA& str)
{
    DWORD dwLen = 0;
    CryptBinaryToStringA((const BYTE*)str.GetString(), str.GetLength(), CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, NULL, &dwLen);

    char* psz = new char[dwLen];
    CryptBinaryToStringA((const BYTE*)str.GetString(), str.GetLength(), CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, psz, &dwLen);

    CStringA result(psz);
    delete[] psz;
    return result;
}

// 일별 데이터를 생성하는 함수
void CDataManager::GetProductDataForDay(int nYear, int nMonth, int nDay, std::vector<ProductData>& lineA, std::vector<ProductData>& lineB)
{
    // A 라인 데이터 생성
    lineA.push_back({ _T("CPU"), 100 + nDay + nMonth, 5 + nDay, 105 + nDay * 2 + nMonth, nDay });
    lineA.push_back({ _T("GPU"), 80 - nDay + nMonth, 3, 83 - nDay + nMonth, 1 });

    // B 라인 데이터 생성
    lineB.push_back({ _T("RAM"), 200 + nDay, 10 + nDay, 210 + nDay * 2, nDay * 2 });
}

// 월별 데이터를 생성하는 함수
void CDataManager::GetSummaryDataForMonth(int nYear, int nMonth, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
    for (int day = 1; day <= 30; day++) // 30일까지만 있다고 가정
    {
        CString strDay;
        strDay.Format(_T("%d일"), day);
        // A 라인
        lineA.push_back({ strDay, (100 + day + nMonth) + (80 - day + nMonth), (5 + day) + 3, day + 1 });
        // B 라인
        lineB.push_back({ strDay, 200 + day, 10 + day, day * 2 });
    }
}

// 연별 데이터를 생성하는 함수
void CDataManager::GetSummaryDataForYear(int nYear, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
    for (int month = 1; month <= 12; month++)
    {
        CString strMonth;
        strMonth.Format(_T("%d월"), month);
        // A 라인
        lineA.push_back({ strMonth, (180 + month * 2) * 30, (8 + month) * 30, (month + 1) * 30 });
        // B 라인
        lineB.push_back({ strMonth, (200 + month) * 30, (10 + month) * 30, (month * 2) * 30 });
    }
}

// 데이터 조회 요청 시뮬레이션
bool CDataManager::RequestData(const std::vector<CString>& items, CString& reason)
{
    // 오후에 실제 통신 코드를 이 함수 안에 추가하시면 됩니다.
    // 그 전까지는 아래 코드로 성공/실패를 제어할 수 있습니다.

    if (bForceSuccess)
    {
        // 항상 성공하는 경우
        return true;
    }
    else
    {
        // 항상 실패하는 경우
        reason = _T("서버 응답 없음 (Timeout)");
        return false;
    }
}

bool CDataManager::SendMail(const std::vector<CString>& items, const CString& toRecipient, CString& reason)
{
    // 네이버 계정/앱비밀번호 (실서비스에선 안전한 저장소 사용 권장)
    const char* from = "kh36s369@naver.com";
    const char* app_password = "7NEZ4ZKRU2ZU";

    CStringA toUtf8 = CW2A(toRecipient, CP_UTF8);
    const char* to = toUtf8.GetString();

    CURL* curl = nullptr;
    CURLcode res = CURLE_OK;

    // ----- 메일 본문 (UTF-8) -----
    CStringA body;
    CStringA subjectUtf8 = CW2A(_T("[제조 시스템] 데이터 전송"), CP_UTF8);
    CStringA encodedSubject = "=?UTF-8?B?" + Base64Encode(subjectUtf8) + "?=";

    body += "MIME-Version: 1.0\r\n";
    body += "To: <" + CStringA(to) + ">\r\n";
    body += "From: Manufacturing System <" + CStringA(from) + ">\r\n";
    body += "Subject: " + encodedSubject + "\r\n";
    body += "Content-Type: text/plain; charset=UTF-8\r\n";
    body += "Content-Transfer-Encoding: 8bit\r\n";
    body += "\r\n";
    body += (LPCSTR)CW2A(_T("요청하신 데이터 항목입니다:\r\n\r\n"), CP_UTF8);
    for (const auto& item : items) { body += (LPCSTR)CW2A(item, CP_UTF8); body += "\r\n"; }

    struct upload_status { const char* data; size_t bytes_left; } upload_ctx;
    upload_ctx.data = body.GetString();
    upload_ctx.bytes_left = body.GetLength();

    // ----- libcurl -----
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    char errbuf[CURL_ERROR_SIZE] = { 0 };

    if (curl) {
        // === 465 (Implicit TLS) ===
        curl_easy_setopt(curl, CURLOPT_URL, "smtps://smtp.naver.com:465"); // ✅ 465 사용
        // STARTTLS 전환 옵션(CURLOPT_USE_SSL)은 필요 없음

        // 인증
        curl_easy_setopt(curl, CURLOPT_USERNAME, from);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, app_password);

        // 주소 형식(각괄호 권장)
        CStringA mailFrom = "<" + CStringA(from) + ">";
        CStringA rcptTo = "<" + CStringA(to) + ">";
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, mailFrom.GetString());
        struct curl_slist* recipients = nullptr;
        recipients = curl_slist_append(recipients, rcptTo.GetString());
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // 데이터 업로드
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, payload_source);
        curl_easy_setopt(curl, CURLOPT_READDATA, &upload_ctx);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // 네트워크 안정화/타임아웃/프록시 무시
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 20L);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);
        curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);
        curl_easy_setopt(curl, CURLOPT_TCP_KEEPIDLE, 10L);
        curl_easy_setopt(curl, CURLOPT_TCP_KEEPINTVL, 10L);
        curl_easy_setopt(curl, CURLOPT_PROXY, "");

        // SSL 검증(운영 권장값)
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

        // 로그/에러 버퍼
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);

        // 전송
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            CStringA errA = errbuf[0] ? errbuf : curl_easy_strerror(res);
            reason.Format(_T("메일 발송 실패(%d): %s"), (int)res, (LPCTSTR)CA2T(errA));
        }

        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return res == CURLE_OK;
}

