// Function: je_game_004e26c0
// Address:  0x004e26c0 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:22.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e26c0
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for a 40-byte game-logic state record (CGameEntityState::CGameEntityState) in BioWare_GameLogic.cpp. Zero-initializes all ten 32-bit fields of the structure and returns this in EAX per the x86 MSVC __thiscall constructor ABI.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the 40-byte (0x28) CGameEntityState instance.
 *   - Offset +0x00 (m_nFlags): Primary state/header dword, cleared last.
 *   - Offsets +0x04 through +0x24 (m_nField04..m_nField24): Nine contiguous 32-bit state/pointer/counter fields cleared sequentially before m_nFlags.
 * 
 * Algorithm & Side Effects:
 * Moves this into EAX so ECX can be reused as a zero register (xor ecx, ecx), writes 0 to offsets +0x04 through +0x24 in ascending order, writes 0 to offset +0x00, and returns this in EAX. No external calls or heap allocations are performed.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) emits a leaf constructor with zero stack frame overhead: mov eax,ecx / xor ecx,ecx followed by ten direct 32-bit stores and ret. Storing +0x04..+0x24 before +0x00 reproduces the exact instruction stream and byte layout (34 bytes, 13 instructions).
 */

class CGameEntityState {
public:
    unsigned int m_nFlags;
    unsigned int m_nField04;
    unsigned int m_nField08;
    unsigned int m_nField0C;
    unsigned int m_nField10;
    unsigned int m_nField14;
    unsigned int m_nField18;
    unsigned int m_nField1C;
    unsigned int m_nField20;
    unsigned int m_nField24;

    CGameEntityState();
};

CGameEntityState::CGameEntityState() {
    m_nField04 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField14 = 0;
    m_nField18 = 0;
    m_nField1C = 0;
    m_nField20 = 0;
    m_nField24 = 0;
    m_nFlags = 0;
}
