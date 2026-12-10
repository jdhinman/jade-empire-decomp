// Function: je_ai_00428350
// Address:  0x00428350 (2555 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:12:11.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00428350
/*
 * Notes:
 * CGameSaveManager::SaveManualSave() (VA 0x00428350, 2,555 bytes) creates a new manual save-game directory and archive, capturing a thumbnail screenshot, packing all files from the in-progress scratch directory into save.sac, displaying the save confirmation toast, and committing save metadata.
 * 
 * Parameters & Key Offsets:
 * - this (CGameSaveManager*): m_nCurrentSaveId (+0x1a0, int), copied to g_pClientApp->m_pSaveState (+0xb8) -> m_nLastSaveId (+0x18c) at completion.
 * - Key globals/offsets: g_pAudioEngine (Pause/Resume), g_pClientApp->m_pModule (+0xa0, GetPlayTime), m_pGuiManager (+0xb4, panel 7 notification toast), m_bHasShownFirstSave (+0xed4c), g_pExoBase->m_pAliasList (+0x0c) and m_pTlkTable (+0x10), player creature level at CCreature + 0x846, and global access flags g_nFileAccessWrite (0x40000000) / g_nFileAccessRead (0x80000000).
 * 
 * Algorithm & Codegen:
 * Pauses audio and flushes current state via SaveInProgress(0); on failure resumes audio and returns 0. Allocates the next manual save index, builds sSaveName = "Msav <index> <playtime_tlk>" using talk-table tokens 0 (hours), 1 (minutes), 2 (player level) and StrRef 0x115e7 into a 16-byte CTlkString. Converts sSaveName to UTF-16 (CP_UTF8, 261 wchars) via MultiByteToWideChar, deletes any colliding save, resolves "SAVE:%s", creates the directory via CreateDirectoryA, resolves "SCRATCH:INPROGRESS\\", and saves a 512px "SaveImage.tga" thumbnail. Opens "SAVE:%s\save.sac" via CExoFile (0x1c bytes), writes a placeholder 4-byte file count, enumerates SCRATCH:INPROGRESS\* with FindFirstFileA/FindNextFileA/FindClose skipping dot entries, serializes each file's null-terminated name length, name, byte size, and contents, then seeks back to 0 to write the final file count. Shows panel 7 with first-save StrRef 0x1fe56 or formatted StrRef 0x1fe57 message (passed by value), commits save state, and returns 1. MSVC 7.1 (/O2 /GS /EHsc) emits a 0x428-byte frame with /GS cookie (from WIN32_FIND_DATAA + wchar_t[261]) and 25 SEH states (0x00..0x18) across all 584 instructions.
 */

#include <string.h>

extern const unsigned int g_nFileAccessWrite;
extern const unsigned int g_nFileAccessRead;

struct WIN32_FIND_DATAA
{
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
    char m_pad[2]; // total 320 (0x140) bytes
};

extern "C"
{
    __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
    __declspec(dllimport) int __stdcall CreateDirectoryA(const char* lpPathName, void* lpSecurityAttributes);
    __declspec(dllimport) void* __stdcall FindFirstFileA(const char* lpFileName, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int __stdcall FindNextFileA(void* hFindFile, WIN32_FIND_DATAA* lpFindFileData);
    __declspec(dllimport) int __stdcall FindClose(void* hFindFile);
}

extern void __cdecl CaptureSaveScreenshot(const char* pFilePath, int nSize, int nFlag);

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(int nVal);
    CExoString(const CExoString& rhs);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    CExoString operator+(const CExoString& rhs) const;
    char* CStr() const;
    void __cdecl Format(const char* pFmt, ...);
};

struct CTlkString : public CExoString
{
    int m_nExtra;
};

struct CExoFile
{
    int m_pad00;
    int m_hFile;      // +0x04
    int m_pad08[5];   // total 0x1c (28) bytes

    CExoFile(const CExoString& sFileName, unsigned short nResType, unsigned int nAccess, int nArg3, int nArg4);
    ~CExoFile();

    unsigned int GetSize();
    unsigned int Read(void* pBuf, unsigned int nSize, unsigned int nCount);
    unsigned int Write(const void* pBuf, unsigned int nSize, unsigned int nCount);
    int Seek(int nOffset, int nOrigin, int nFlag);
};

