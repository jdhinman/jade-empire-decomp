// Function: je_crt_00479ad0
// Address:  0x00479ad0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:40.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479ad0
/*
 * Notes:
 * Subsystem & Role:
 * Entity ownership setter CScriptTrigger::SetOwner. Notifies the trigger of the ownership transition by calling OnOwnerChanged(m_pOwner, pNewOwner) (0x004DA390) before updating m_pOwner at offset +0x08 to pNewOwner.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CScriptTrigger* with void* m_pOwner at +0x08.
 * - pNewOwner ([esp+0x0C] after saves): void* new owner pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and pNewOwner in EDI.
 * 2. Reads the current m_pOwner (+0x08) and calls OnOwnerChanged(m_pOwner, pNewOwner).
 * 3. Stores pNewOwner into m_pOwner (+0x08) and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 12 instructions of the MSVC 7.1 /O2 __thiscall setter with ESI/EDI register allocation and zero stack delta.
 */

class CScriptTrigger {
public:
    unsigned char m_pad00[0x8];
    void* m_pOwner;

    void OnOwnerChanged(void* pOldOwner, void* pNewOwner);
    void SetOwner(void* pNewOwner);
};

void CScriptTrigger::SetOwner(void* pNewOwner) {
    OnOwnerChanged(m_pOwner, pNewOwner);
    m_pOwner = pNewOwner;
}
