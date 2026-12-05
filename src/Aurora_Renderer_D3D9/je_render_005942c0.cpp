// Function: je_render_005942c0
// Address:  0x005942c0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:03:46.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005942c0
/*
 * Notes:
 * CInputMapping::GetKeyName (VA 0x005942c0, 195 B, __thiscall, ret 0xc) resolves a localized keybinding display name from the 3-column keybinding table m_anBindings[nAction][nSlot] (stride 12 bytes per action row) and copies it into the caller-supplied buffer szOut.
 * 
 * Mechanism & Struct Layouts:
 * - Bounds check: reads nKey = m_anBindings[nAction][nSlot]; if nKey >= 0x10a (266 total key entries in g_anKeyStrRefs at 0x0075bea8), restores fs:0 and returns NULL.
 * - Talk-table fetch: constructs a local CExoString (0x00653480), clears CTlkTable::m_bFlag0C at +0x0c on g_pEngineApp->m_pTlkTable (g_pEngineApp at 0x0076c588, m_pTlkTable at +0x10), and invokes CTlkTable::GetString (0x0065a180) with (g_anKeyStrRefs[nKey], &sText, 1, 1).
 * - String copy & return quirk: copies sText.CStr() (0x00653f10) into szOut via inline strcpy, then calls sText.CStr() a second time and returns that pointer after destroying sText (0x005a1a50). Callers such as 0x00544b80 ignore the return value and read szOut directly.
 * 
 * MSVC 7.1 EH Table Discovery:
 * Inspecting the binary's C++ EH FuncInfo at 0x00753654 (handler 0x006d94f8) reveals maxState=2 with state 0 = {toState=-1, action=NULL} and state 1 = {toState=-1, action=~CExoString}, mirroring sister input functions 0x00594390 (0x00753680), 0x00594d30 (0x00753708), and 0x00594f70 (0x00753764), which all emit eliminated compile-time branch states (Xbox vs PC keybinding codepaths) whose front-end unwind slots remain in FuncInfo with NULL actions and shift sText to EH state 1.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" char* __cdecl strcpy(char* dst, const char* src);

class CExoString {
public:
    CExoString();
    ~CExoString();
    const char* CStr();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra1;
    uint32_t m_nExtra2;
};

class CTlkTable {
public:
    uint8_t m_pad00[0x0c];
    uint8_t m_bFlag0C;

    void GetString(uint32_t nStrRef, CExoString* pOut, int32_t bParam3, int32_t bParam4);
    void FetchString(uint32_t nStrRef, CExoString* pOut) {
        m_bFlag0C = 0;
        GetString(nStrRef, pOut, 1, 1);
    }
};

struct CEngineApp {
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CEngineApp* g_pEngineApp;
extern uint32_t g_anKeyStrRefs[];

class CInputMapping {
public:
    int32_t m_anBindings[16][3];

    const char* GetKeyName(int32_t nAction, int32_t nSlot, char* szOut);
};

static const bool kIsXboxBuild = false;

const char* CInputMapping::GetKeyName(int32_t nAction, int32_t nSlot, char* szOut) {
    int32_t nKey = m_anBindings[nAction][nSlot];
    if (nKey < 0x10a) {
        if (kIsXboxBuild) {
            CExoString sXbox;
            return sXbox.CStr();
        } else {
            CExoString sText;
            uint32_t nStrRef = g_anKeyStrRefs[nKey];
            CTlkTable* pTlk = g_pEngineApp->m_pTlkTable;
            pTlk->FetchString(nStrRef, &sText);
            strcpy(szOut, sText.CStr());
            return sText.CStr();
        }
    }
    return 0;
}
