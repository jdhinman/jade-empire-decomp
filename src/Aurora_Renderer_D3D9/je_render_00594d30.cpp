// Function: je_render_00594d30
// Address:  0x00594d30 (571 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:15:30.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594d30
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp InputConfig::sub_00594d30 (VA 0x00594D30, 571 bytes, __thiscall with this in ECX and 0 stack arguments). Persists user input/control bindings and integer option values to configuration storage by resolving TLK strings and then invoking a commit/flush member method on this. Struct layout: InputConfig holds 36 contiguous 12-byte KeyBinding records at +0x000..+0x1AF (m_nAction at +0x00, m_nPrimary key index at +0x04, m_nSecondary key index at +0x08), immediately followed by an array of 32-bit integer options starting at +0x1B0. ResManager (g_pResMgr) stores TlkTable* at +0x10; TlkTable clears byte flag +0x0C to 0 inside its inline GetString wrapper before calling FetchRaw (je_res_0065a180, __thiscall, 4 stack args). Each local TlkString is 16 bytes with a char[16] buffer, which activates MSVC .NET 2003 /GS stack cookie checks (je_crt_006b2a40) alongside /EHsc fs:0x0 unwinding (0x5C-byte local frame: 5 TlkString slots at esp+0x18..0x58, spilled this at esp+0x10, spilled g_aSecondaryDescs-this base difference at esp+0x14, and cookie). The inline GetTlkTable() accessor reproduces the exact EAX/ECX register scheduling and loop-head alignment (lea ecx,[ecx+0x0]), while the compile-time folded bLoad branch before each key pair reproduces the exact EH state numbering (2,3 / 6,7 / 8) and Loop 1 strength reduction (edi=g_aPrimaryDescs, esi=this+8). Edge cases: Loop 1 performs no bounds check on m_nPrimary/m_nSecondary when indexing g_aKeyStrRefs; Loop 1 calls WriteIniString (je_render_00597e00) with g_pszKeySection and FetchRaw flags (1,1), while Loop 2 calls WriteIniInt (je_render_00597ef0) with immediate g_szOptSection and flags (0,1). Modders adding keybindings beyond 36 entries must adjust both the +0x1B0 options offset and the descriptor array bounds.
 */

#include "je_common.h"

struct TlkString {
    char m_buf[16];
    TlkString();
    ~TlkString();
    const char *CStr();
};

struct TlkTable {
    uint8_t pad00[0x0c];
    uint8_t m_bFlag;
    uint8_t pad0d[3];
    void FetchRaw(uint32_t strRef, TlkString *out, int bArg1, int bArg2);
    void GetString(uint32_t strRef, TlkString *out, int bArg1, int bArg2) {
        m_bFlag = 0;
        FetchRaw(strRef, out, bArg1, bArg2);
    }
};

struct ResManager {
    uint8_t pad00[0x10];
    TlkTable *m_pTlkTable;
};

struct KeyBinding {
    uint32_t m_nAction;
    int32_t m_nPrimary;
    int32_t m_nSecondary;
};

struct KeyDesc {
    uint32_t m_nStrRef;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
};

struct KeyDesc2 {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    uint32_t m_nStrRef;
};

struct OptionDesc {
    uint32_t m_nStrRef;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    uint32_t m_nPad0C;
};

extern ResManager *g_pResMgr;
extern uint32_t g_aKeyStrRefs[];
extern KeyDesc g_aPrimaryDescs[36];
extern KeyDesc2 g_aSecondaryDescs[36];
extern OptionDesc g_aOptionDescs[8];
extern const char *g_pszKeySection;
extern const char g_szOptSection[];

extern "C" void WriteIniString(const char *section, const char *key, const char *val, int flag);
extern "C" void WriteIniInt(const char *section, const char *key, int val, int flag);

static inline TlkTable *GetTlkTable() {
    return g_pResMgr->m_pTlkTable;
}

struct InputConfig {
    KeyBinding m_aBindings[36];
    int32_t m_aOptions[8];

    void Commit();
    void sub_00594d30();
};

void InputConfig::sub_00594d30() {
    bool bLoad = false;
    for (int i = 0; i < 36; ++i) {
        if (bLoad) {
            TlkString d1;
            TlkString d2;
            d1.CStr();
        } else {
            TlkString valStr;
            GetTlkTable()->GetString(g_aKeyStrRefs[m_aBindings[i].m_nPrimary], &valStr, 1, 1);
            TlkString keyStr;
            GetTlkTable()->GetString(g_aPrimaryDescs[i].m_nStrRef, &keyStr, 1, 1);
            WriteIniString(g_pszKeySection, keyStr.CStr(), valStr.CStr(), 0);
        }
        if (bLoad) {
            TlkString d3;
            TlkString d4;
            d3.CStr();
        } else {
            TlkString keyStr;
            GetTlkTable()->GetString(g_aSecondaryDescs[i].m_nStrRef, &keyStr, 1, 1);
            TlkString valStr;
            GetTlkTable()->GetString(g_aKeyStrRefs[m_aBindings[i].m_nSecondary], &valStr, 1, 1);
            WriteIniString(g_pszKeySection, keyStr.CStr(), valStr.CStr(), 0);
        }
    }
    for (int j = 0; j < 8; ++j) {
        TlkString keyStr;
        GetTlkTable()->GetString(g_aOptionDescs[j].m_nStrRef, &keyStr, 0, 1);
        WriteIniInt(g_szOptSection, keyStr.CStr(), m_aOptions[j], 0);
    }
    Commit();
}
