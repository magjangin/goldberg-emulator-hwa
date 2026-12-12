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

#ifndef STEAM_TIMELINE_INCLUDE
#define STEAM_TIMELINE_INCLUDE

#include "base.h"

#if defined( VALVE_CALLBACK_PACK_SMALL )
#pragma pack( push, 4 )
#elif defined( VALVE_CALLBACK_PACK_LARGE )
#pragma pack( push, 8 )
#else
#pragma pack( push, 8 )
#endif

enum ETimelineGameMode
{
    k_ETimelineGameMode_Invalid = 0,
    k_ETimelineGameMode_Playing = 1,
    k_ETimelineGameMode_Staging = 2,
    k_ETimelineGameMode_Menus = 3,
    k_ETimelineGameMode_LoadingScreen = 4,
    k_ETimelineGameMode_Max,
};

enum ETimelineEventClipPriority
{
    k_ETimelineEventClipPriority_Invalid = 0,
    k_ETimelineEventClipPriority_None = 1,
    k_ETimelineEventClipPriority_Standard = 2,
    k_ETimelineEventClipPriority_Featured = 3,
};

const uint32 k_unMaxTimelinePriority = 1000;
const uint32 k_unTimelinePriority_KeepCurrentValue = 1000000;
const float k_flMaxTimelineEventDuration = 600.f;
const uint32 k_cchMaxPhaseIDLength = 64;

typedef uint64 TimelineEventHandle_t;

// Steamworks SDK 1.60 (STEAMTIMELINE_INTERFACE_V001)
class ISteamTimeline001
{
public:
    virtual void SetTimelineStateDescription( const char *pchDescription, float flTimeDelta ) = 0;
    virtual void ClearTimelineStateDescription( float flTimeDelta ) = 0;
    virtual void AddTimelineEvent( const char *pchIcon, const char *pchTitle, const char *pchDescription, uint32 unPriority, float flStartOffsetSeconds, float flDurationSeconds, ETimelineEventClipPriority ePossibleClip ) = 0;
    virtual void SetTimelineGameMode( ETimelineGameMode eMode ) = 0;
};

// Steamworks SDK 1.61+ (STEAMTIMELINE_INTERFACE_V002..V004)
class ISteamTimeline
{
public:
    virtual void SetTimelineTooltip( const char *pchDescription, float flTimeDelta ) = 0;
    virtual void ClearTimelineTooltip( float flTimeDelta ) = 0;
    virtual void SetTimelineGameMode( ETimelineGameMode eMode ) = 0;

    virtual TimelineEventHandle_t AddInstantaneousTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unIconPriority, float flStartOffsetSeconds = 0.f, ETimelineEventClipPriority ePossibleClip = k_ETimelineEventClipPriority_None ) = 0;
    virtual TimelineEventHandle_t AddRangeTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unIconPriority, float flStartOffsetSeconds = 0.f, float flDuration = 0.f, ETimelineEventClipPriority ePossibleClip = k_ETimelineEventClipPriority_None ) = 0;
    virtual TimelineEventHandle_t StartRangeTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unPriority, float flStartOffsetSeconds, ETimelineEventClipPriority ePossibleClip ) = 0;
    virtual void UpdateRangeTimelineEvent( TimelineEventHandle_t ulEvent, const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unPriority, ETimelineEventClipPriority ePossibleClip ) = 0;
    virtual void EndRangeTimelineEvent( TimelineEventHandle_t ulEvent, float flEndOffsetSeconds ) = 0;
    virtual void RemoveTimelineEvent( TimelineEventHandle_t ulEvent ) = 0;
    virtual SteamAPICall_t DoesEventRecordingExist( TimelineEventHandle_t ulEvent ) = 0;

    virtual void StartGamePhase() = 0;
    virtual void EndGamePhase() = 0;
    virtual void SetGamePhaseID( const char *pchPhaseID ) = 0;
    virtual SteamAPICall_t DoesGamePhaseRecordingExist( const char *pchPhaseID ) = 0;
    virtual void AddGamePhaseTag( const char *pchTagName, const char *pchTagIcon, const char *pchTagGroup, uint32 unPriority ) = 0;
    virtual void SetGamePhaseAttribute( const char *pchAttributeGroup, const char *pchAttributeValue, uint32 unPriority ) = 0;

    virtual void OpenOverlayToGamePhase( const char *pchPhaseID ) = 0;
    virtual void OpenOverlayToTimelineEvent( const TimelineEventHandle_t ulEvent ) = 0;
};

#define STEAMTIMELINE_INTERFACE_VERSION "STEAMTIMELINE_INTERFACE_V004"

