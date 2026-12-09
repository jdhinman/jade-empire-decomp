// Function: je_crt_004ffa70
// Address:  0x004ffa70 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:46:36.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffa70
/*
 * Notes:
 * Role / Subsystem:
 * `CGuiPortraitSlot::SetPortraitTexture` updates the texture displayed on a GUI portrait/icon widget (`CGuiPortraitWidget`) from a by-value 16-byte `CExoResRef` and optionally records the assigned ResRef and validity flag on the slot controller. Called from `0x00500B70`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGuiPortraitSlot`.
 * - Stack arguments (`ret 0x1C`, 28 bytes total):
 *   - `bHasPortrait` (`+0x04`): non-zero to extract `resPortrait` into a C string; `0` to clear the widget texture to `""`.
 *   - `bSaveState` (`+0x08`): non-zero to persist `resPortrait` and `bHasPortrait` on `this`.
 *   - `resPortrait` (`+0x0C..+0x1B`, 16 bytes): by-value `CExoResRef`.
 *   - `nMode` (`+0x1C`): 1-byte selector; must equal `0xFF` or the call aborts returning `0`.
 * - Struct fields on `CGuiPortraitSlot`: `+0x14` (`CExoResRef m_resPortrait`), `+0x24` (`uint32_t m_bHasPortrait`), `+0x40` (`CGuiPortraitWidget* m_pWidget` with virtual `SetTextureName(const char*)` at vtable `+0x88`).
 * 
 * Algorithm & Edge Cases:
 * Returns `0` if `m_pWidget == NULL` or `nMode != 0xFF`. Otherwise extracts `resPortrait` via `CExoResRef::GetResRefStr` (`0x00654E70`) into a 17-byte stack buffer (or uses `""` when `!bHasPortrait`) and calls `m_pWidget->SetTextureName(...)`. If `bSaveState != 0`, assigns `m_resPortrait = resPortrait` via `CExoResRef::operator=` (`0x00655020`, returning a 16-byte `CExoResRef` by value) and updates `m_bHasPortrait = bHasPortrait`, then returns `1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /GS` allocates a `0x28`-byte frame holding the 16-byte hidden return temporary for `CExoResRef::operator=`, the 17-byte `szResName` buffer (padded to 20 bytes), and the 4-byte security cookie (`0x00769DF4` / `__security_check_cookie` at `0x006B2A40`), sharing the virtual call tail at `+0x88`, matching all 47 instructions cleanly.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];

    void GetResRefStr(char* szOut) const;
    CExoResRef operator=(const CExoResRef& rhs);
};

struct CGuiPortraitWidget {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5C();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6C();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7C();
    virtual void Pad80();
    virtual void Pad84();
    virtual void SetTextureName(const char* szTexture);
};

struct CGuiPortraitSlot {
    uint8_t m_pad00[0x14];
    CExoResRef m_resPortrait;
    uint32_t m_bHasPortrait;
    uint8_t m_pad28[0x18];
    CGuiPortraitWidget* m_pWidget;

    int32_t SetPortraitTexture(uint32_t bHasPortrait, int32_t bSaveState, CExoResRef resPortrait, uint8_t nMode);
};

int32_t CGuiPortraitSlot::SetPortraitTexture(uint32_t bHasPortrait, int32_t bSaveState, CExoResRef resPortrait, uint8_t nMode) {
    if (!m_pWidget || nMode != 0xFF) {
        return 0;
    }

    char szResName[17];
    if (bHasPortrait) {
        resPortrait.GetResRefStr(szResName);
        m_pWidget->SetTextureName(szResName);
    } else {
        m_pWidget->SetTextureName("");
    }

    if (bSaveState) {
        m_resPortrait = resPortrait;
        m_bHasPortrait = bHasPortrait;
    }

    return 1;
}
