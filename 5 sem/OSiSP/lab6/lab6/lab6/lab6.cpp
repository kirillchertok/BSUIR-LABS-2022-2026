#include <iostream>
#include <string>
#include <comdef.h>
#include <vector>
#include <Wbemidl.h>

#pragma comment(lib, "wbemuuid.lib")

void initializeCOM(IWbemLocator** pLoc, IWbemServices** pSvc) {
    HRESULT hres;

    hres = CoInitializeEx(0, COINIT_MULTITHREADED);

    hres = CoInitializeSecurity(
        NULL,
        -1,
        NULL,
        NULL,
        RPC_C_AUTHN_LEVEL_DEFAULT,
        RPC_C_IMP_LEVEL_IMPERSONATE,
        NULL,
        EOAC_NONE,
        NULL
    );

    hres = CoCreateInstance(
        CLSID_WbemLocator,
        0,
        CLSCTX_INPROC_SERVER,
        IID_IWbemLocator, (LPVOID*)pLoc);

    hres = (*pLoc)->ConnectServer(
        _bstr_t(L"ROOT\\CIMV2"),
        NULL,
        NULL,
        0,
        NULL,
        0,
        0,
        pSvc);

    hres = CoSetProxyBlanket(
        *pSvc,
        RPC_C_AUTHN_WINNT,
        RPC_C_AUTHZ_NONE,
        NULL,
        RPC_C_AUTHN_LEVEL_CALL,
        RPC_C_IMP_LEVEL_IMPERSONATE,
        NULL,
        EOAC_NONE
    );
}

void queryWMI(IWbemServices* pSvc, const std::wstring& query, const std::vector<std::wstring>& properties) {
    IEnumWbemClassObject* pEnumerator = NULL;
    HRESULT hres = pSvc->ExecQuery(
        bstr_t("WQL"),
        bstr_t(query.c_str()),
        WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
        NULL,
        &pEnumerator);

    IWbemClassObject* pclsObj;
    ULONG uReturn = 0;

    while (pEnumerator) {
        HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);
        if (0 == uReturn) break;

        VARIANT vtProp;
        for (const auto& prop : properties) {
            hr = pclsObj->Get(prop.c_str(), 0, &vtProp, 0, 0);
            if (SUCCEEDED(hr) && (vtProp.vt == VT_BSTR || vtProp.vt == VT_I4 || vtProp.vt == VT_UI8)) {
                if (vtProp.vt == VT_BSTR) {
                    wprintf(L"%s : %s\n", prop.c_str(), vtProp.bstrVal);
                }
                else if (vtProp.vt == VT_I4 || vtProp.vt == VT_UI8) {
                    wprintf(L"%s : %llu\n", prop.c_str(), vtProp.ullVal);
                }
            }
            VariantClear(&vtProp);
        }
        std::wcout << std::endl;
        pclsObj->Release();
    }
    pEnumerator->Release();
}


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    setlocale(0, "");

    IWbemLocator* pLoc = NULL;
    IWbemServices* pSvc = NULL;

    initializeCOM(&pLoc, &pSvc);

    std::wcout << L"Processor Information:" << std::endl;
    queryWMI(pSvc, L"SELECT Name, NumberOfCores, NumberOfLogicalProcessors, MaxClockSpeed FROM Win32_Processor",
        { L"Name", L"NumberOfCores", L"NumberOfLogicalProcessors", L"MaxClockSpeed" });

    std::wcout << L"\nPhysical Memory Information:" << std::endl;
    queryWMI(pSvc, L"SELECT Capacity, Speed, Manufacturer FROM Win32_PhysicalMemory",
        { L"Capacity", L"Speed", L"Manufacturer" });

    std::wcout << L"\nOperating System Information:" << std::endl;
    queryWMI(pSvc, L"SELECT Caption, Version, OSArchitecture, BuildNumber, FreePhysicalMemory, TotalVisibleMemorySize FROM Win32_OperatingSystem",
        { L"Caption", L"Version", L"OSArchitecture", L"BuildNumber", L"FreePhysicalMemory", L"TotalVisibleMemorySize" });

    std::wcout << L"\nLogical Disk Information:" << std::endl;
    queryWMI(pSvc, L"SELECT DeviceID, VolumeName, FileSystem, FreeSpace, Size FROM Win32_LogicalDisk",
        { L"DeviceID", L"VolumeName", L"FileSystem", L"FreeSpace", L"Size" });

    std::wcout << L"\nVideo Controller Information:" << std::endl;
    queryWMI(pSvc, L"SELECT Name, AdapterRAM, DriverVersion FROM Win32_VideoController",
        { L"Name", L"AdapterRAM", L"DriverVersion" });

    pSvc->Release();
    pLoc->Release();
    CoUninitialize();
}