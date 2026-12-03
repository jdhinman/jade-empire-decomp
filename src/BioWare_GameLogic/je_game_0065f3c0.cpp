// Function: je_game_0065f3c0
// Address:  0x0065f3c0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:29.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f3c0
/*
 * Notes:
 * Simple 32-bit field getter in BioWare_GameLogic.cpp (VA 0x0065f3c0, 4 bytes). Uses MSVC .NET 2003 (cl.exe 13.10.3077) __thiscall calling convention with the object instance pointer passed in ECX and zero stack parameters, returning the 32-bit member stored at offset +0x24 in EAX via a single `mov eax, DWORD PTR [ecx+0x24]` followed by `ret`. Called from multiple BioWare game logic and UI subsystems (je_game_004b3610, je_crt_004bded0, je_ui_00527d20, je_game_006835d0). For modders hooking or inspecting this entity structure, offset +0x24 holds a 4-byte integer or pointer handle read without side effects or null checks.
 */

#include "je_common.h"

class GameEntity {
public:
    uint8_t m_pad00[0x24];
    uint32_t m_field24;

    uint32_t sub_0065f3c0() const;
};

uint32_t GameEntity::sub_0065f3c0() const {
    return m_field24;
}
