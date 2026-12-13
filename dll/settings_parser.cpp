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

#include "settings_parser.h"

static void consume_bom(std::ifstream &input)
{
    int bom[3];
    bom[0] = input.get();
    bom[1] = input.get();
    bom[2] = input.get();
    if (bom[0] != 0xEF || bom[1] != 0xBB || bom[2] != 0xBF) {
        input.clear();
        input.seekg(0);
    }
}

static void strip_utf8_bom_inplace(char *buf, size_t max_size)
{
    if (!buf || max_size < 4) return;
    if (static_cast<unsigned char>(buf[0]) == 0xEF &&
        static_cast<unsigned char>(buf[1]) == 0xBB &&
        static_cast<unsigned char>(buf[2]) == 0xBF) {
        size_t len = strnlen(buf, max_size);
        if (len >= 3) {
            memmove(buf, buf + 3, len - 3);
            buf[len - 3] = '\0';
        }
    }
}

static std::string trim_ascii_whitespace(const std::string &s)
{
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        --end;
    }
    return s.substr(start, end - start);
}

static std::string clean_config_line(const std::string &raw_line, bool strip_inline_comment = false)
{
    std::string line = raw_line;
    if (strip_inline_comment) {
        size_t hash_pos = line.find('#');
        if (hash_pos != std::string::npos) {
            line.erase(hash_pos);
        }
    }
    line = trim_ascii_whitespace(line);
    if (!line.empty() && line.front() == '#') {
        return std::string();
    }
    return line;
}

static std::string to_lower_ascii(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

static std::string extract_first_config_value(const char *buf, size_t max_size, bool strip_inline_comment = true)
{
    if (!buf || max_size == 0) return std::string();
    size_t len = strnlen(buf, max_size);
    std::string content(buf, len);
    if (content.size() >= 3 &&
        static_cast<unsigned char>(content[0]) == 0xEF &&
        static_cast<unsigned char>(content[1]) == 0xBB &&
        static_cast<unsigned char>(content[2]) == 0xBF) {
        content.erase(0, 3);
    }
    std::istringstream iss(content);
    for (std::string line; std::getline(iss, line); ) {
        line = clean_config_line(line, strip_inline_comment);
        if (!line.empty()) return line;
    }
    return std::string();
}

static void load_custom_broadcasts(std::string broadcasts_filepath, std::set<IP_PORT> &custom_broadcasts)
{
    PRINT_DEBUG("Broadcasts file path: %s\n", broadcasts_filepath.c_str());
    std::ifstream broadcasts_file(utf8_decode(broadcasts_filepath));
    if (broadcasts_file.is_open()) {
        consume_bom(broadcasts_file);
        std::string line;
        while (std::getline(broadcasts_file, line)) {
            line = clean_config_line(line, true);
            if (line.empty()) continue;
            std::set<IP_PORT> ips = Networking::resolve_ip(line);
            custom_broadcasts.insert(ips.begin(), ips.end());
        }
    }
}

template<typename Out>
static void split_string(const std::string &s, char delim, Out result) {
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) {
        *(result++) = item;
    }
}

