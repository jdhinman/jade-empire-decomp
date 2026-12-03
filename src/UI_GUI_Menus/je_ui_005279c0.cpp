// Function: je_ui_005279c0
// Address:  0x005279c0 (517 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:01:21.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005279c0
/*
 * Notes:
 * CGuiFontCache::AddFontRef (VA 0x005279c0, UI_GUI_Menus.cpp) manages an 8-slot reference-counted font cache (g_aFontNames[8], g_aFontRefs[8], g_nFontCount), incrementing the reference count on cache hits and loading font key-table resources on cache misses.
 * 
 * Cache hit path: queries FindFont(pFontName); if nIdx >= 0, increments g_aFontRefs[nIdx] and returns immediately.
 * 
 * Slot allocation and path assembly: on a miss, logs an assertion at line 0xbec if g_nFontCount >= 8, then scans g_aFontNames[0..7] for the first empty slot (null or empty string, returning -1 if full). Constructs sPath = "fonts/" + *pFontName and sFile = sPath + ".fnt" via CExoString::operator+ under SEH unwinding (states 0..4).
 * 
 * Conditional resource load: unless pFontName begins with the 3-character reserved prefix while not in-game (g_pGameApp->GetGuiManager()->m_nInGame == 0), registers the font file via g_pResManager->LoadFontFile(&sFile, 0, 0, 1). Stores *pFontName into g_aFontNames[nSlot], increments g_nFontCount, and sets g_aFontRefs[nSlot] = 1.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
    int32_t ComparePrefix(const CExoString& sPrefix, int32_t nLen) const;

    bool IsEmpty() const {
        return m_sString == 0 || m_sString[0] == 0;
    }
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

class CGuiManager {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nInGame;
};

class CGameApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

class CResManager {
public:
    void LoadFontFile(CExoString* pPath, int32_t nFlag1, int32_t nFlag2, int32_t nFlag3);
};

extern CErrorSystem* g_pErrorSystem;
extern CGameApp* g_pGameApp;
extern CResManager* g_pResManager;
extern CExoString g_aFontNames[8];
extern int32_t g_aFontRefs[8];
extern int32_t g_nFontCount;

static inline int32_t FindFreeFontSlot() {
    for (int32_t i = 0; i < 8; ++i) {
        if (g_aFontNames[i].IsEmpty()) {
            return i;
        }
    }
    return -1;
}

class CGuiFontCache {
public:
    int32_t FindFont(const CExoString* pFontName);
    void AddFontRef(const CExoString* pFontName);
};

void CGuiFontCache::AddFontRef(const CExoString* pFontName) {
    int32_t nIdx = FindFont(pFontName);
    if (nIdx < 0) {
        if (g_nFontCount >= 8) {
            g_pErrorSystem->m_pLogger->Log(0xbec, "UI_GUI_Menus.cpp", 0);
        }

        int32_t nSlot = FindFreeFontSlot();

        CExoString sPath("fonts/");
        sPath = sPath + *pFontName;

        CExoString sFile(sPath);
        sFile = sFile + ".fnt";

        if (!pFontName->ComparePrefix("res", 3) || g_pGameApp->GetGuiManager()->m_nInGame != 0) {
            g_pResManager->LoadFontFile(&sFile, 0, 0, 1);
        }

        g_aFontNames[nSlot] = *pFontName;
        g_nFontCount++;
        g_aFontRefs[nSlot] = 1;
    } else {
        g_aFontRefs[nIdx]++;
    }
}