struct CTlkTable
{
    int m_pad00[3];
    unsigned char m_bUseAlt; // +0x0c
    unsigned char m_pad0d[3];

    void SetCustomToken(int nTokenId, const CExoString& sValue);
    void GetStringInternal(unsigned int nStrRef, CExoString* pOutStr, int nArg2, int nArg3);
    void GetString(unsigned int nStrRef, CExoString* pOutStr, int nArg2, int nArg3)
    {
        m_bUseAlt = 0;
        GetStringInternal(nStrRef, pOutStr, nArg2, nArg3);
    }
};

struct CExoAliasList
{
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nResType, int bFlag);
};

struct CExoBase
{
    int m_pad00[3];
    CExoAliasList* m_pAliasList; // +0x0c
    CTlkTable* m_pTlkTable;      // +0x10
    CExoAliasList* GetAliasList() { return m_pAliasList; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

struct CAudioEngine
{
    void Pause();
    void Resume();
};

extern CAudioEngine* g_pAudioEngine;

struct CCreature
{
    int m_pad00[529];       // 0x844 bytes
    unsigned char m_pad844[2];
    unsigned char m_nLevel; // +0x846
};

struct CGuiNotifyPanel
{
    void SetVisible(int bVisible);
    void SetMessageStrRef(unsigned int nStrRef);
    void SetMessageText(CExoString sMessage);
};

struct CGuiManager
{
    void ShowPanel(int nPanelId, int bFlag);
    CGuiNotifyPanel* GetPanel(int nPanelId);
};

struct CSaveStateManager
{
    int m_pad00[99];       // 0x18c / 4 = 99
    int m_nLastSaveId;     // +0x18c

    void Commit();
    void SetLastSaveId(int nId) { m_nLastSaveId = nId; }
};

struct CModuleTime
{
    void GetPlayTime(unsigned int* pHours, unsigned int* pMinutes, unsigned int* pSeconds);
};

struct CClientApp
{
    int m_pad00[40];
    CModuleTime* m_pModule;          // +0xa0
    int m_padA4[4];
    CGuiManager* m_pGuiManager;      // +0xb4
    CSaveStateManager* m_pSaveState; // +0xb8
    int m_padBC[15140];              // 0xed4c - 0xbc = 0xec90 / 4 = 15140
    int m_bHasShownFirstSave;        // +0xed4c
    CModuleTime* GetModule() { return m_pModule; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    CSaveStateManager* GetSaveState() { return m_pSaveState; }
};

extern CClientApp* g_pClientApp;

class CGameSaveManager
{
public:
    int m_pad00[104];        // 0x1a0 / 4 = 104
    int m_nCurrentSaveId;    // +0x1a0

    int SaveInProgress(int nFlag);
    void GetNextManualSaveIndex(unsigned int* pOutIndex);
    CCreature* GetObjectByType(int nArg0, int nType, int nArg2, int nArg3);
    int DoesSaveExist(const wchar_t* pName);
    void DeleteSave(const wchar_t* pName);
    int SaveManualSave();
};

int CGameSaveManager::SaveManualSave()
{
    unsigned int nLen;
    CExoString sSaveName;
    CExoString sSaveDir;
    CExoString sUnused;

    g_pAudioEngine->Pause();
    if (!SaveInProgress(0))
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    unsigned int nSaveIndex;
    GetNextManualSaveIndex(&nSaveIndex);
    sSaveName = CExoString("Msav ") + (int)nSaveIndex;

    CTlkString sTimeStr;
    {
        unsigned int nMinutes;
        unsigned int nSeconds;
        g_pClientApp->GetModule()->GetPlayTime(&nSaveIndex, &nMinutes, &nSeconds);

        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString((int)nSaveIndex));
        g_pExoBase->GetTlkTable()->SetCustomToken(1, CExoString((int)nMinutes));
    }
    g_pExoBase->GetTlkTable()->SetCustomToken(2, CExoString((int)GetObjectByType(0, 5, 0, 1)->m_nLevel));

    g_pExoBase->GetTlkTable()->GetString(0x115e7, &sTimeStr, 1, 1);
    sSaveName = sSaveName + " " + sTimeStr;

    wchar_t wszSaveName[261];
    MultiByteToWideChar(0xfde9, 0, sSaveName.CStr(), -1, wszSaveName, 261);
    if (DoesSaveExist(wszSaveName) == 1)
    {
        DeleteSave(wszSaveName);
    }

    sSaveDir.Format("SAVE:%s", sSaveName.CStr());
    sSaveDir = g_pExoBase->GetAliasList()->ResolveFileName(sSaveDir, 0xffff, 0);

    if (!CreateDirectoryA(sSaveDir.CStr(), 0))
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    CExoString sScratchDir;
    sScratchDir.Format("SCRATCH:%s\\", "INPROGRESS");
    sScratchDir = g_pExoBase->GetAliasList()->ResolveFileName(sScratchDir, 0xffff, 0);

    CExoString sImagePath = sSaveDir + CExoString("\\SaveImage.tga");
    CaptureSaveScreenshot(sImagePath.CStr(), 0x200, 1);

    unsigned int nFileCount = 0;
    CExoString sSearchMask;
    CExoString sArchivePath;
    sArchivePath.Format("SAVE:%s\\save.sac", sSaveName.CStr());

    CExoFile outFile(sArchivePath, 0xffff, g_nFileAccessWrite, 0, 0);
    if (outFile.m_hFile == -1)
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    if (outFile.Write(&nFileCount, 4, 1) != 4)
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    sSearchMask.Format("%s%s", sScratchDir.CStr(), "*");

    WIN32_FIND_DATAA findData;
    void* hFind = FindFirstFileA(sSearchMask.CStr(), &findData);
    if (hFind != (void*)-1)
    {
        do
        {
            if (findData.cFileName[0] != '.')
            {
                sArchivePath.Format("SCRATCH:%s\\%s", "INPROGRESS", findData.cFileName);
                nLen = strlen(findData.cFileName) + 1;
                if (outFile.Write(&nLen, 4, 1) != 4)
                {
                    g_pAudioEngine->Resume();
                    return 0;
                }
                if (outFile.Write(findData.cFileName, nLen, 1) != nLen)
                {
                    g_pAudioEngine->Resume();
                    return 0;
                }

                CExoFile inFile(sArchivePath, 0xffff, g_nFileAccessRead, 0, 0);
                nLen = inFile.GetSize();
                unsigned char* pBuf = new unsigned char[nLen];
                if (inFile.Read(pBuf, nLen, 1) != nLen)
                {
                    delete[] pBuf;
                    g_pAudioEngine->Resume();
                    return 0;
                }
                if (outFile.Write(&nLen, 4, 1) != 4)
                {
                    delete[] pBuf;
                    g_pAudioEngine->Resume();
                    return 0;
                }
                if (outFile.Write(pBuf, nLen, 1) != nLen)
                {
                    delete[] pBuf;
                    g_pAudioEngine->Resume();
                    return 0;
                }
                delete[] pBuf;
                nFileCount++;
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }

    if (!outFile.Seek(0, 0, 0))
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    if (outFile.Write(&nFileCount, 4, 1) != 4)
    {
        g_pAudioEngine->Resume();
        return 0;
    }

    g_pClientApp->GetGuiManager()->ShowPanel(7, 0);
    CGuiNotifyPanel* pNotify = g_pClientApp->GetGuiManager()->GetPanel(7);
    pNotify->SetVisible(1);

    if (g_pClientApp->m_bHasShownFirstSave == 0)
    {
        g_pClientApp->m_bHasShownFirstSave = 1;
        if (pNotify != 0)
        {
            pNotify->SetMessageStrRef(0x1fe56);
        }
    }
    else if (pNotify != 0)
    {
        CExoString sNotifyText;
        CTlkString sFmtStr;
        g_pExoBase->GetTlkTable()->GetString(0x1fe57, &sFmtStr, 0, 1);
        sNotifyText.Format(sFmtStr.CStr(), sSaveName.CStr());
        pNotify->SetMessageText(sNotifyText);
    }

    g_pClientApp->m_pSaveState->SetLastSaveId(m_nCurrentSaveId);
    g_pClientApp->m_pSaveState->Commit();

    return 1;
}
