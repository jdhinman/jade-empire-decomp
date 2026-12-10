// Function: je_crt_004b51c0
// Address:  0x004b51c0 (900 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:26:31.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b51c0
/*
 * Notes:
 * CArea::ActivateArea (900 bytes, from carea.cpp / carea.h) activates a loaded game area by resetting pathing state, loading its room layout and audio hooks, stepping the load-screen progress bar, and preloading area-specific creature sound sets.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CArea*`): stores `CResObject* m_pResObject` (`+0x01C`, containing `CLayoutFile m_layout` at `+0x118`), `CExoString m_sAreaName` (`+0x020`), `CPathTable* m_pPathTable` (`+0x1AC`), `int m_nField1C8` (`+0x1C8`), and area audio data `m_areaAudio` (`+0x1DC`).
 * - `nArg1` (`int`): stored into `m_nField1C8` (`+0x1C8`) and also passed by pointer as the output handle parameter to area-specific `PreloadSoundSet` calls.
 * - `nArg2` (`int`): unused parameter preserved in the `ret 0x8` stdcall/thiscall signature.
 * - Globals: `g_pAppManager` (`+0xA0` `CClientExoApp*` with `+0x120` abort/shutdown flag and `+0x1E0` `CAreaAudioMgr*`; `+0xB4` `CLoadScreen*`), `g_pErrorSystem` (`+0x08` `CErrorLogger*`), `g_pAudioSystem`, `g_bUseGlobalLayout`, and `g_globalLayout`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns immediately if `g_pAppManager->GetClient()->GetField120() != 0`.
 * 2. Touches `m_sAreaName.CStr()`, advances load-screen progress bar `0x41` via `StepLoadingBar()`, deletes any existing `m_pPathTable` and nulls `+0x1AC`, calls `InitBaseArea()`, records `m_nField1C8 = nArg1`, and steps the loading bar again.
 * 3. Calls `RegisterAreaName(&m_sAreaName)`, loads the area layout via `LoadLayoutInfo(GetLayout())` (which checks `g_bUseGlobalLayout` and asserts at `carea.h:312` if `m_pResObject == NULL`), runs `PostLoadArea()`, binds `&m_areaAudio` into `CAreaAudioMgr::m_pAreaAudio`, and steps the loading bar twice more.
 * 4. Always preloads `"SS_J0S_DMNTOAD"`, `"SS_J0S_DMNHORSE"`, and `"SS_J0S_JADE_GOLUM"` into a local handle, then copies `m_sAreaName` and conditionally preloads `"SS_J0S_JADE_GOLUM"` for `"j07_outercourt"` or `"SS_J0S_SCHOLARLING"` + `"SS_J0S_WULOTUS"` for `"j07_templecourt"` into `&nArg1`.
 * 5. Logs `"---Done Activating Area (%s)---\n"` via `g_pErrorSystem->GetLogger()->LogPrintf(...)`.
 * 
 * Compiler Codegen Notes:
 * - 7 SEH unwind states (`0..6`) under MSVC 7.1 `/O2 /EHsc`; shrink-wrapping defers `push ebp; push edi` past the early-return check, while `CErrorSystem::GetLogger()` keeps the logger pointer in `edi` across `m_sAreaName.CStr()`.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    CExoString(const CExoString& other);
    ~CExoString();

    int operator==(const char* pText) const;
    const char* CStr() const;
};

struct CLoadProgressBar {
    void Increment();
};

struct CLoadScreen {
    CLoadProgressBar* GetBar(int nBarId);
};

struct CAreaAudioMgr {
    int m_nField00;
    void* m_pAreaAudio;
};

struct CClientExoApp {
    int m_pad00[72];          // 0x000..0x11F
    int m_nField120;          // 0x120
    int m_pad124[47];         // 0x124..0x1DF
    CAreaAudioMgr* m_pAudio;  // 0x1E0

    int GetField120() { return m_nField120; }
    CAreaAudioMgr* GetAudio() { return m_pAudio; }
};

struct CAppManager {
    int m_pad00[40];            // 0x00..0x9F
    CClientExoApp* m_pClient;   // 0xA0
    int m_padA4[4];             // 0xA4..0xB3
    CLoadScreen* m_pLoadScreen; // 0xB4

    CClientExoApp* GetClient() { return m_pClient; }
    CLoadScreen* GetLoadScreen() { return m_pLoadScreen; }
};

struct CErrorLogger {
    void AssertFail(int nLine, const char* pFile, const char* pMsg);
    void LogPrintf(const char* pFmt, ...);
};

struct CErrorSystem {
    int m_pad00[2];
    CErrorLogger* m_pLogger;

    CErrorLogger* GetLogger() { return m_pLogger; }
};

struct CAudioSystem {
    void PreloadSoundSet(const CExoString& sName, int* pOutHandle);
};

struct CPathTable {
    ~CPathTable();
};

struct CLayoutFile {
    int m_nDummy;
};

struct CResObject {
    int m_pad00[70];      // 0x000..0x117
    CLayoutFile m_layout; // 0x118
};

extern CAppManager* g_pAppManager;
extern CErrorSystem* g_pErrorSystem;
extern CAudioSystem* g_pAudioSystem;
extern int g_bUseGlobalLayout;
extern CLayoutFile g_globalLayout;

extern "C" void RenderLoadingProgress(int nP1, int nP2);
extern "C" void RegisterAreaName(CExoString* pAreaName);

struct CArea {
    int m_pad00[7];            // 0x000..0x01B
    CResObject* m_pResObject;  // 0x01C
    CExoString m_sAreaName;    // 0x020..0x02B
    int m_pad2C[96];           // 0x02C..0x1AB
    CPathTable* m_pPathTable;  // 0x1AC
    int m_pad1B0[6];           // 0x1B0..0x1C7
    int m_nField1C8;           // 0x1C8
    int m_pad1CC[4];           // 0x1CC..0x1DB
    int m_areaAudio;           // 0x1DC

    void InitBaseArea();
    void LoadLayoutInfo(CLayoutFile* pLayout);
    void PostLoadArea();

    CLayoutFile* GetLayout() {
        if (g_bUseGlobalLayout) {
            return &g_globalLayout;
        }
        if (!m_pResObject) {
            g_pErrorSystem->m_pLogger->AssertFail(
                0x138,
                "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
                "CArea::GetLayout() Static CResObject NULL");
        }
        return &m_pResObject->m_layout;
    }

    void ActivateArea(int nArg1, int nArg2);
};

static inline void StepLoadingBar()
{
    if (g_pAppManager->m_pLoadScreen->GetBar(0x41)) {
        g_pAppManager->m_pLoadScreen->GetBar(0x41)->Increment();
        RenderLoadingProgress(0, 1);
    }
}

void CArea::ActivateArea(int nArg1, int nArg2)
{
    if (g_pAppManager->GetClient()->GetField120() != 0) {
        return;
    }

    m_sAreaName.CStr();
    StepLoadingBar();

    if (m_pPathTable) {
        delete m_pPathTable;
    }
    m_pPathTable = 0;

    InitBaseArea();
    m_nField1C8 = nArg1;
    StepLoadingBar();

    RegisterAreaName(&m_sAreaName);
    LoadLayoutInfo(GetLayout());
    PostLoadArea();
    StepLoadingBar();

    g_pAppManager->GetClient()->GetAudio()->m_pAreaAudio = &m_areaAudio;
    StepLoadingBar();

    int nSoundHandle;
    g_pAudioSystem->PreloadSoundSet("SS_J0S_DMNTOAD", &nSoundHandle);
    g_pAudioSystem->PreloadSoundSet("SS_J0S_DMNHORSE", &nSoundHandle);
    g_pAudioSystem->PreloadSoundSet("SS_J0S_JADE_GOLUM", &nSoundHandle);

    CExoString sAreaCopy(m_sAreaName);
    if (sAreaCopy == "j07_outercourt") {
        g_pAudioSystem->PreloadSoundSet("SS_J0S_JADE_GOLUM", &nArg1);
    } else if (sAreaCopy == "j07_templecourt") {
        g_pAudioSystem->PreloadSoundSet("SS_J0S_SCHOLARLING", &nArg1);
        g_pAudioSystem->PreloadSoundSet("SS_J0S_WULOTUS", &nArg1);
    }

    g_pErrorSystem->GetLogger()->LogPrintf("---Done Activating Area (%s)---\n", m_sAreaName.CStr());
}
