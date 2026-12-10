// Function: je_crt_0051cad0
// Address:  0x0051cad0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:46:43.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cad0
/*
 * Notes:
 * CGuiPanel::ResolveControlNavigationLinks (VA 0x0051cad0, Engine_Runtime_CRT.cpp) links gamepad/keyboard 4-way directional navigation targets between controls in a GUI panel by converting integer control indices into CGuiControl* pointers.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiPanel instance (no stack arguments).
 * - +0x30 (CGuiControlList m_aControls): int32_t m_nCount (+0x0), int32_t m_nCapacity (+0x4), CGuiControl** m_ppData (+0x8).
 * - CGuiControl vtable +0x3C: GetNavLinks() returning CGuiNavLinks*.
 * - CGuiNavLinks: GetTargetIndex(int32_t nDirection) at 0x0051e860, SetTargetControl(int32_t nDirection, CGuiControl* pTarget) at 0x0051e840.
 * 
 * Algorithm & Side Effects:
 * 1. Caches nCount = m_aControls.m_nCount and iterates i from 0 to nCount - 1.
 * 2. For each non-null m_aControls[i] (using bounds-checked operator[] asserting at "../commoninclude\\exobase.h" line 0x72B), calls GetNavLinks() via vtable +0x3C.
 * 3. If pNav is non-null, loops nDir from 0 to 3, queries nTargetIdx = pNav->GetTargetIndex(nDir), and binds either m_aControls[nTargetIdx] (when 0 <= nTargetIdx < nCount) or null via pNav->SetTargetControl(nDir, ...).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /G7) spills nCount and outer index i into the 8-byte stack frame (sub esp, 0x8), eliminates the redundant nTargetIdx < 0 check inside the inner operator[] call, and tail-merges both branches of SetTargetControl into a single call site (83/83 exact match).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CGuiControl;

class CGuiNavLinks {
public:
    int32_t GetTargetIndex(int32_t nDirection);
    void SetTargetControl(int32_t nDirection, CGuiControl* pTarget);
};

class CGuiControl {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual CGuiNavLinks* GetNavLinks();
};

struct CGuiControlList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    CGuiControl** m_ppData;

    CGuiControl* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_ppData[nIndex];
    }
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x30];
    CGuiControlList m_aControls;

    void ResolveControlNavigationLinks();
};

void CGuiPanel::ResolveControlNavigationLinks() {
    int32_t nCount = m_aControls.m_nCount;
    for (int32_t i = 0; i < nCount; ++i) {
        if (m_aControls[i]) {
            CGuiNavLinks* pNav = m_aControls[i]->GetNavLinks();
            if (pNav) {
                for (int32_t nDir = 0; nDir < 4; ++nDir) {
                    int32_t nTargetIdx = pNav->GetTargetIndex(nDir);
                    if (nTargetIdx >= 0 && nTargetIdx < nCount) {
                        pNav->SetTargetControl(nDir, m_aControls[nTargetIdx]);
                    } else {
                        pNav->SetTargetControl(nDir, 0);
                    }
                }
            }
        }
    }
}
