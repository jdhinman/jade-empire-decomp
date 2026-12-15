// Function: je_ui_00527bd0
// Address:  0x00527bd0 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:30:15.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527bd0
/*
 * Notes:
 * CGuiScene::ReleaseLayout(const CGuiExoString& sLayoutName) (VA 0x00527bd0, 331 bytes) decrements the reference count for a loaded GUI scene layout archive and unloads its RIM resource file from CExoResMan when the reference count reaches zero. It is called by CGuiScene::~CGuiScene (0x00529810) during scene teardown.
 * 
 * First, it calls CGuiScene::FindLoadedLayout(sLayoutName) (0x00527980, __thiscall) to locate the layout slot index in the global loaded-layout table. If the returned index is negative, it returns immediately. Otherwise it decrements g_nLayoutRefCounts[nIndex] (0x0076cb50); if the remaining count is still > 0, it returns early without unloading.
 * 
 * When the reference count drops to <= 0, it builds the archive path under an SEH frame with four 12-byte CGuiExoString stack slots (0x30 bytes): constructs sPath("HD0:\\Data\\") via 0x006534b0, concatenates sLayoutName via operator+ (0x00653c70) and operator= (0x00653700), copy-constructs sArchivePath from sPath via 0x00653540, and appends "-a" (0x006e3d74) via implicit CGuiExoString conversion and operator+. It then calls g_pExoResMan->UnloadRimFile(sArchivePath) (0x00656c80 on global 0x0076ad7c), decrements g_nLoadedLayoutCount (0x0076cb74), clears g_sLoadedLayoutNames[nIndex] (0x0076cb78, stride 12) to "" via 0x006537b0, resets g_nLayoutRefCounts[nIndex] to 0, and destroys both local strings via 0x005a1a50.
 */

#include "je_common.h"

class CGuiExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CGuiExoString(const char* szText);
    CGuiExoString(const CGuiExoString& sOther);
    ~CGuiExoString();

    CGuiExoString operator+(const CGuiExoString& sOther) const;
    CGuiExoString& operator=(const CGuiExoString& sOther);
    CGuiExoString& operator=(const char* szText);
};

class CExoResMan {
public:
    void UnloadRimFile(const CGuiExoString& sFileName);
};

extern CExoResMan* g_pExoResMan;
extern int32_t g_nLayoutRefCounts[9];
extern int32_t g_nLoadedLayoutCount;
extern CGuiExoString g_sLoadedLayoutNames[9];

class CGuiScene {
public:
    int32_t FindLoadedLayout(const CGuiExoString& sLayoutName);
    void ReleaseLayout(const CGuiExoString& sLayoutName);
};

void CGuiScene::ReleaseLayout(const CGuiExoString& sLayoutName) {
    int32_t nIndex = FindLoadedLayout(sLayoutName);
    if (nIndex < 0) {
        return;
    }

    g_nLayoutRefCounts[nIndex]--;
    if (g_nLayoutRefCounts[nIndex] > 0) {
        return;
    }

    CGuiExoString sPath("HD0:\\Data\\");
    sPath = sPath + sLayoutName;

    CGuiExoString sArchivePath = sPath;
    sArchivePath = sArchivePath + "-a";

    g_pExoResMan->UnloadRimFile(sArchivePath);
    g_nLoadedLayoutCount--;
    g_sLoadedLayoutNames[nIndex] = "";
    g_nLayoutRefCounts[nIndex] = 0;
}
