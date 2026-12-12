$fi = $args[0]

if (-not $fi) {
  $fi = "steam_api.dll"

  if (-not (Test-Path $fi)) {
    $fi = "steam_api64.dll"
  }

  if (-not (Test-Path $fi)) {
    Write-Output "Failed to find steam_api or steam_api64"
    return 1
  }
} else {
  if (-not (Test-Path $fi)) {
    Write-Output "Failed to find $fi"
    return 1
  }
}

# Read DLL once as single-byte latin1 string to avoid 25+ repeated disk scans
$resolvedPath = (Resolve-Path $fi).Path
$bytes = [System.IO.File]::ReadAllBytes($resolvedPath)
$content = [System.Text.Encoding]::GetEncoding(28591).GetString($bytes)

$prefixes = @(
  "SteamClient",
  "SteamGameServer",
  "SteamGameServerStats",
  "SteamUser",
  "SteamFriends",
  "SteamUtils",
  "SteamMatchMaking",
  "SteamMatchMakingServers",
  "STEAMUSERSTATS_INTERFACE_VERSION",
  "STEAMAPPS_INTERFACE_VERSION",
  "SteamNetworking",
  "SteamNetworkingSocketsSerialized",
  "SteamNetworkingSockets",
  "SteamNetworkingUtils",
  "SteamNetworkingMessages",
  "SteamGameCoordinator",
  "STEAMREMOTESTORAGE_INTERFACE_VERSION",
  "STEAMSCREENSHOTS_INTERFACE_VERSION",
  "STEAMHTTP_INTERFACE_VERSION",
  "STEAMUNIFIEDMESSAGES_INTERFACE_VERSION",
  "STEAMUGC_INTERFACE_VERSION",
  "STEAMAPPLIST_INTERFACE_VERSION",
  "STEAMMUSIC_INTERFACE_VERSION",
  "STEAMMUSICREMOTE_INTERFACE_VERSION",
  "STEAMHTMLSURFACE_INTERFACE_VERSION_",
  "STEAMINVENTORY_INTERFACE_V",
  "SteamController",
  "SteamInput",
  "SteamParties",
  "SteamMatchGameSearch",
  "STEAMREMOTEPLAY_INTERFACE_VERSION",
  "STEAMPARENTALSETTINGS_INTERFACE_VERSION",
  "SteamMasterServerUpdater",
  "STEAMTV_INTERFACE_V",
  "STEAMVIDEO_INTERFACE_V",
  "STEAMTIMELINE_INTERFACE_V"
)

$found = New-Object System.Collections.Generic.List[string]
$seen = New-Object System.Collections.Generic.HashSet[string]

foreach ($prefix in $prefixes) {
  $matches = [regex]::Matches($content, [regex]::Escape($prefix) + "[0-9]{3}")
  foreach ($m in $matches) {
    if ($seen.Add($m.Value)) {
      $found.Add($m.Value)
    }
  }
}

$ctrlMatches = [regex]::Matches($content, "STEAMCONTROLLER_INTERFACE_VERSION[0-9]{3}")
if ($ctrlMatches.Count -gt 0) {
  foreach ($m in $ctrlMatches) {
    if ($seen.Add($m.Value)) {
      $found.Add($m.Value)
    }
  }
} elseif ($content.Contains("STEAMCONTROLLER_INTERFACE_VERSION")) {
  if ($seen.Add("STEAMCONTROLLER_INTERFACE_VERSION")) {
    $found.Add("STEAMCONTROLLER_INTERFACE_VERSION")
  }
}

$found | Out-File -Encoding ASCII -FilePath steam_interfaces.txt
