#include "pch.h"
#include "DataManager.h"
#include "curl/curl.h"
#include <Wincrypt.h>
#include <vector>

#pragma comment(lib, "Crypt32.lib")

// --- 이전에 논의한 문자열 변환 관련 함수들 ---

// CString(유니코드, UTF-16)을 CStringA(UTF-8)로 안전하게 변환하는 헬퍼 함수
CStringA ConvertToUtf8(const CString& wideStr)
{
	if (wideStr.IsEmpty())
	{
		return "";
	}
	// 1. 변환에 필요한 버퍼의 크기를 계산합니다.
	int requiredSize = WideCharToMultiByte(CP_UTF8, 0, wideStr, -1, NULL, 0, NULL, NULL);
	// 2. 계산된 크기만큼 버퍼를 할당합니다.
	char* utf8Buffer = new char[requiredSize];
	// 3. 실제 변환을 수행합니다.
	WideCharToMultiByte(CP_UTF8, 0, wideStr, -1, utf8Buffer, requiredSize, NULL, NULL);

	CStringA result(utf8Buffer);
	delete[] utf8Buffer; // 메모리 해제
	return result;
}

// 이메일 제목(Subject)을 Base64로 인코딩하는 함수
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


// --- 기존의 데이터 생성 함수들 (수정 없음) ---

void CDataManager::GetProductDataForDay(int nYear, int nMonth, int nDay, std::vector<ProductData>& lineA, std::vector<ProductData>& lineB)
{
	// A 라인 데이터 생성
	lineA.push_back({ _T("CPU"), 100 + nDay + nMonth, 5 + nDay, 105 + nDay * 2 + nMonth, nDay });
	lineA.push_back({ _T("GPU"), 80 - nDay + nMonth, 3, 83 - nDay + nMonth, 1 });

	// B 라인 데이터 생성
	lineB.push_back({ _T("RAM"), 200 + nDay, 10 + nDay, 210 + nDay * 2, nDay * 2 });
}

void CDataManager::GetSummaryDataForMonth(int nYear, int nMonth, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
	for (int day = 1; day <= 30; day++) // 30일까지만 있다고 가정
	{
		CString strDay;
		strDay.Format(_T("%d일"), day);
		lineA.push_back({ strDay, (100 + day + nMonth) + (80 - day + nMonth), (5 + day) + 3, day + 1 });
		lineB.push_back({ strDay, 200 + day, 10 + day, day * 2 });
	}
}

void CDataManager::GetSummaryDataForYear(int nYear, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
	for (int month = 1; month <= 12; month++)
	{
		CString strMonth;
		strMonth.Format(_T("%d월"), month);
		lineA.push_back({ strMonth, (180 + month * 2) * 30, (8 + month) * 30, (month + 1) * 30 });
		lineB.push_back({ strMonth, (200 + month) * 30, (10 + month) * 30, (month * 2) * 30 });
	}
}

bool CDataManager::RequestData(const std::vector<CString>& items, CString& reason)
{
	// 현재는 항상 성공을 반환하는 시뮬레이션 코드
	return true;
}


// --- 한글 깨짐 문제가 해결된 SendMail 함수 ---

bool CDataManager::SendMail(const CString& attachmentPath, const CString& toRecipient, CString& reason)
{
	// 네이버 계정/앱비밀번호
	const char* from = "kh36s369@naver.com";
	const char* app_password = "7NEZ4ZKRU2ZU"; // 실제 앱 비밀번호로 교체 필요

	// <<-- 수정: 새로 만든 ConvertToUtf8 함수 사용 -->>
	CStringA toUtf8 = ConvertToUtf8(toRecipient);
	const char* to = toUtf8.GetString();

	CURL* curl = nullptr;
	CURLcode res = CURLE_OK;

	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();

	if (!curl) {
		reason = _T("curl_easy_init() failed");
		return false;
	}

	// ----- MIME 파트 생성 (파일 첨부의 핵심) -----
	curl_mime* mime = curl_mime_init(curl);
	curl_mimepart* part;

	// 1. 본문 텍스트 파트
	part = curl_mime_addpart(mime);
	// <<-- 수정: 새로 만든 ConvertToUtf8 함수 사용 -->>
	CStringA body_text_utf8 = ConvertToUtf8(_T("요청하신 제조 데이터 파일을 첨부합니다.\r\n\r\n감사합니다."));
	const char* body_text = body_text_utf8.GetString();

	struct curl_slist* txt_headers = NULL;
	txt_headers = curl_slist_append(txt_headers, "Content-Type: text/plain; charset=UTF-8");
	curl_mime_headers(part, txt_headers, 1); // 헤더 소유권 이전
	curl_mime_data(part, body_text, CURL_ZERO_TERMINATED);

	// 2. 첨부파일 파트
	part = curl_mime_addpart(mime);
	// <<-- 수정: 새로 만든 ConvertToUtf8 함수 사용 -->>
	CStringA attachmentPathA = ConvertToUtf8(attachmentPath);
	curl_mime_filedata(part, attachmentPathA);

	CString fileName = attachmentPath.Mid(attachmentPath.ReverseFind(_T('\\')) + 1);
	// <<-- 수정: 새로 만든 ConvertToUtf8 함수 사용 -->>
	curl_mime_filename(part, ConvertToUtf8(fileName));
	curl_mime_type(part, "application/vnd.ms-excel");

	// ----- 메일 헤더 설정 -----
	struct curl_slist* headers = nullptr;
	CStringA toHeader = "To: <" + CStringA(to) + ">";
	CStringA fromHeader = "From: Manufacturing System <" + CStringA(from) + ">";

	// <<-- 수정: 새로 만든 ConvertToUtf8 함수 사용 -->>
	CStringA subjectUtf8 = ConvertToUtf8(_T("[제조 시스템] 데이터 파일 전송"));
	CStringA encodedSubject = "Subject: =?UTF-8?B?" + Base64Encode(subjectUtf8) + "?=";

	headers = curl_slist_append(headers, toHeader);
	headers = curl_slist_append(headers, fromHeader);
	headers = curl_slist_append(headers, encodedSubject);
	headers = curl_slist_append(headers, "MIME-Version: 1.0");

	// ----- libcurl 옵션 설정 -----
	char errbuf[CURL_ERROR_SIZE] = { 0 };
	curl_easy_setopt(curl, CURLOPT_URL, "smtps://smtp.naver.com:465");
	curl_easy_setopt(curl, CURLOPT_USERNAME, from);
	curl_easy_setopt(curl, CURLOPT_PASSWORD, app_password);

	CStringA mailFrom = "<" + CStringA(from) + ">";
	CStringA rcptTo = "<" + CStringA(to) + ">";
	curl_easy_setopt(curl, CURLOPT_MAIL_FROM, mailFrom.GetString());
	struct curl_slist* recipients = nullptr;
	recipients = curl_slist_append(recipients, rcptTo.GetString());
	curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 20L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 120L); // 파일 첨부를 위해 타임아웃을 넉넉하게
	curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL); // SSL/TLS 사용 강제
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
	curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);

	// ----- 전송 -----
	res = curl_easy_perform(curl);

	if (res != CURLE_OK) {
		CStringA errA = errbuf[0] ? errbuf : curl_easy_strerror(res);
		reason.Format(_T("메일 발송 실패(%d): %s"), (int)res, (LPCTSTR)CA2T(errA));
	}

	// ----- 리소스 정리 -----
	curl_slist_free_all(recipients);
	curl_mime_free(mime);
	curl_easy_cleanup(curl);
	curl_global_cleanup();

	return res == CURLE_OK;
}