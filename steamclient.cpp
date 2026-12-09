
//#include "dll.h"
#include "Windows.h"
#ifdef _WIN64
#define DLL_NAME "steam_api64.dll"
#else
#define DLL_NAME "steam_api.dll"
#endif

extern "C" __declspec( dllexport )  void *CreateInterface( const char *pName, int *pReturnCode )
{
    //PRINT_DEBUG("steamclient CreateInterface %s\n", pName);
    HMODULE steam_api = GetModuleHandleA(DLL_NAME);
    if (!steam_api) {
        steam_api = LoadLibraryA(DLL_NAME);
    }
    if (!steam_api) {
        if (pReturnCode) *pReturnCode = 1;
        return nullptr;
    }

    void *(__cdecl* create_interface)(const char*) = (void * (__cdecl *)(const char*))GetProcAddress(steam_api, "SteamInternal_CreateInterface");
    if (!create_interface) {
        if (pReturnCode) *pReturnCode = 1;
        return nullptr;
    }

    void *iface = create_interface(pName);
    if (pReturnCode) *pReturnCode = iface ? 0 : 1;
    return iface;
}
