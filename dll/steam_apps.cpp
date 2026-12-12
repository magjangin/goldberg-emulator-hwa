/* Copyright (C) 2019 Mr Goldberg
   This file is part of the Goldberg Emulator

   The Goldberg Emulator is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 3 of the License, or (at your option) any later version.

   The Goldberg Emulator is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the Goldberg Emulator; if not, see
   <http://www.gnu.org/licenses/>.  */

#include "steam_apps.h"
#include "local_storage.h"
#include <algorithm>
#include "../sha/sha1.hpp"

Steam_Apps::Steam_Apps(Settings *settings, class SteamCallResults *callback_results)
{
    this->settings = settings;
    this->callback_results = callback_results;
}

// returns 0 if the key does not exist
// this may be true on first call, since the app data may not be cached locally yet
// If you expect it to exists wait for the AppDataChanged_t after the first failure and ask again
int Steam_Apps::GetAppData( AppId_t nAppID, const char *pchKey, char *pchValue, int cchValueMax )
{
    //TODO
    PRINT_DEBUG("GetAppData %u %s\n", nAppID, pchKey);
    return 0;
}

bool Steam_Apps::BIsSubscribed()
{
    PRINT_DEBUG("BIsSubscribed\n");
    return true;
}

bool Steam_Apps::BIsLowViolence()
{
    PRINT_DEBUG("BIsLowViolence\n");
    return false;
}

bool Steam_Apps::BIsCybercafe()
{
    PRINT_DEBUG("BIsCybercafe\n");
    return false;
}

bool Steam_Apps::BIsVACBanned()
{
    PRINT_DEBUG("BIsVACBanned\n");
    return false;
}

