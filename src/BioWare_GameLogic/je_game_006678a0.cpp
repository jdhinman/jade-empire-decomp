// Function: je_game_006678a0
// Address:  0x006678a0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:52:28.963Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006678a0
/*
 * Notes:
 * CGameController::Reset (VA 0x006678a0, 55 bytes) reinitializes a single 0x33a8-byte controller state slot within the BioWare Aurora DirectInput controller manager. The input manager owns an inline array of four CGameController slots beginning at manager offset +0x4d0 (spanning 0xcea0 bytes) alongside DirectInput device interfaces at +0x4c4 and +0x4c8, and invokes Reset during both manager construction and teardown whenever a controller slot is active (indicated by the connected flag at slot offset +0x32f8).
 * 
 * Calling convention and layout: __thiscall with this in ECX and no stack arguments. The function clears the entire 0x33a8-byte object to zero via memset, then initializes four consecutive float threshold fields at offsets +0x3340, +0x3344, +0x3348, and +0x334c (analog stick deadzone thresholds for left/right X and Y axes) to 0.6f (IEEE-754 0x3f19999a), and explicitly writes 0 to the 32-bit device state field at offset +0x32fc. Clearing the struct also resets m_bConnected (+0x32f8) to 0, marking the slot disconnected; the caller is responsible for updating the manager's active controller count and connected bitmask.
 * 
 * Compiler codegen: under MSVC 7.1 /O2 /Oi, memset(this, 0, 0x33a8) lowers directly to an inline rep stosd of 0xcea dwords using EDI (preserving only EDI on the stack and saving this in EDX). The compiler materializes 0x3f19999a once in EAX and stores it to all four float offsets, and emits the trailing immediate zero store to [edx+0x32fc] because the intrinsic memset is opaque to redundant-store elimination.
 */

#include <string.h>

class CGameController {
public:
    unsigned char m_pad0000[0x32f8];
    int m_bConnected;                // +0x32f8
    int m_nDeviceState;              // +0x32fc
    unsigned char m_pad3300[0x40];
    float m_fLeftStickDeadZoneX;     // +0x3340
    float m_fLeftStickDeadZoneY;     // +0x3344
    float m_fRightStickDeadZoneX;    // +0x3348
    float m_fRightStickDeadZoneY;    // +0x334c
    unsigned char m_pad3350[0x58];   // total size 0x33a8

    void Reset();
};

void CGameController::Reset() {
    memset(this, 0, sizeof(CGameController));
    m_fLeftStickDeadZoneX = 0.6f;
    m_fLeftStickDeadZoneY = 0.6f;
    m_fRightStickDeadZoneX = 0.6f;
    m_fRightStickDeadZoneY = 0.6f;
    m_nDeviceState = 0;
}
