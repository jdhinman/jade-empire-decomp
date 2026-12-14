// Function: je_game_004092e0
// Address:  0x004092e0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:51:04.461Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004092e0
/*
 * Notes:
 * Optimistically enables an active state flag on the BioWare client application object (CClientExoAppInternal::ActivateSubSystem), invokes activation on its owned subsystem pointer, and reverts the flag to 0 if activation fails.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI): pointer to the application/controller instance.
 * - Offset +0x30 (m_bActive): 32-bit boolean state flag set to 1 before the call and cleared to 0 on failure.
 * - Offset +0xC0 (m_pSubSystem): non-null pointer to the managed subsystem whose Activate() method returns a non-zero status on success or 0 on failure.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this to ESI, loads m_pSubSystem (+0xC0) into ECX, sets m_bActive (+0x30) to 1, and invokes m_pSubSystem->Activate().
 * - Tests the return value in EAX (test eax, eax; jne); if 0, writes EAX (0) back into m_bActive (+0x30), saving an immediate operand byte compared to mov [esi+0x30], 0.
 * - Restores ESI and returns. Setting m_bActive before the call ensures re-entrant callbacks inside Activate() observe the active state.
 */

class CClientSubSystem {
public:
    int Activate();
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x30];
    int m_bActive;
    unsigned char m_pad34[0x8C];
    CClientSubSystem* m_pSubSystem;

    void ActivateSubSystem();
};

void CClientExoAppInternal::ActivateSubSystem()
{
    m_bActive = 1;
    if (!m_pSubSystem->Activate())
    {
        m_bActive = 0;
    }
}
