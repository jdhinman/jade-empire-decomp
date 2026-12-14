// Function: je_crt_0051b540
// Address:  0x0051b540 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:46.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b540
/*
 * Notes:
 * CGuiControl::SetIdAndAddChild assigns a control identifier and registers a child pointer into the control's embedded child list. Using the __thiscall convention with two 32-bit stack parameters—nId at [esp+0x4] and pChild at [esp+0x8] (cleaned via ret 0x8)—it writes nId to m_nControlId at offset +0x04 and then passes &pChild (const reference) to CGuiChildList::AddChild on the embedded m_Children member at offset +0x0C.
 * 
 * The method performs no null checks on pChild and delegates all allocation and list management to AddChild.
 * 
 * Under MSVC 7.1 /O2, taking pChild by const reference in AddChild emits lea edx, [esp+0x8]; push edx; add ecx, 0xc; call AddChild; ret 0x8, matching all 7 instructions across 23 bytes.
 */

class CGuiChildList {
public:
    void AddChild(void* const& pChild);
};

class CGuiControl {
public:
    unsigned char m_pad00[0x4];
    int m_nControlId;
    unsigned char m_pad08[0x4];
    CGuiChildList m_Children;

    void SetIdAndAddChild(int nId, void* pChild);
};

void CGuiControl::SetIdAndAddChild(int nId, void* pChild) {
    m_nControlId = nId;
    m_Children.AddChild(pChild);
}