static void load_gamecontroller_settings(Settings *settings)
{
    std::string path = Local_Storage::get_game_settings_path() + "controller";
    std::vector<std::string> paths = Local_Storage::get_filenames_path(path);

    for (auto & p: paths) {
        size_t length = p.length();
        if (length < 4) continue;
        if (p.empty() || std::toupper(static_cast<unsigned char>(p.back())) != 'T') continue;
        if (std::toupper(static_cast<unsigned char>(p[length - 2])) != 'X') continue;
        if (std::toupper(static_cast<unsigned char>(p[length - 3])) != 'T') continue;
        if (p[length - 4] != '.') continue;

        PRINT_DEBUG("controller config %s\n", p.c_str());
        std::string action_set_name = p.substr(0, length - 4);
        std::transform(action_set_name.begin(), action_set_name.end(), action_set_name.begin(),[](unsigned char c){ return std::toupper(c); });

        std::string controller_config_path = path + PATH_SEPARATOR + p;
        std::ifstream input( utf8_decode(controller_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            std::map<std::string, std::pair<std::set<std::string>, std::string>> button_pairs;

            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, false);
                if (line.empty()) continue;

                std::string action_name;
                std::string button_name;
                std::string source_mode;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    action_name = trim_ascii_whitespace(line.substr(0, deliminator));
                    std::size_t deliminator2 = line.find("=", deliminator + 1);

                    if (deliminator2 != std::string::npos && deliminator2 != line.size()) {
                        button_name = trim_ascii_whitespace(line.substr(deliminator + 1, deliminator2 - (deliminator + 1)));
                        source_mode = trim_ascii_whitespace(line.substr(deliminator2 + 1));
                    } else {
                        button_name = trim_ascii_whitespace(line.substr(deliminator + 1));
                        source_mode = "";
                    }
                }

                if (action_name.empty()) continue;
                std::transform(action_name.begin(), action_name.end(), action_name.begin(),[](unsigned char c){ return std::toupper(c); });
                std::transform(button_name.begin(), button_name.end(), button_name.begin(),[](unsigned char c){ return std::toupper(c); });
                std::pair<std::set<std::string>, std::string> button_config = {{}, source_mode};
                std::vector<std::string> raw_buttons;
                split_string(button_name, ',', std::back_inserter(raw_buttons));
                for (auto &btn : raw_buttons) {
                    std::string trimmed_btn = trim_ascii_whitespace(btn);
                    if (!trimmed_btn.empty()) {
                        button_config.first.insert(trimmed_btn);
                    }
                }
                button_pairs[action_name] = button_config;
                PRINT_DEBUG("Added %s %s %s\n", action_name.c_str(), button_name.c_str(), source_mode.c_str());
            }

            settings->controller_settings.action_sets[action_set_name] = button_pairs;
            PRINT_DEBUG("Added %u action names to %s\n", button_pairs.size(), action_set_name.c_str());
        }
    }

    settings->glyphs_directory = path + (PATH_SEPARATOR "glyphs" PATH_SEPARATOR);
}

