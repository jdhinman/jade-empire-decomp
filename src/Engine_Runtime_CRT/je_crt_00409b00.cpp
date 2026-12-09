// Function: je_crt_00409b00
// Address:  0x00409b00 (731 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:19:02.826Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409b00
/*
 * Notes:
 * CGameApp::CheckAutoLoadSave() scans the resolved SAVE: directory on startup to detect whether a master save ("Msav*") exists and optionally queue an automatic load of a debug-configured save slot.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CGameApp*`): writes `m_bHasMasterSave` (`+0xed4c`) to 0 before scanning and sets it to 1 upon encountering any directory entry whose filename begins with "Msav" (case-insensitive via `_strnicmp`).
 * - `g_pExoBase` (`CExoBaseGlobals*`): accessed via `GetAliasList()` (`+0x0c`) to resolve the `"SAVE:"` alias (`ResolveAlias(sSaveDir, 0xffff, 0)`).
 * - `CSaveLoadRequest` (`0xf8` bytes, heap-allocated via `operator new`): populated with `SetSaveName(sFoundName)` (by-value `CExoString`), `m_nField94 = 0`, `m_nField64 = 0`, `m_nField08 = -1`, `m_nField04 = 1`, `m_nField60 = -1`, `m_nField0C = -1`, and passed to `StartLoadRequest(pReq, 0)`.
 * 
 * Algorithm & Edge Cases:
 * 1. Reads `[Debug] AutoLoad` via `ReadDebugIniInt("Debug", "AutoLoad", 0, 0, 1)`.
 * 2. Resolves `"SAVE:"`, appends `"*"`, and enumerates files with Win32 `FindFirstFileA` / `FindNextFileA` / `FindClose` into a 0x140-byte `WIN32_FIND_DATAA` stack buffer (`cFileName` at `+0x2c`).
 * 3. For each entry, checks `"Msav"` prefix (breaking early if the target slot was already found) and otherwise parses the slot number from `&findData.cFileName[5]` via `atoi`, copying `sFile` into `sFoundName` on match (breaking early if `m_bHasMasterSave` is already set).
 * 4. If `nAutoLoadSlot > 0 && nFoundSlot == nAutoLoadSlot`, validates the directory via `ValidateSaveDirectory(&sFoundName, 0)`; if it returns 0, allocates and dispatches a `CSaveLoadRequest`.
 * 
 * Compiler Codegen Notes:
 * - Stack frame uses `/GS` security cookie around the 0x140-byte `WIN32_FIND_DATAA` buffer and 8 C++ EH unwind states (states 0..2 for `sSaveDir`, `sFile`, `sFoundName`; states 3..6 for temporary `CExoString` objects; state 7 for `new CSaveLoadRequest`).
 * - Writing `sFile = CExoString(findData.cFileName)` explicitly reuses the `eax` return value of the constructor directly in `operator=` without an extra `lea`, matching exact temporary slot packing.
 * - Storing `int nResult = ValidateSaveDirectory(&sFoundName, 0); if (nResult == 0)` causes MSVC 7.1 to emit `cmp eax, ebx` (reusing zeroed `ebx`) instead of `test eax, eax`.
 */

#include <stdlib.h>
#include <string.h>

struct WIN32_FIND_DATAA_EX {
    unsigned int dwFileAttributes;
    unsigned int ftCreationTime[2];
    unsigned int ftLastAccessTime[2];
    unsigned int ftLastWriteTime[2];
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
    char m_pad13E[2];
};

extern "C" {
    __declspec(dllimport) void* __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA_EX* lpFindFileData);
    __declspec(dllimport) int __stdcall FindNextFileA(void* hFindFile, WIN32_FIND_DATAA_EX* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(void* hFindFile);
}

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    CExoString(const CExoString& other);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
};

struct CExoAliasList {
    CExoString ResolveAlias(const CExoString& sAlias, unsigned short wType, int nFlag);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x0c];
    CExoAliasList* m_pAliasList;
    CExoAliasList* GetAliasList() { return m_pAliasList; }
};

extern CExoBaseGlobals* g_pExoBase;
extern int __cdecl ReadDebugIniInt(const char* szSection, const char* szKey, int nArg3, int nArg4, int nArg5);
extern int __cdecl ValidateSaveDirectory(CExoString* pName, int nFlag);

struct CSaveLoadRequest {
    unsigned char m_pad00[0x04];
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    unsigned char m_pad10[0x50];
    int m_nField60;
    int m_nField64;
    unsigned char m_pad68[0x2c];
    int m_nField94;
    unsigned char m_pad98[0x60]; // total 0xf8

    CSaveLoadRequest();
    void SetSaveName(CExoString sName);
};

struct CGameApp {
    unsigned char m_pad00[0xed4c];
    int m_bHasMasterSave;

    void StartLoadRequest(CSaveLoadRequest* pReq, int nFlag);
    void CheckAutoLoadSave();
};

void CGameApp::CheckAutoLoadSave() {
    int nAutoLoadSlot = ReadDebugIniInt("Debug", "AutoLoad", 0, 0, 1);
    int nFoundSlot = 0;
    m_bHasMasterSave = 0;

    CExoString sSaveDir("SAVE:");
    CExoString sFile;
    CExoString sFoundName;

    sSaveDir = g_pExoBase->GetAliasList()->ResolveAlias(sSaveDir, 0xffff, 0);
    sFile = sSaveDir + "*";

    WIN32_FIND_DATAA_EX findData;
    void* hFind = FindFirstFileA(sFile.CStr(), &findData);
    if (hFind != (void*)-1) {
        do {
            sFile = CExoString(findData.cFileName);
            if (_strnicmp(sFile.CStr(), "Msav", 4) == 0) {
                m_bHasMasterSave = 1;
                if (nFoundSlot == nAutoLoadSlot) {
                    break;
                }
            }
            if (nFoundSlot != nAutoLoadSlot) {
                nFoundSlot = atoi(&findData.cFileName[5]);
                if (nFoundSlot == nAutoLoadSlot) {
                    sFoundName = sFile;
                    if (m_bHasMasterSave) {
                        break;
                    }
                }
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }

    if (nAutoLoadSlot > 0 && nFoundSlot == nAutoLoadSlot) {
        int nResult = ValidateSaveDirectory(&sFoundName, 0);
        if (nResult == 0) {
            CSaveLoadRequest* pReq = new CSaveLoadRequest();
            pReq->SetSaveName(sFoundName);
            pReq->m_nField94 = 0;
            pReq->m_nField64 = 0;
            pReq->m_nField08 = -1;
            pReq->m_nField04 = 1;
            pReq->m_nField60 = -1;
            pReq->m_nField0C = -1;
            StartLoadRequest(pReq, 0);
        }
    }
}
