#!/bin/bash

# usage: sh find_interfaces.sh "path to original steam api .dll or .so" > steam_interfaces.txt

# created by supergoat from cs.rin.ru
# modified by Mr_Goldberg & Hwa Preservation Build

fi="$1"

if [ -z "$fi" ]; then
    echo "Usage: $0 <path to original steam_api.dll / steam_api64.dll / libsteam_api.so>" >&2
    exit 1
fi

if [ ! -f "$fi" ]; then
    echo "Error: file not found: $fi" >&2
    exit 1
fi

STRINGS_CACHE="$(strings "$fi")"

findinterface() {
    printf '%s\n' "$STRINGS_CACHE" | grep -oE "${1}[0-9]{3}" || true
}

{
    findinterface SteamClient
    findinterface SteamGameServer
    findinterface SteamGameServerStats
    findinterface SteamUser
    findinterface SteamFriends
    findinterface SteamUtils
    findinterface SteamMatchMaking
    findinterface SteamMatchMakingServers
    findinterface STEAMUSERSTATS_INTERFACE_VERSION
    findinterface STEAMAPPS_INTERFACE_VERSION
    findinterface SteamNetworking
    findinterface SteamNetworkingSocketsSerialized
    findinterface SteamNetworkingSockets
    findinterface SteamNetworkingUtils
    findinterface SteamNetworkingMessages
    findinterface SteamGameCoordinator
    findinterface STEAMREMOTESTORAGE_INTERFACE_VERSION
    findinterface STEAMSCREENSHOTS_INTERFACE_VERSION
    findinterface STEAMHTTP_INTERFACE_VERSION
    findinterface STEAMUNIFIEDMESSAGES_INTERFACE_VERSION
    findinterface STEAMUGC_INTERFACE_VERSION
    findinterface STEAMAPPLIST_INTERFACE_VERSION
    findinterface STEAMMUSIC_INTERFACE_VERSION
    findinterface STEAMMUSICREMOTE_INTERFACE_VERSION
    findinterface STEAMHTMLSURFACE_INTERFACE_VERSION_
    findinterface STEAMINVENTORY_INTERFACE_V
    findinterface SteamController
    findinterface SteamInput
    findinterface SteamParties
    findinterface SteamMatchGameSearch
    findinterface STEAMREMOTEPLAY_INTERFACE_VERSION
    findinterface STEAMPARENTALSETTINGS_INTERFACE_VERSION
    findinterface SteamMasterServerUpdater
    findinterface STEAMTV_INTERFACE_V
    findinterface STEAMVIDEO_INTERFACE_V
    findinterface STEAMTIMELINE_INTERFACE_V

    ctrl_matches="$(findinterface STEAMCONTROLLER_INTERFACE_VERSION)"
    if [ -n "$ctrl_matches" ]; then
        printf '%s\n' "$ctrl_matches"
    elif printf '%s\n' "$STRINGS_CACHE" | grep -qF "STEAMCONTROLLER_INTERFACE_VERSION"; then
        echo "STEAMCONTROLLER_INTERFACE_VERSION"
    fi
} | awk 'NF && !seen[$0]++'
