//This file will contain all offsets needed for reading memory
#pragma once

#include <cstddef>
#include <cstdint>

namespace client_dll {
    //Game
    constexpr std::ptrdiff_t dwEntityList = 0x27145B0;
    constexpr std::ptrdiff_t dwLocalPlayerController = 0x2536300;
    constexpr std::ptrdiff_t dwLocalPlayerPawn = 0x255EAB8;
    //Players
    constexpr std::ptrdiff_t m_hPlayerPawn = 0x92C;
    constexpr std::ptrdiff_t m_sSanitizedPlayerName = 0x878;
    constexpr std::ptrdiff_t m_iTeamNum = 0x3E7;
    constexpr std::ptrdiff_t m_iHealth = 0x34C;
    constexpr std::ptrdiff_t m_vOldOrigin = 0x14A4;
    constexpr std::ptrdiff_t m_iCompTeammateColor = 0x858;
    constexpr std::ptrdiff_t m_angEyeAngles = 0x3630;
    //Weapons
    constexpr std::ptrdiff_t m_pWeaponServices = 0x12F0;
    constexpr std::ptrdiff_t m_hMyWeapons = 0x48;
    constexpr std::ptrdiff_t m_hActiveWeapon = 0x60;

    constexpr std::ptrdiff_t m_AttributeManager = 0x1290;
    constexpr std::ptrdiff_t m_Item = 0x50;
    constexpr std::ptrdiff_t m_iItemDefinitionIndex = 0x1BA;
}

namespace matchmaking_dll {
    constexpr std::ptrdiff_t dwGameTypes = 0x1AEFC0;
    constexpr std::ptrdiff_t dwGameTypes_mapName = 0x120;
}