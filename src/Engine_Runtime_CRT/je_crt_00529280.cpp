// Function: je_crt_00529280
// Address:  0x00529280 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:45:52.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529280
/*
 * Notes:
 * CGuiTextField::SetString (VA 0x00529280, 99 bytes, Engine_Runtime_CRT.cpp) updates the text string stored in a GUI text field control, invalidates its cached talk-table string reference, and propagates the new caption to its owning GUI text display.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CGuiTextField` deriving from `CExoString` (+0x00..+0x07), with `int m_nCachedStrRef` at +0x0C and `CGuiTextOwner* m_pOwner` at +0x34.
 * - `szText` (stack +0x04, `ret 0x4`): Null-terminated ASCII string assigned via `CExoString::Assign` (0x653700).
 * - `CGuiTextOwner`: `m_bFlagC` (+0x0C), `m_bFlag10` (+0x10), and `CGuiTextDisplay* m_pDisplay` (+0x58) with virtual `SetCaption` (+0x1C) and `RefreshLayout` (+0x50).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `CExoString::Assign(szText)` (0x653700) and resets `m_nCachedStrRef = -1`.
 * 2. If `m_pOwner != 0 && m_pOwner->m_pDisplay != 0`, passes `CStr()` (0x653f10) to `m_pOwner->m_pDisplay->SetCaption(...)` (vtable +0x1C).
 * 3. If `m_pOwner->m_pDisplay`, `m_pOwner->m_bFlag10`, and `m_pOwner->m_bFlagC` are all non-zero, invokes `m_pOwner->m_pDisplay->RefreshLayout(-1)` (vtable +0x50).
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 optimizes the final `RefreshLayout(-1)` virtual call into a tail-call (`mov DWORD PTR [esp+0x4], -1; jmp DWORD PTR [eax+0x50]`), reusing the incoming argument slot.
 */

#include "je_common.h"

class CExoStrBase {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    void Assign(const char* szText);
    const char* CStr();
};

class CGuiTextDisplay {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual void SetCaption(const char* szText);
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void RefreshLayout(int nParam);
};

class CGuiTextOwner {
public:
    unsigned char m_pad00[0x0C];
    int m_bFlagC;
    int m_bFlag10;
    unsigned char m_pad14[0x44];
    CGuiTextDisplay* m_pDisplay;
};

class CGuiTextField : public CExoStrBase {
public:
    unsigned char m_pad08[0x04];
    int m_nCachedStrRef;
    unsigned char m_pad10[0x24];
    CGuiTextOwner* m_pOwner;

    void SetString(const char* szText);
};

void CGuiTextField::SetString(const char* szText) {
    Assign(szText);
    m_nCachedStrRef = -1;
    if (m_pOwner && m_pOwner->m_pDisplay) {
        m_pOwner->m_pDisplay->SetCaption(CStr());
        if (m_pOwner->m_pDisplay && m_pOwner->m_bFlag10 && m_pOwner->m_bFlagC) {
            m_pOwner->m_pDisplay->RefreshLayout(-1);
        }
    }
}