enum { k_iSteamTimelineCallbacks_Base = 6000 };

struct SteamTimelineGamePhaseRecordingExists_t
{
    enum { k_iCallback = k_iSteamTimelineCallbacks_Base + 1 };
    char m_rgchPhaseID[ k_cchMaxPhaseIDLength ];
    uint64 m_ulRecordingMS;
    uint64 m_ulLongestClipMS;
    uint32 m_unClipCount;
    uint32 m_unScreenshotCount;
};

struct SteamTimelineEventRecordingExists_t
{
    enum { k_iCallback = k_iSteamTimelineCallbacks_Base + 2 };
    uint64 m_ulEventID;
    bool m_bRecordingExists;
};

#pragma pack( pop )

class Steam_Timeline :
public ISteamTimeline001,
public ISteamTimeline
{
    class SteamCallResults *callback_results;
    std::atomic<uint64> next_event_handle{1};

public:
    Steam_Timeline(class SteamCallResults *callback_results)
        : callback_results(callback_results)
    {
    }

    // V001 methods
    void SetTimelineStateDescription( const char *pchDescription, float flTimeDelta ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void ClearTimelineStateDescription( float flTimeDelta ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void AddTimelineEvent( const char *pchIcon, const char *pchTitle, const char *pchDescription, uint32 unPriority, float flStartOffsetSeconds, float flDurationSeconds, ETimelineEventClipPriority ePossibleClip ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    // Shared V001 & V004 method
    void SetTimelineGameMode( ETimelineGameMode eMode ) override
    {
        PRINT_DEBUG("%s %d\n", __FUNCTION__, (int)eMode);
    }

    // V002..V004 methods
    void SetTimelineTooltip( const char *pchDescription, float flTimeDelta ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void ClearTimelineTooltip( float flTimeDelta ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    TimelineEventHandle_t AddInstantaneousTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unIconPriority, float flStartOffsetSeconds = 0.f, ETimelineEventClipPriority ePossibleClip = k_ETimelineEventClipPriority_None ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
        return next_event_handle++;
    }

    TimelineEventHandle_t AddRangeTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unIconPriority, float flStartOffsetSeconds = 0.f, float flDuration = 0.f, ETimelineEventClipPriority ePossibleClip = k_ETimelineEventClipPriority_None ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
        return next_event_handle++;
    }

    TimelineEventHandle_t StartRangeTimelineEvent( const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unPriority, float flStartOffsetSeconds, ETimelineEventClipPriority ePossibleClip ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
        return next_event_handle++;
    }

    void UpdateRangeTimelineEvent( TimelineEventHandle_t ulEvent, const char *pchTitle, const char *pchDescription, const char *pchIcon, uint32 unPriority, ETimelineEventClipPriority ePossibleClip ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void EndRangeTimelineEvent( TimelineEventHandle_t ulEvent, float flEndOffsetSeconds ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void RemoveTimelineEvent( TimelineEventHandle_t ulEvent ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    SteamAPICall_t DoesEventRecordingExist( TimelineEventHandle_t ulEvent ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
        std::lock_guard<std::recursive_mutex> lock(global_mutex);
        SteamTimelineEventRecordingExists_t data = {};
        data.m_ulEventID = ulEvent;
        data.m_bRecordingExists = false;
        return callback_results->addCallResult(data.k_iCallback, &data, sizeof(data));
    }

    void StartGamePhase() override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void EndGamePhase() override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void SetGamePhaseID( const char *pchPhaseID ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    SteamAPICall_t DoesGamePhaseRecordingExist( const char *pchPhaseID ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
        std::lock_guard<std::recursive_mutex> lock(global_mutex);
        SteamTimelineGamePhaseRecordingExists_t data = {};
        if (pchPhaseID) {
            strncpy(data.m_rgchPhaseID, pchPhaseID, sizeof(data.m_rgchPhaseID) - 1);
            data.m_rgchPhaseID[sizeof(data.m_rgchPhaseID) - 1] = '\0';
        }
        return callback_results->addCallResult(data.k_iCallback, &data, sizeof(data));
    }

    void AddGamePhaseTag( const char *pchTagName, const char *pchTagIcon, const char *pchTagGroup, uint32 unPriority ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void SetGamePhaseAttribute( const char *pchAttributeGroup, const char *pchAttributeValue, uint32 unPriority ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void OpenOverlayToGamePhase( const char *pchPhaseID ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }

    void OpenOverlayToTimelineEvent( const TimelineEventHandle_t ulEvent ) override
    {
        PRINT_DEBUG("%s\n", __FUNCTION__);
    }
};

#endif // STEAM_TIMELINE_INCLUDE