const char *Steam_Apps::GetCurrentGameLanguage()
{
    PRINT_DEBUG("GetCurrentGameLanguage\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    return settings->get_language();
}

const char *Steam_Apps::GetAvailableGameLanguages()
{
    PRINT_DEBUG("GetAvailableGameLanguages\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    static std::string langs;
    static bool loaded = false;
    if (!loaded) {
        char buf[2048] = {0};
        int len = Local_Storage::get_file_data(Local_Storage::get_game_settings_path() + "settings/available_languages.txt", buf, sizeof(buf) - 1);
        if (len > 0) {
            std::string raw(buf, len);
            if (raw.size() >= 3 &&
                static_cast<unsigned char>(raw[0]) == 0xEF &&
                static_cast<unsigned char>(raw[1]) == 0xBB &&
                static_cast<unsigned char>(raw[2]) == 0xBF) {
                raw.erase(0, 3);
            }
            std::stringstream ss(raw);
            std::string line;
            std::string joined;
            while (std::getline(ss, line)) {
                size_t comment_pos = line.find('#');
                if (comment_pos != std::string::npos) line.erase(comment_pos);
                line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
                line.erase(std::remove(line.begin(), line.end(), ' '), line.end());
                line.erase(std::remove(line.begin(), line.end(), '\t'), line.end());
                if (line.empty()) continue;
                if (!joined.empty()) joined += ",";
                joined += line;
            }
            langs = joined;
        } else {
            if (!settings->supported_languages.empty()) {
                std::string raw;
                for (const auto& lang : settings->supported_languages) {
                    if (!raw.empty()) raw += ",";
                    raw += lang;
                }
                langs = raw;
            } else {
                langs = settings->get_language();
            }
        }
        loaded = true;
    }
    return langs.c_str();
}


// only use this member if you need to check ownership of another game related to yours, a demo for example
bool Steam_Apps::BIsSubscribedApp( AppId_t appID )
{
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    if (appID == 0) {
        PRINT_DEBUG("BIsSubscribedApp %u returning true (appid 0)\n", appID);
        return true;
    }
    if (appID == settings->get_local_game_id().AppID()) {
        PRINT_DEBUG("BIsSubscribedApp %u returning true (main appid)\n", appID);
        return true;
    }
    bool ret = settings->hasDLC(appID);
    PRINT_DEBUG("BIsSubscribedApp %u returning %d\n", appID, ret);
    return ret;
}


// Takes AppID of DLC and checks if the user owns the DLC & if the DLC is installed
bool Steam_Apps::BIsDlcInstalled( AppId_t appID )
{
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    if (appID == 0) {
        PRINT_DEBUG("BIsDlcInstalled %u returning true (appid 0)\n", appID);
        return true;
    }
    bool ret = settings->hasDLC(appID);
    PRINT_DEBUG("BIsDlcInstalled %u returning %d\n", appID, ret);
    return ret;
}


// returns the Unix time of the purchase of the app
uint32 Steam_Apps::GetEarliestPurchaseUnixTime( AppId_t nAppID )
{
    PRINT_DEBUG("GetEarliestPurchaseUnixTime\n");
    //TODO ?
    return 1;
}


// Checks if the user is subscribed to the current app through a free weekend
// This function will return false for users who have a retail or other type of license
// Before using, please ask your Valve technical contact how to package and secure your free weekened
bool Steam_Apps::BIsSubscribedFromFreeWeekend()
{
    PRINT_DEBUG("BIsSubscribedFromFreeWeekend\n");
    return false;
}


// Returns the number of DLC pieces for the running app
int Steam_Apps::GetDLCCount()
{
    PRINT_DEBUG("GetDLCCount\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    return settings->DLCCount();
}


// Returns metadata for DLC by index, of range [0, GetDLCCount()]
bool Steam_Apps::BGetDLCDataByIndex( int iDLC, AppId_t *pAppID, bool *pbAvailable, char *pchName, int cchNameBufferSize )
{
    PRINT_DEBUG("BGetDLCDataByIndex\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    AppId_t appid;
    bool available;
    std::string name;
    if (!settings->getDLC(iDLC, appid, available, name)) return false;

    if (pAppID) *pAppID = appid;
    if (pbAvailable) *pbAvailable = settings->hasDLC(appid);
    if (pchName && cchNameBufferSize > 0) {
        size_t copy_len = name.size();
        if (copy_len >= (size_t)cchNameBufferSize) {
            copy_len = (size_t)cchNameBufferSize - 1;
        }
        if (copy_len > 0) {
            memcpy(pchName, name.data(), copy_len);
        }
        pchName[copy_len] = 0;
    }

    return true;
}


// Install/Uninstall control for optional DLC
void Steam_Apps::InstallDLC( AppId_t nAppID )
{
    PRINT_DEBUG("InstallDLC\n");
}

void Steam_Apps::UninstallDLC( AppId_t nAppID )
{
    PRINT_DEBUG("UninstallDLC\n");
}


// Request legacy cd-key for yourself or owned DLC. If you are interested in this
// data then make sure you provide us with a list of valid keys to be distributed
// to users when they purchase the game, before the game ships.
// You'll receive an AppProofOfPurchaseKeyResponse_t callback when
// the key is available (which may be immediately).
void Steam_Apps::RequestAppProofOfPurchaseKey( AppId_t nAppID )
{
    PRINT_DEBUG("RequestAppProofOfPurchaseKey\n");
}

// returns current beta branch name, 'public' is the default branch
bool Steam_Apps::GetCurrentBetaName( char *pchName, int cchNameBufferSize )
{
    PRINT_DEBUG("GetCurrentBetaName %i\n", cchNameBufferSize);
    if (!pchName || cchNameBufferSize <= 0) return false;

    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    static std::string beta_name;
    static bool loaded = false;
    if (!loaded) {
        char buf[256] = {0};
        int len = Local_Storage::get_file_data(Local_Storage::get_game_settings_path() + "settings/beta_name.txt", buf, sizeof(buf) - 1);
        if (len > 0) {
            std::string name(buf, len);
            if (name.size() >= 3 &&
                static_cast<unsigned char>(name[0]) == 0xEF &&
                static_cast<unsigned char>(name[1]) == 0xBB &&
                static_cast<unsigned char>(name[2]) == 0xBF) {
                name.erase(0, 3);
            }
            name.erase(std::remove(name.begin(), name.end(), '\n'), name.end());
            name.erase(std::remove(name.begin(), name.end(), '\r'), name.end());
            beta_name = name.empty() ? "public" : name;
        } else {
            beta_name = "public";
        }
        loaded = true;
    }

    if (beta_name.size() >= (size_t)cchNameBufferSize) {
        return false;
    }

    strncpy(pchName, beta_name.c_str(), cchNameBufferSize - 1);
    pchName[beta_name.size()] = '\0';
    return true;
}

// signal Steam that game files seems corrupt or missing
bool Steam_Apps::MarkContentCorrupt( bool bMissingFilesOnly )
{
    PRINT_DEBUG("MarkContentCorrupt\n");
    //TODO: warn user
    return true;
}

// return installed depots in mount order
uint32 Steam_Apps::GetInstalledDepots( AppId_t appID, DepotId_t *pvecDepots, uint32 cMaxDepots )
{
    PRINT_DEBUG("GetInstalledDepots %u, %u\n", appID, cMaxDepots);
    //TODO not sure about the behavior of this function, I didn't actually test this.
    if (!pvecDepots) return 0;
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    unsigned int count = settings->depots.size();
    if (cMaxDepots < count) count = cMaxDepots;
    std::copy(settings->depots.begin(), settings->depots.begin() + count, pvecDepots);
    return count;
}

uint32 Steam_Apps::GetInstalledDepots( DepotId_t *pvecDepots, uint32 cMaxDepots )
{
    PRINT_DEBUG("GetInstalledDepots old\n");
    return GetInstalledDepots( settings->get_local_game_id().AppID(), pvecDepots, cMaxDepots );
}

// returns current app install folder for AppID, returns folder name length
uint32 Steam_Apps::GetAppInstallDir( AppId_t appID, char *pchFolder, uint32 cchFolderBufferSize )
{
    PRINT_DEBUG("GetAppInstallDir %u %p %u\n", appID, pchFolder, cchFolderBufferSize);
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    //TODO return real path instead of dll path
    std::string installed_path = settings->getAppInstallPath(appID);

    if (installed_path.size() == 0) {
        std::string dll_path = get_full_program_path();
        std::string current_path = get_current_path();
        PRINT_DEBUG("paths %s %s\n", dll_path.c_str(), current_path.c_str());

        //Just pick the smallest path, it has the most chances of being the good one
        if (dll_path.size() > current_path.size() && current_path.size()) {
            installed_path = current_path;
        } else {
            installed_path = dll_path;
        }
    }

    PRINT_DEBUG("path %s\n", installed_path.c_str());
    if (cchFolderBufferSize && pchFolder) {
        snprintf(pchFolder, cchFolderBufferSize, "%s", installed_path.c_str());
    }

    return installed_path.length(); //Real steam always returns the actual path length, not the copied one.
}

// returns true if that app is installed (not necessarily owned)
bool Steam_Apps::BIsAppInstalled( AppId_t appID )
{
    PRINT_DEBUG("BIsAppInstalled %u\n", appID);
    return true;
}

// returns the SteamID of the original owner. If different from current user, it's borrowed
CSteamID Steam_Apps::GetAppOwner()
{
    PRINT_DEBUG("GetAppOwner\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    return settings->get_local_steam_id();
}

// Returns the associated launch param if the game is run via steam://run/<appid>//?param1=value1;param2=value2;param3=value3 etc.
// Parameter names starting with the character '@' are reserved for internal use and will always return and empty string.
// Parameter names starting with an underscore '_' are reserved for steam features -- they can be queried by the game,
// but it is advised that you not param names beginning with an underscore for your own features.
const char *Steam_Apps::GetLaunchQueryParam( const char *pchKey )
{
    PRINT_DEBUG("GetLaunchQueryParam %s\n", pchKey ? pchKey : "(null)");
    if (!pchKey || pchKey[0] == '\0' || pchKey[0] == '@') {
        return "";
    }

#ifdef _WIN32
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    static std::string last_value;
    last_value.clear();

    const char *cmd = GetCommandLineA();
    if (!cmd) return "";

    std::string cmd_str(cmd);
    std::string key(pchKey);

    // 1. Check Steam URL style ?param1=value1;param2=value2 or &param2=value2
    size_t qpos = cmd_str.find('?');
    if (qpos != std::string::npos) {
        size_t pos = qpos + 1;
        while (pos < cmd_str.size()) {
            size_t end = cmd_str.find_first_of(";& \"", pos);
            if (end == std::string::npos) end = cmd_str.size();
            std::string token = cmd_str.substr(pos, end - pos);
            size_t eq = token.find('=');
            if (eq != std::string::npos && token.substr(0, eq) == key) {
                last_value = token.substr(eq + 1);
                return last_value.c_str();
            }
            if (end >= cmd_str.size() || cmd_str[end] == ' ' || cmd_str[end] == '"') break;
            pos = end + 1;
        }
    }

    // 2. Check standard CLI flags: -key=value, +key=value, -key value, +key value
    const std::string prefixes[2] = { "-" + key, "+" + key };
    for (const auto &pref : prefixes) {
        size_t search_from = 0;
        while ((search_from = cmd_str.find(pref, search_from)) != std::string::npos) {
            bool valid_start = (search_from == 0 || cmd_str[search_from - 1] == ' ' || cmd_str[search_from - 1] == '\t');
            size_t after = search_from + pref.size();
            if (valid_start) {
                if (after < cmd_str.size() && cmd_str[after] == '=') {
                    size_t val_start = after + 1;
                    if (val_start < cmd_str.size() && cmd_str[val_start] == '"') {
                        size_t val_end = cmd_str.find('"', val_start + 1);
                        last_value = cmd_str.substr(val_start + 1, (val_end == std::string::npos ? cmd_str.size() : val_end) - (val_start + 1));
                    } else {
                        size_t val_end = cmd_str.find_first_of(" \t", val_start);
                        last_value = cmd_str.substr(val_start, (val_end == std::string::npos ? cmd_str.size() : val_end) - val_start);
                    }
                    return last_value.c_str();
                } else if (after < cmd_str.size() && (cmd_str[after] == ' ' || cmd_str[after] == '\t')) {
                    size_t val_start = cmd_str.find_first_not_of(" \t", after);
                    if (val_start != std::string::npos && cmd_str[val_start] != '-' && cmd_str[val_start] != '+') {
                        if (cmd_str[val_start] == '"') {
                            size_t val_end = cmd_str.find('"', val_start + 1);
                            last_value = cmd_str.substr(val_start + 1, (val_end == std::string::npos ? cmd_str.size() : val_end) - (val_start + 1));
                        } else {
                            size_t val_end = cmd_str.find_first_of(" \t", val_start);
                            last_value = cmd_str.substr(val_start, (val_end == std::string::npos ? cmd_str.size() : val_end) - val_start);
                        }
                        return last_value.c_str();
                    }
                }
            }
            search_from = after;
        }
    }
#endif
    return "";
}


// get download progress for optional DLC
bool Steam_Apps::GetDlcDownloadProgress( AppId_t nAppID, uint64 *punBytesDownloaded, uint64 *punBytesTotal )
{
    PRINT_DEBUG("GetDlcDownloadProgress\n");
    return false;
}
 

// return the buildid of this app, may change at any time based on backend updates to the game
int Steam_Apps::GetAppBuildId()
{
    PRINT_DEBUG("GetAppBuildId\n");
    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    return this->settings->build_id;
}


// Request all proof of purchase keys for the calling appid and asociated DLC.
// A series of AppProofOfPurchaseKeyResponse_t callbacks will be sent with
// appropriate appid values, ending with a final callback where the m_nAppId
// member is k_uAppIdInvalid (zero).
void Steam_Apps::RequestAllProofOfPurchaseKeys()
{
    PRINT_DEBUG("RequestAllProofOfPurchaseKeys\n");
}


STEAM_CALL_RESULT( FileDetailsResult_t )
SteamAPICall_t Steam_Apps::GetFileDetails( const char* pszFileName )
{
    PRINT_DEBUG("GetFileDetails %s\n", pszFileName);
    FileDetailsResult_t data = {};
    //TODO? this function should only return found if file is actually part of the steam depots
    if (pszFileName && file_exists_(pszFileName)) {
        data.m_eResult = k_EResultOK; //
        std::ifstream stream(utf8_decode(pszFileName), std::ios::binary);
        SHA1 checksum;
        checksum.update(stream);
        checksum.final().copy((char *)data.m_FileSHA, sizeof(data.m_FileSHA));
        data.m_ulFileSize = file_size_(pszFileName);
        //TODO data.m_unFlags; 0 is file //TODO: check if 64 is folder
    } else {
        data.m_eResult = k_EResultFileNotFound;
    }

    std::lock_guard<std::recursive_mutex> lock(global_mutex);
    return callback_results->addCallResult(data.k_iCallback, &data, sizeof(data));
}

// Get command line if game was launched via Steam URL, e.g. steam://run/<appid>//<command line>/.
// This method of passing a connect string (used when joining via rich presence, accepting an
// invite, etc) is preferable to passing the connect string on the operating system command
// line, which is a security risk.  In order for rich presence joins to go through this
// path and not be placed on the OS command line, you must set a value in your app's
// configuration on Steam.  Ask Valve for help with this.
//
// If game was already running and launched again, the NewUrlLaunchParameters_t will be fired.
int Steam_Apps::GetLaunchCommandLine( char *pszCommandLine, int cubCommandLine )
{
    PRINT_DEBUG("GetLaunchCommandLine %i\n", cubCommandLine);
    if (!pszCommandLine || cubCommandLine <= 0) return 0;

#ifdef _WIN32
    const char* cmdLine = GetCommandLineA();
    if (cmdLine) {
        size_t len = strlen(cmdLine);
        if (len >= (size_t)cubCommandLine) {
            len = (size_t)cubCommandLine - 1;
        }
        if (len > 0) {
            memcpy(pszCommandLine, cmdLine, len);
        }
        pszCommandLine[len] = '\0';
        return (int)len;
    }
#endif
    return 0;
}

// Check if user borrowed this game via Family Sharing, If true, call GetAppOwner() to get the lender SteamID
bool Steam_Apps::BIsSubscribedFromFamilySharing()
{
    PRINT_DEBUG("BIsSubscribedFromFamilySharing\n");
    return false;
}

// check if game is a timed trial with limited playtime
bool Steam_Apps::BIsTimedTrial( uint32* punSecondsAllowed, uint32* punSecondsPlayed )
{
    PRINT_DEBUG("BIsTimedTrial\n");
    if (punSecondsAllowed) *punSecondsAllowed = 0;
    if (punSecondsPlayed) *punSecondsPlayed = 0;
    return false;
}

// set current DLC AppID being played (or 0 if none). Allows Steam to track usage of major DLC extensions
bool Steam_Apps::SetDlcContext( AppId_t nAppID )
{
    PRINT_DEBUG("SetDlcContext %u\n", nAppID);
    return true;
}
