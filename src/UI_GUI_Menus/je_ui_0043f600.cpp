// Function: je_ui_0043f600
// Address:  0x0043f600 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:49.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f600
/*
 * Notes:
 * Subsystem & Role:
 * UI object-ID forwarding method CUIObjectProxy::ForwardObjectId in UI_GUI_Menus.cpp. Copies a 4-byte CObjectId wrapper (whose copy constructor includes a self-assignment guard if (this != &rhs)) onto the stack and invokes m_pTarget->OnObjectId(oid) (0x00445200) through the target pointer at offset +0x10.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIObjectProxy* with CUIObjectTarget* m_pTarget at +0x10.
 * - oid ([esp+0x08] after push ecx): const CObjectId& reference copied by value into the call argument slot.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 4 bytes for the by-value CObjectId parameter via push ecx.
 * 2. Executes the inlined CObjectId copy constructor with self-check (cmp eax, edx; je) and copies m_id.
 * 3. Loads m_pTarget (+0x10) into ECX, calls OnObjectId(oid), and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Defining CObjectId's copy constructor with if (this != &rhs) m_id = rhs.m_id; reproduces the exact 10-instruction stack-slot copy and self-check cleanly.
 */

struct CObjectId {
    uint32_t m_id;
    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
};

class CUIObjectTarget {
public:
    void OnObjectId(CObjectId oid);
};

class CUIObjectProxy {
public:
    unsigned char m_pad00[0x10];
    CUIObjectTarget* m_pTarget;

    void ForwardObjectId(CObjectId oid);
};

void CUIObjectProxy::ForwardObjectId(CObjectId oid) {
    m_pTarget->OnObjectId(oid);
}
