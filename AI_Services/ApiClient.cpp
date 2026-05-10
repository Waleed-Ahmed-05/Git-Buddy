#include "ApiClient.h"
#include <windows.h>
#include <winhttp.h>
#include <iostream>
#pragma comment(lib, "winhttp.lib")

std::string ApiClient::s_api_key = "";

// ---- helpers ---------------------------------------------------------------

static std::wstring ToWide(const std::string& s)
{
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], len);
    return w;
}

// Parse "https://host/path?query" → host (wide) + path (wide)
static void ParseUrl(const std::string& url, std::wstring& host, std::wstring& path)
{
    size_t start = url.find("://");
    if (start == std::string::npos) { host = L""; path = ToWide(url); return; }
    start += 3;
    size_t path_start = url.find('/', start);
    if (path_start == std::string::npos)
    {
        host = ToWide(url.substr(start));
        path = L"/";
    }
    else
    {
        host = ToWide(url.substr(start, path_start - start));
        path = ToWide(url.substr(path_start));
    }
}

// ---- public API ------------------------------------------------------------

bool ApiClient::Initialize(const std::string& api_key)
{
    s_api_key = api_key;
    return !s_api_key.empty();
}

std::string ApiClient::GetApiKey() { return s_api_key; }

bool ApiClient::IsInternetAvailable()
{
    HINTERNET hSession = WinHttpOpen(L"GitBuddy/1.0",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;
    WinHttpSetTimeouts(hSession, 3000, 3000, 3000, 3000);

    HINTERNET hConnect = WinHttpConnect(hSession, L"www.google.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
    bool ok = false;
    if (hConnect)
    {
        HINTERNET hReq = WinHttpOpenRequest(hConnect, L"HEAD", L"/", NULL,
            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (hReq)
        {
            ok = WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, NULL, 0, 0, 0) &&
                 WinHttpReceiveResponse(hReq, NULL);
            WinHttpCloseHandle(hReq);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return ok;
}

int ApiClient::MakeRequest(const std::string& url, const std::string& json_payload, std::string& response)
{
    if (s_api_key.empty())
    {
        std::cerr << "[ApiClient] Error: API key not initialized\n";
        return 0;
    }
    
    response.clear();
    std::wstring host, path;
    ParseUrl(url, host, path);

    if (host.empty())
    {
        std::cerr << "[ApiClient] Error: Invalid URL\n";
        return 0;
    }

    HINTERNET hSession = WinHttpOpen(L"GitBuddy/1.0 AI Client",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) { std::cerr << "[ApiClient] WinHttpOpen failed\n"; return 0; }

    WinHttpSetTimeouts(hSession, 10000, 10000, 30000, 60000);

    HINTERNET hConnect = WinHttpConnect(hSession, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect)
    {
        std::cerr << "[ApiClient] WinHttpConnect failed\n";
        WinHttpCloseHandle(hSession);
        return 0;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", path.c_str(), NULL,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!hRequest)
    {
        std::cerr << "[ApiClient] WinHttpOpenRequest failed\n";
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return 0;
    }

    WinHttpAddRequestHeaders(hRequest, L"Content-Type: application/json\r\n",
        (DWORD)-1, WINHTTP_ADDREQ_FLAG_ADD);

    BOOL sent = WinHttpSendRequest(hRequest,
        WINHTTP_NO_ADDITIONAL_HEADERS, 0,
        (LPVOID)json_payload.c_str(), (DWORD)json_payload.size(),
        (DWORD)json_payload.size(), 0);

    if (!sent || !WinHttpReceiveResponse(hRequest, NULL))
    {
        std::cerr << "[ApiClient] Request/Response failed (error " << GetLastError() << ")\n";
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return 0;
    }

    // Capture Status Code
    DWORD statusCode = 0;
    DWORD dwSize = sizeof(statusCode);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &dwSize, WINHTTP_NO_HEADER_INDEX);

    char buf[8192];
    DWORD bytesAvail = 0, bytesRead = 0;
    while (WinHttpQueryDataAvailable(hRequest, &bytesAvail) && bytesAvail > 0)
    {
        DWORD toRead = min(bytesAvail, (DWORD)sizeof(buf));
        if (WinHttpReadData(hRequest, buf, toRead, &bytesRead) && bytesRead > 0)
            response.append(buf, bytesRead);
        else
            break;
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    if (statusCode != 200) {
        std::cout << "[ApiClient] Request returned status: " << statusCode << "\n";
    }
    return (int)statusCode;
}
