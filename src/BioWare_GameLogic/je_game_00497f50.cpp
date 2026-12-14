// Function: je_game_00497f50
// Address:  0x00497f50 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:45.376Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497f50
/*
 * Notes:
 * Subsystem & Role:
 * NWScript global state entry constructor CScriptGlobalState::CScriptGlobalState in BioWare_GameLogic.cpp (invoked during startup by dynamic initializer 0x006DF730 for global 0x0076C994). Constructs the embedded 12-byte CExoString at offset +0x00, initializes m_nObjectId (+0x0C) to -1 (OBJECT_INVALID), and sets m_bActive (+0x10) to 1.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CScriptGlobalState* being constructed:
 *   - +0x00..+0x0B: CExoString12 m_sName (default-constructed via 0x00653480).
 *   - +0x0C: int m_nObjectId initialized to -1 (0xFFFFFFFF).
 *   - +0x10: int m_bActive initialized to 1.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and calls CExoString12::CExoString12() on this.
 * 2. Writes -1 to [esi+0x0C] and 1 to [esi+0x10], restores ESI, and returns this in EAX.
 * 
 * Compiler Codegen Notes:
 * Matches all 8 instructions of the MSVC 7.1 /O2 constructor with zero stack delta.
 */

class CExoString12 {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
    CExoString12();
};

class CScriptGlobalState {
public:
    CExoString12 m_sName;
    int m_nObjectId;
    int m_bActive;

    CScriptGlobalState();
};

CScriptGlobalState::CScriptGlobalState() {
    m_nObjectId = -1;
    m_bActive = 1;
}
