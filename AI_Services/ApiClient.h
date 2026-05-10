#pragma once
#include <string>

// HTTP client using Windows-native WinHTTP — no external dependencies required.
class ApiClient
{
public:
    static bool Initialize(const std::string& api_key);
    static bool MakeRequest(const std::string& url, const std::string& json_payload, std::string& response);
    static std::string GetApiKey();
    static bool IsInternetAvailable();

private:
    static std::string s_api_key;
};