uint32 create_localstorage_settings(Settings **settings_client_out, Settings **settings_server_out, Local_Storage **local_storage_out)
{
    std::string program_path = Local_Storage::get_program_path(), save_path = Local_Storage::get_user_appdata_path();;

    PRINT_DEBUG("Current Path %s save_path: %s\n", program_path.c_str(), save_path.c_str());

    char array[64] = {};
    uint32 appid = 0;
    auto parse_appid_file = [&](const std::string &path) -> uint32 {
        memset(array, 0, sizeof(array));
        if (Local_Storage::get_file_data(path, array, sizeof(array) - 1) <= 0) return 0;
        std::string val = extract_first_config_value(array, sizeof(array), true);
        if (val.empty()) return 0;
        try {
            return static_cast<uint32>(std::stoul(val));
        } catch (...) {
            return 0;
        }
    };
    appid = parse_appid_file(Local_Storage::get_game_settings_path() + "steam_appid.txt");
    if (!appid) {
        appid = parse_appid_file("steam_appid.txt");
    }
    if (!appid) {
        appid = parse_appid_file(program_path + "steam_appid.txt");
    }

    if (!appid) {
        std::string str_appid = get_env_variable("SteamAppId");
        std::string str_gameid = get_env_variable("SteamGameId");
        PRINT_DEBUG("str_appid %s str_gameid: %s\n", str_appid.c_str(), str_gameid.c_str());
        uint32 appid_env = 0;
        uint32 gameid_env = 0;

        if (str_appid.size() > 0) {
            try {
                appid_env = std::stoul(str_appid);
            } catch (...) {
                appid_env = 0;
            }
        }

        if (str_gameid.size() > 0) {
            try {
                gameid_env = std::stoul(str_gameid);
            } catch (...) {
                gameid_env = 0;
            }
        }

        PRINT_DEBUG("appid_env %u gameid_env: %u\n", appid_env, gameid_env);
        if (appid_env) {
            appid = appid_env;
        }

        if (gameid_env) {
            appid = gameid_env;
        }
    }

    bool local_save = false;

    {
        char array[256] = {};
        bool found_local_save = Local_Storage::get_file_data(program_path + "local_save.txt", array, sizeof(array) - 1) != -1;
        if (!found_local_save) {
            memset(array, 0, sizeof(array));
            found_local_save = Local_Storage::get_file_data(Local_Storage::get_game_settings_path() + "local_save.txt", array, sizeof(array) - 1) != -1;
        }
        if (found_local_save) {
            std::string rel = extract_first_config_value(array, sizeof(array), true);
            save_path = program_path + Settings::sanitize(rel);
            local_save = true;
        }
    }

    PRINT_DEBUG("Set save_path: %s\n", save_path.c_str());
    Local_Storage *local_storage = new Local_Storage(save_path);
    local_storage->setAppId(appid);

    // Listen port
    char array_port[16] = {};
    array_port[0] = '0';
    local_storage->get_data_settings("listen_port.txt", array_port, sizeof(array_port) - 1);
    strip_utf8_bom_inplace(array_port, sizeof(array_port));
    uint16 port = 0;
    try {
        port = static_cast<uint16>(std::stoul(array_port));
    } catch (...) {}
    if (port == 0) {
        port = DEFAULT_PORT;
        snprintf(array_port, sizeof(array_port), "%hu", port);
        local_storage->store_data_settings("listen_port.txt", array_port, strlen(array_port));
    }


    // Custom broadcasts
    std::set<IP_PORT> custom_broadcasts;
    load_custom_broadcasts(local_storage->get_global_settings_path() + "custom_broadcasts.txt", custom_broadcasts);
    load_custom_broadcasts(Local_Storage::get_game_settings_path() + "custom_broadcasts.txt", custom_broadcasts);

    // Acount name
    char name[128] = {};
    if (local_storage->get_data_settings("account_name.txt", name, sizeof(name) - 1) <= 0) {
        strcpy(name, DEFAULT_NAME);
        local_storage->store_data_settings("account_name.txt", name, strlen(name));
    } else {
        strip_utf8_bom_inplace(name, sizeof(name));
    }

    // Language
    char language[64] = {};
    if (local_storage->get_data_settings("language.txt", language, sizeof(language) - 1) <= 0) {
        strcpy(language, DEFAULT_LANGUAGE);
        local_storage->store_data_settings("language.txt", language, strlen(language));
    } else {
        strip_utf8_bom_inplace(language, sizeof(language));
    }

    // Steam ID
    char array_steam_id[32] = {};
    CSteamID user_id;
    uint64 steam_id = 0;
    bool generate_new = false;
    //try to load steam id from game specific settings folder first
    if (local_storage->get_data(Local_Storage::settings_storage_folder, "user_steam_id.txt", array_steam_id, sizeof(array_steam_id) - 1) > 0) {
        strip_utf8_bom_inplace(array_steam_id, sizeof(array_steam_id));
        user_id = CSteamID((uint64)std::atoll(array_steam_id));
        if (!user_id.IsValid()) {
            generate_new = true;
        }
    } else {
        generate_new = true;
    }

    if (generate_new) {
        generate_new = false;
        if (local_storage->get_data_settings("user_steam_id.txt", array_steam_id, sizeof(array_steam_id) - 1) > 0) {
            strip_utf8_bom_inplace(array_steam_id, sizeof(array_steam_id));
            user_id = CSteamID((uint64)std::atoll(array_steam_id));
            if (!user_id.IsValid()) {
                generate_new = true;
            }
        } else {
            generate_new = true;
        }
    }

    if (generate_new) {
        user_id = generate_steam_id_user();
        uint64 steam_id = user_id.ConvertToUint64();
        char temp_text[32] = {};
        snprintf(temp_text, sizeof(temp_text), "%llu", steam_id);
        local_storage->store_data_settings("user_steam_id.txt", temp_text, strlen(temp_text));
    }

    std::set<std::string> supported_languages;

    {
        std::string lang_config_path = Local_Storage::get_game_settings_path() + "supported_languages.txt";
        std::ifstream input( utf8_decode(lang_config_path) );

        std::string first_language;
        if (input.is_open()) {
            consume_bom(input);
            for( std::string line; getline( input, line ); ) {
                std::string lang = clean_config_line(line, true);
                if (lang.empty()) continue;

                try {
                    if (!first_language.size()) first_language = lang;
                    supported_languages.insert(lang);
                    PRINT_DEBUG("Added supported_language %s\n", lang.c_str());
                } catch (...) {}
            }
        }

        std::string sanitized_language = Settings::sanitize(language);
        if (!supported_languages.empty() && !supported_languages.count(sanitized_language)) {
            if (first_language.size()) {
                memset(language, 0, sizeof(language));
                first_language.copy(language, sizeof(language) - 1);
            }
        }
    }

    bool steam_offline_mode = false;
    bool disable_networking = false;
    bool disable_overlay = false;
    bool disable_lobby_creation = false;
    int build_id = 10;

    bool warn_forced = false;

    {
        std::string steam_settings_path = Local_Storage::get_game_settings_path();

        std::vector<std::string> paths = Local_Storage::get_filenames_path(steam_settings_path);
        for (auto & p: paths) {
            PRINT_DEBUG("steam settings path %s\n", p.c_str());
            std::string lower_p = to_lower_ascii(p);
            if (lower_p == "offline.txt") {
                steam_offline_mode = true;
            } else if (lower_p == "disable_networking.txt") {
                disable_networking = true;
            } else if (lower_p == "disable_overlay.txt") {
                disable_overlay = true;
            } else if (lower_p == "disable_lobby_creation.txt") {
                disable_lobby_creation = true;
            } else if (lower_p == "force_language.txt") {
                int len = Local_Storage::get_file_data(steam_settings_path + p, language, sizeof(language) - 1);
                if (len > 0) {
                    language[len] = 0;
                    strip_utf8_bom_inplace(language, sizeof(language));
                    warn_forced = true;
                }
            } else if (lower_p == "force_steamid.txt") {
                char steam_id_text[64] = {};
                if (Local_Storage::get_file_data(steam_settings_path + p, steam_id_text, sizeof(steam_id_text) - 1) > 0) {
                    std::string val = extract_first_config_value(steam_id_text, sizeof(steam_id_text), true);
                    CSteamID temp_id = CSteamID((uint64)std::atoll(val.c_str()));
                    if (temp_id.IsValid()) {
                        user_id = temp_id;
                        warn_forced = true;
                    }
                }
            } else if (lower_p == "force_account_name.txt") {
                int len = Local_Storage::get_file_data(steam_settings_path + p, name, sizeof(name) - 1);
                if (len > 0) {
                    name[len] = 0;
                    strip_utf8_bom_inplace(name, sizeof(name));
                    warn_forced = true;
                }
            } else if (lower_p == "force_listen_port.txt") {
                char array_port[64] = {};
                int len = Local_Storage::get_file_data(steam_settings_path + p, array_port, sizeof(array_port) - 1);
                if (len > 0) {
                    std::string val = extract_first_config_value(array_port, sizeof(array_port), true);
                    try {
                        if (!val.empty()) {
                            port = static_cast<uint16>(std::stoul(val));
                            warn_forced = true;
                        }
                    } catch (...) {}
                }
            } else if (lower_p == "build_id.txt") {
                char array_id[64] = {};
                int len = Local_Storage::get_file_data(steam_settings_path + p, array_id, sizeof(array_id) - 1);
                if (len > 0) {
                    std::string val = extract_first_config_value(array_id, sizeof(array_id), true);
                    try {
                        if (!val.empty()) {
                            build_id = std::stoi(val);
                        }
                    } catch (...) {}
                }
            }
        }
    }

    Settings *settings_client = new Settings(user_id, CGameID(appid), name, language, steam_offline_mode);
    Settings *settings_server = new Settings(generate_steam_id_server(), CGameID(appid), name, language, steam_offline_mode);
    settings_client->set_port(port);
    settings_server->set_port(port);
    settings_client->custom_broadcasts = custom_broadcasts;
    settings_server->custom_broadcasts = custom_broadcasts;
    settings_client->disable_networking = disable_networking;
    settings_server->disable_networking = disable_networking;
    settings_client->disable_overlay = disable_overlay;
    settings_server->disable_overlay = disable_overlay;
    settings_client->disable_lobby_creation = disable_lobby_creation;
    settings_server->disable_lobby_creation = disable_lobby_creation;
    settings_client->build_id = build_id;
    settings_server->build_id = build_id;
    settings_client->warn_forced = warn_forced;
    settings_server->warn_forced = warn_forced;
    settings_client->warn_local_save = local_save;
    settings_server->warn_local_save = local_save;
    settings_client->supported_languages = supported_languages;
    settings_server->supported_languages = supported_languages;

    {
        std::string dlc_config_path = Local_Storage::get_game_settings_path() + "DLC.txt";
        std::ifstream input( utf8_decode(dlc_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            settings_client->unlockAllDLC(false);
            settings_server->unlockAllDLC(false);
            PRINT_DEBUG("Locking all DLC\n");

            for( std::string line; std::getline( input, line ); ) {
                line = clean_config_line(line, false);
                if (line.empty()) continue;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    try {
                        AppId_t appid = std::stoul(trim_ascii_whitespace(line.substr(0, deliminator)));
                        std::string name = trim_ascii_whitespace(line.substr(deliminator + 1));
                        bool available = true;

                        if (appid) {
                            PRINT_DEBUG("Adding DLC: %u|%s| %u\n", appid, name.c_str(), available);
                            settings_client->addDLC(appid, name, available);
                            settings_server->addDLC(appid, name, available);
                        }
                    } catch (...) {}
                }
            }
        } else {
            //unlock all DLC
            PRINT_DEBUG("Unlocking all DLC\n");
            settings_client->unlockAllDLC(true);
            settings_server->unlockAllDLC(true);
        }
    }

    {
        std::string unlock_all_dlc_path = Local_Storage::get_game_settings_path() + "unlock_all_dlc.txt";
        std::ifstream input( utf8_decode(unlock_all_dlc_path) );
        if (input.is_open()) {
            consume_bom(input);
            std::string val;
            input >> val;
            if (!val.empty() && (val[0] == '0' || val[0] == 'f' || val[0] == 'F' || val[0] == 'd' || val[0] == 'D')) {
                PRINT_DEBUG("Disabling Unlock all DLC via unlock_all_dlc.txt content\n");
                settings_client->unlockAllDLC(false);
                settings_server->unlockAllDLC(false);
            } else {
                PRINT_DEBUG("Forcing Unlock all DLC via unlock_all_dlc.txt content\n");
                settings_client->unlockAllDLC(true);
                settings_server->unlockAllDLC(true);
            }
        }
    }

    {
        std::string dlc_config_path = Local_Storage::get_game_settings_path() + "app_paths.txt";
        std::ifstream input( utf8_decode(dlc_config_path) );

        if (input.is_open()) {
            consume_bom(input);
            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, false);
                if (line.empty()) continue;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    try {
                        AppId_t appid = std::stoul(trim_ascii_whitespace(line.substr(0, deliminator)));
                        std::string rel_path = trim_ascii_whitespace(line.substr(deliminator + 1));
                        std::string path = canonical_path(program_path + rel_path);

                        if (appid) {
                            if (path.size()) {
                                PRINT_DEBUG("Adding app path: %u|%s|\n", appid, path.c_str());
                                settings_client->setAppInstallPath(appid, path);
                                settings_server->setAppInstallPath(appid, path);
                            } else {
                                PRINT_DEBUG("Error adding app path for: %u does this path exist? |%s|\n", appid, rel_path.c_str());
                            }
                        }
                    } catch (...) {}
                }
            }
        }
    }

    {
        std::string dlc_config_path = Local_Storage::get_game_settings_path() + "leaderboards.txt";
        std::ifstream input( utf8_decode(dlc_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            settings_client->setCreateUnknownLeaderboards(false);
            settings_server->setCreateUnknownLeaderboards(false);

            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, false);
                if (line.empty()) continue;

                std::string leaderboard;
                unsigned int sort_method = 0;
                unsigned int display_type = 0;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    leaderboard = trim_ascii_whitespace(line.substr(0, deliminator));
                    std::size_t deliminator2 = line.find("=", deliminator + 1);
                    if (deliminator2 != std::string::npos && deliminator2 != line.size()) {
                        try {
                            sort_method = std::stoul(trim_ascii_whitespace(line.substr(deliminator + 1, deliminator2 - (deliminator + 1))));
                            display_type = std::stoul(trim_ascii_whitespace(line.substr(deliminator2 + 1)));
                        } catch (...) {
                            leaderboard.clear();
                        }
                    } else {
                        leaderboard.clear();
                    }
                }

                if (leaderboard.size() && sort_method <= k_ELeaderboardSortMethodDescending && display_type <= k_ELeaderboardDisplayTypeTimeMilliSeconds) {
                    PRINT_DEBUG("Adding leaderboard: %s|%u|%u\n", leaderboard.c_str(), sort_method, display_type);
                    settings_client->setLeaderboard(leaderboard, (ELeaderboardSortMethod)sort_method, (ELeaderboardDisplayType)display_type);
                    settings_server->setLeaderboard(leaderboard, (ELeaderboardSortMethod)sort_method, (ELeaderboardDisplayType)display_type);
                } else {
                    PRINT_DEBUG("Error adding leaderboard for: %s, are sort method %u or display type %u valid?\n", leaderboard.c_str(), sort_method, display_type);
                }
            }
        }
    }

    {
        std::string stats_config_path = Local_Storage::get_game_settings_path() + "stats.txt";
        std::ifstream input( utf8_decode(stats_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, false);
                if (line.empty()) continue;

                std::string stat_name;
                std::string stat_type;
                std::string stat_default_value;

                std::size_t deliminator = line.find("=");
                if (deliminator != 0 && deliminator != std::string::npos && deliminator != line.size()) {
                    stat_name = trim_ascii_whitespace(line.substr(0, deliminator));
                    std::size_t deliminator2 = line.find("=", deliminator + 1);

                    if (deliminator2 != std::string::npos && deliminator2 != line.size()) {
                        stat_type = trim_ascii_whitespace(line.substr(deliminator + 1, deliminator2 - (deliminator + 1)));
                        stat_default_value = trim_ascii_whitespace(line.substr(deliminator2 + 1));
                    } else {
                        stat_type = trim_ascii_whitespace(line.substr(deliminator + 1));
                        stat_default_value = "0";
                    }
                }

                std::transform(stat_type.begin(), stat_type.end(), stat_type.begin(),[](unsigned char c){ return std::tolower(c); });
                struct Stat_config config = {};

                try {
                    if (stat_type == "float") {
                        config.type = Stat_Type::STAT_TYPE_FLOAT;
                        config.default_value_float = std::stof(stat_default_value);
                    } else if (stat_type == "int") {
                        config.type = Stat_Type::STAT_TYPE_INT;
                        config.default_value_int = std::stol(stat_default_value);
                    } else if (stat_type == "avgrate") {
                        config.type = Stat_Type::STAT_TYPE_AVGRATE;
                        config.default_value_float = std::stof(stat_default_value);
                    } else {
                        PRINT_DEBUG("Error adding stat %s, type %s isn't valid\n", stat_name.c_str(), stat_type.c_str());
                        continue;
                    }
                } catch (...) {
                    PRINT_DEBUG("Error adding stat %s, default value %s isn't valid\n", stat_name.c_str(), stat_default_value.c_str());
                    continue;
                }

                if (stat_name.size()) {
                    PRINT_DEBUG("Adding stat type: %s|%u|%f|%u\n", stat_name.c_str(), config.type, config.default_value_float, config.default_value_int);
                    settings_client->setStatDefiniton(stat_name, config);
                    settings_server->setStatDefiniton(stat_name, config);
                } else {
                    PRINT_DEBUG("Error adding stat for: %s, empty name\n", stat_name.c_str());
                }
            }
        }
    }

    {
        std::string depots_config_path = Local_Storage::get_game_settings_path() + "depots.txt";
        std::ifstream input( utf8_decode(depots_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, true);
                if (line.empty()) continue;

                try {
                    DepotId_t depot_id = std::stoul(line);
                    settings_client->depots.push_back(depot_id);
                    settings_server->depots.push_back(depot_id);
                    PRINT_DEBUG("Added depot %u\n", depot_id);
                } catch (...) {}
            }
        }
    }

    {
        std::string depots_config_path = Local_Storage::get_game_settings_path() + "subscribed_groups.txt";
        std::ifstream input( utf8_decode(depots_config_path) );
        if (input.is_open()) {
            consume_bom(input);
            for( std::string line; getline( input, line ); ) {
                line = clean_config_line(line, true);
                if (line.empty()) continue;

                try {
                    uint64 source_id = std::stoull(line);
                    settings_client->subscribed_groups.insert(source_id);
                    settings_server->subscribed_groups.insert(source_id);
                    PRINT_DEBUG("Added source %llu\n", source_id);
                } catch (...) {}
            }
        }
    }

    {
        std::string mod_path = Local_Storage::get_game_settings_path() + "mods";
        std::vector<std::string> paths = Local_Storage::get_filenames_path(mod_path);
        for (auto & p: paths) {
            PRINT_DEBUG("mod directory %s\n", p.c_str());
            try {
                PublishedFileId_t id = std::stoull(p);
                settings_client->addMod(id, p, mod_path + PATH_SEPARATOR + p);
                settings_server->addMod(id, p, mod_path + PATH_SEPARATOR + p);
            } catch (...) {}
        }
    }

    load_gamecontroller_settings(settings_client);

    *settings_client_out = settings_client;
    *settings_server_out = settings_server;
    *local_storage_out = local_storage;

    reset_LastError();
    return appid;
}

void save_global_settings(Local_Storage *local_storage, char *name, char *language)
{
    if (!local_storage) return;
    if (name) {
        local_storage->store_data_settings("account_name.txt", name, strlen(name));
    }
    if (language) {
        local_storage->store_data_settings("language.txt", language, strlen(language));
    }
}
