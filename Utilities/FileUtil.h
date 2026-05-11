#pragma once
#include <windows.h>
#include <shobjidl.h>
#include <string>
#include <system_error>

class FileUtil {
public:
    static std::string PickFolder(const std::string& title = "Select a Folder") {
        std::string result = "";
        IFileOpenDialog* pFileOpen;

        // Create the FileOpenDialog object.
        HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_ALL, 
                IID_IFileOpenDialog, reinterpret_cast<void**>(&pFileOpen));

        if (SUCCEEDED(hr)) {
            // Set options for folder selection
            DWORD dwOptions;
            pFileOpen->GetOptions(&dwOptions);
            pFileOpen->SetOptions(dwOptions | FOS_PICKFOLDERS);
            
            // Set title
            std::wstring wTitle(title.begin(), title.end());
            pFileOpen->SetTitle(wTitle.c_str());

            // Show the Open dialog box.
            hr = pFileOpen->Show(NULL);

            // Get the file name from the dialog box.
            if (SUCCEEDED(hr)) {
                IShellItem* pItem;
                hr = pFileOpen->GetResult(&pItem);
                if (SUCCEEDED(hr)) {
                    PWSTR pszFilePath;
                    hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath);

                    if (SUCCEEDED(hr)) {
                        std::wstring wstr(pszFilePath);
                        int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
                        result.resize(size_needed);
                        WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &result[0], size_needed, NULL, NULL);
                        CoTaskMemFree(pszFilePath);
                    }
                    pItem->Release();
                }
            }
            pFileOpen->Release();
        }
        return result;
    }

    static std::string PickFile(const std::string& filter_name, const std::string& filter_spec, const std::string& title = "Select a File") {
        std::string result = "";
        IFileOpenDialog* pFileOpen;

        HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_ALL, 
                IID_IFileOpenDialog, reinterpret_cast<void**>(&pFileOpen));

        if (SUCCEEDED(hr)) {
            std::wstring wFilterName(filter_name.begin(), filter_name.end());
            std::wstring wFilterSpec(filter_spec.begin(), filter_spec.end());
            COMDLG_FILTERSPEC rgSpec[] = { { wFilterName.c_str(), wFilterSpec.c_str() } };
            pFileOpen->SetFileTypes(1, rgSpec);
            
            std::wstring wTitle(title.begin(), title.end());
            pFileOpen->SetTitle(wTitle.c_str());

            hr = pFileOpen->Show(NULL);

            if (SUCCEEDED(hr)) {
                IShellItem* pItem = NULL;
                hr = pFileOpen->GetResult(&pItem);
                if (SUCCEEDED(hr)) {
                    PWSTR pszFilePath;
                    hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath);
                    if (SUCCEEDED(hr)) {
                        std::wstring wstr(pszFilePath);
                        int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
                        result.resize(size_needed);
                        WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &result[0], size_needed, NULL, NULL);
                        CoTaskMemFree(pszFilePath);
                    }
                    pItem->Release();
                }
            }
            pFileOpen->Release();
        }
        return result;
    }
};
