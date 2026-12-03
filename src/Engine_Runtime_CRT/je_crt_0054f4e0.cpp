// Function: je_crt_0054f4e0
// Address:  0x0054f4e0 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:19:24.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f4e0
/*
 * Notes:
 * ### Overview
 * `sub_0054f4e0` (`CDerivedPanel::CDerivedPanel`) constructs a two-widget UI panel derived from `CBasePanel` (invoked by panel manager `sub_005653b0`), binds its two embedded `0x1F0`-byte controls from its GUI layout resource, and selects one of two TLK StrRefs (`114868` / `0x1C0B4` or `117002` / `0x1C90A`) for the first widget's text subobject at offset `+0x28C`.
 * 
 * ### Construction Sequence
 * 1. Constructs `CBasePanel(pHost)` (`sub_0051d150`, EH `trylevel 0`) and two `0x1F0`-byte widgets `m_w0D4` (`+0xD4`, `trylevel 1`) and `m_w2C4` (`+0x2C4`, `trylevel 2`) via `sub_00513d20`.
 * 2. Loads the GUI definition via `LoadGui` (`sub_0051b970`) using a 16-byte `CResRefEx` (`sub_00656c00`).
 * 3. Registers `m_w0D4` and `m_w2C4` via `RegisterControl` (`sub_0051d3d0`) with block-scoped `CString0C` control names (`trylevels 3` and `4`), then calls `FinalizeLayout()` (`sub_0051d390`).
 * 4. Sets the TLK StrRef on `m_w0D4`'s text component (`+0x28C`, `sub_005292f0`) to `0x1C90A` (`117002`) if `g_bFlag` is non-zero, or `0x1C0B4` (`114868`) otherwise.
 * 
 * ### Modding Notes
 * - The two StrRefs (`114868` and `117002` in `dialog.tlk`) correspond to alternate platform/mode labels (such as keyboard vs. controller or PC vs. Xbox prompt text) toggled by `g_bFlag`.
 */

#include "je_common.h"

extern int32_t g_bFlag;

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C(const char* s);
    ~CString0C();
};

struct CResRefEx {
    int32_t m_data[4];
    CResRefEx(const char* s);
};

struct CTextSub {
    void SetStrRef(int32_t nStrRef);
};

struct CWidget1F0 {
    uint8_t m_pad00[0x1b8];
    CTextSub m_sub1B8;
    uint8_t m_pad1B9[0x37];

    CWidget1F0();
    ~CWidget1F0();
};

class CBasePanel {
public:
    uint8_t m_pad04[0xd0];

    CBasePanel(void* pHost);
    virtual ~CBasePanel();
    void LoadGui(const CResRefEx& rResRef);
    void RegisterControl(CWidget1F0* pCtrl, const CString0C& rName, int32_t nFlag);
    void FinalizeLayout();
};

class CDerivedPanel : public CBasePanel {
public:
    CWidget1F0 m_w0D4;
    CWidget1F0 m_w2C4;

    CDerivedPanel(void* pHost);
};

CDerivedPanel::CDerivedPanel(void* pHost) : CBasePanel(pHost) {
    {
        CResRefEx res("panel");
        LoadGui(res);
    }
    {
        CString0C s1("ctrl1");
        RegisterControl(&m_w0D4, s1, 1);
    }
    {
        CString0C s2("ctrl2");
        RegisterControl(&m_w2C4, s2, 1);
    }
    FinalizeLayout();
    int32_t nStrRef;
    if (g_bFlag) {
        nStrRef = 0x1c90a;
    } else {
        nStrRef = 0x1c0b4;
    }
    m_w0D4.m_sub1B8.SetStrRef(nStrRef);
}
