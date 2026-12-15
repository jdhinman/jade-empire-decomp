// Function: je_crt_0054d380
// Address:  0x0054d380 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:21:17.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d380
/*
 * Notes:
 * UpdateItemPriceLabel (0x0054d380, Engine_Runtime_CRT.cpp) is an internal static UI helper (sibling of `UpdateItemCountLabel` at `0x0054d2b0`) that formats an unsigned currency/quantity value with a localized TLK suffix (`"%u%s"`) and writes it to a `CGuiItemSlot`'s embedded text label.
 * 
 * ABI & Struct Layout:
 * - Internal `static` function compiled under MSVC 7.1 `/O2` with automatic custom-register ABI (`ret`, caller cleans 1 stack arg):
 *   - `ESI`: `CGuiItemSlot* pSlot` (embedded `CGuiText m_label` at `+0x28C`).
 *   - Stack `[esp+0x4c]`: `unsigned int nAmount` formatted as `%u`.
 * - Global `g_pClientExoApp` (`0x76ea40`) is checked for non-null `m_pInventory` at `+0x5E4`.
 * - Global `g_pExoBase` (`0x76c588`) holds `CTlkTable* m_pTlkTable` at `+0x10`.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null `pSlot`, `g_pClientExoApp`, `g_pClientExoApp->m_pInventory`, `g_pExoBase`, and `g_pExoBase->m_pTlkTable`.
 * 2. Fetches the localized unit/currency suffix via `pTlk->GetSimpleString(0x1fe8b, 1, 0)` (`0x65b310`, returning a 12-byte `CExoString` by value).
 * 3. Formats `"%u%s"` into a 32-byte stack buffer using `sprintf(sBuf, "%u%s", nAmount, sSuffix.CStr())` and assigns it via `pSlot->m_label.SetText(sBuf)` (`0x529280`).
 * 4. Destroys the temporary `CExoString` and `sSuffix` in reverse order and validates the `/GS` security cookie.
 * 
 * Compiler Notes:
 * Defining `UpdateItemPriceLabel` as `static __declspec(noinline)` with a same-TU caller causes MSVC 7.1 `/O2 /GS /EHsc` to assign `pSlot` to `ESI`, emit a 2-state SEH unwind table (`0x6d12c0`) with a `0x3c`-byte local frame, and match all 59 instructions byte-for-byte.
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* sSource);
    ~CExoString();

    const char* CStr() const;
};

struct CGuiText {
    void SetText(const CExoString& sText);
};

struct CGuiItemSlot {
    unsigned char m_pad00[0x28C];
    CGuiText m_label;
};

struct CInventory {
    int m_dummy;
};

struct CClientExoApp {
    unsigned char m_pad00[0x5E4];
    CInventory* m_pInventory;
};

struct CTlkTable {
    CExoString GetSimpleString(unsigned int nStrRef, int bFlag1, int bFlag2);
};

struct CExoBase {
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;

static __declspec(noinline) void UpdateItemPriceLabel(CGuiItemSlot* pSlot, unsigned int nAmount) {
    if (pSlot && g_pClientExoApp && g_pClientExoApp->m_pInventory && g_pExoBase && g_pExoBase->m_pTlkTable) {
        CTlkTable* pTlk = g_pExoBase->m_pTlkTable;
        CExoString sSuffix = pTlk->GetSimpleString(0x1fe8b, 1, 0);
        char sBuf[32];
        sprintf(sBuf, "%u%s", nAmount, sSuffix.CStr());
        pSlot->m_label.SetText(sBuf);
    }
}

void RefreshItemPrice(CGuiItemSlot* pSlot, unsigned int nAmount) {
    UpdateItemPriceLabel(pSlot, nAmount);
}
