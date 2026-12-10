// Function: je_ai_00427720
// Address:  0x00427720 (3106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:47:59.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00427720
/*
 * Notes:
 * CCampaign::SaveGame (0x00427720, 3106 bytes) orchestrates saving the active Jade Empire campaign state to disk, handling plot-point, autosave, quick/checkpoint, and manual save types, generating the save screenshot, and packing all scratch files into a save.sac archive.
 * 
 * Save Mode & Naming Pipeline:
 * After initializing three CExoString locals and capturing bNotWait = (g_nWaitFlag == 0), the method immediately returns 1 if either global save-disable flag is active. It pauses audio via g_pSoundSystem->PauseAudio, asserts if deprecated plot-point saves (nSaveType == 1) are requested, and calls PrepareSave(nSaveType) (resuming audio and returning 0 on failure). If the loading-progress panel (ID 0x41) exists and nSaveType != 4, it advances the progress bar and renders a frame. Save types 3 and 4 resume audio and return 1 early. Otherwise, a 261-character UTF-16 buffer (wszSaveName) is populated via MultiByteToWideChar(CP_UTF8, ...): type 1 prefixes "PP_" to sSaveName and deletes any existing save; type 2 queries GetNextAutoSaveSlot, builds "<AutoLabel> <slot>", formats elapsed hours/minutes and player level (+0x846) into custom talk-table tokens 0..2, fetches StrRef 0x115e7 into a 28-byte CTlkStringRes with gender 0, appends it, and deletes any colliding save; other types copy sSaveName directly.
 * 
 * Directory Creation, Screenshot, & Archive Packing:
 * The resolved SAVE:<dir> path is created via CreateDirectoryA, a 512px SaveImage.tga screenshot is captured, and SAVE:<dir>\save.sac is opened via CExoFile with g_nFileWriteMode. A 4-byte placeholder file count (0) is written first. The function then enumerates SCRATCH:INPROGRESS\* using FindFirstFileA / FindNextFileA, skipping dot entries ('.'), and writes each file's null-terminated filename length, filename bytes, data length (via a temporary CExoFile opened with g_nFileReadMode), and raw file payload into save.sac, incrementing nFileCount. Any I/O failure frees the temporary buffer, resumes audio, and returns 0. Finally, save.sac seeks back to offset 0 to overwrite the file count, updates CSaveInfo::m_nSaveSlot (+0x18c) from m_nCurrentSaveSlot (+0x1a0), calls CommitSave and OnSaveComplete, and returns 1.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /GS /EHsc, declaring the 28-byte CTlkStringRes in the nSaveType == 2 block lets MSVC overlap it with the 28-byte inner CExoFile (srcFile) at [esp+0xac], hoisting nLen into outer scope yields the exact 0x430 frame, and inline getters (GetTlkTable, GetAliasList, GetTimeManager, FetchSimple, SetSaveSlot) reproduce all 707/707 instructions and 27 EH states identically.
 */

#include <windows.h>
#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();

    CExoString& operator=(const CExoString& sOther);
    CExoString& operator=(const char* szText);
    CExoString operator+(const CExoString& sOther) const;
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

class CTlkStringRes : public CExoString {
public:
    unsigned long m_nSoundId;
    int m_aPadRes[3]; // total size 0x1c (28 bytes)
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoAliasList {
public:
    CExoString ResolveAlias(const CExoString& sAlias, unsigned short nFlags, int bCreate);
};

class CTlkTable {
public:
    int m_aPadLead[3];
    unsigned char m_nCurrentGender; // +0x0c

    CExoString GetSimpleString(unsigned long nStrRef, int bGender, int bFlag);
    void SetCustomToken(int nTokenId, const CExoString& sValue);
    void Fetch(unsigned long nStrRef, CTlkStringRes& sOut, int bFlagA, int bFlagB);
    void FetchSimple(unsigned long nStrRef, CTlkStringRes& sOut, int bFlagA, int bFlagB) {
        m_nCurrentGender = 0;
        Fetch(nStrRef, sOut, bFlagA, bFlagB);
    }
};

class CExoBase {
public:
    int m_aPadLead[2];
    CExoDebug* m_pExoDebug;      // +0x08
    CExoAliasList* m_pAliasList; // +0x0c
    CTlkTable* m_pTlkTable;      // +0x10
    CExoAliasList* GetAliasList() { return m_pAliasList; }
    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CExoBase* g_pExoBase;

class CExoFile {
public:
    int m_nPadVtbl;   // +0x00
    HANDLE m_hFile;   // +0x04
    int m_aPadTail[5];// +0x08..+0x1b (size 0x1c)

    CExoFile(const CExoString& sPath, unsigned short nResType, unsigned long nMode, int nFlagA, int nFlagB);
    ~CExoFile();
    unsigned int GetSize();
    unsigned int Read(void* pBuf, unsigned int nSize, unsigned int nCount);
    unsigned int Write(const void* pBuf, unsigned int nSize, unsigned int nCount);
    int Seek(int nOffset, int nOrigin, int nFlag);
};

extern unsigned long g_nFileWriteMode;
extern unsigned long g_nFileReadMode;

class CSoundSystem {
public:
    void PauseAudio();
    void ResumeAudio();
};

extern CSoundSystem* g_pSoundSystem;

class CGuiProgressPanel {
public:
    void IncrementProgress();
};

class CGuiManager {
public:
    CGuiProgressPanel* GetPanel(int nPanelId);
};

class CTimeManager {
public:
    void GetElapsedTime(int* pHours, int* pMinutes, int* pSeconds);
};

class CSaveInfo {
public:
    int m_aPadLead[99];
    int m_nSaveSlot; // +0x18c

    void CommitSave();
    void SetSaveSlot(int nSlot) { m_nSaveSlot = nSlot; }
};

class CClientExoApp {
public:
    int m_aPadLead[40];
    CTimeManager* m_pTimeManager; // +0xa0
    int m_aPadMid[4];             // +0xa4..+0xb3
    CGuiManager* m_pGuiManager;   // +0xb4
    CSaveInfo* m_pSaveInfo;       // +0xb8
    CTimeManager* GetTimeManager() { return m_pTimeManager; }
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
    CSaveInfo* GetSaveInfo() { return m_pSaveInfo; }
};

extern CClientExoApp* g_pClientExoApp;

class CPlayerCreature {
public:
    unsigned char m_aPadLead[0x846];
    unsigned char m_nLevel; // +0x846
};

extern int g_nWaitFlag;
extern int g_bDisableSavingA;
extern int g_bDisableSavingB;

void RenderLoadingFrame(int nMode, int bWait);
void CaptureSaveScreenshot(const char* szPath, int nSize, int nFlag);

class CCampaign {
public:
    int m_aPadLead[104];
    int m_nCurrentSaveSlot; // +0x1a0

    int PrepareSave(int nSaveType);
    int DoesSaveExist(const wchar_t* wszName);
    void DeleteSaveGame(const wchar_t* wszName);
    void GetNextAutoSaveSlot(int* pSlotNum);
    CPlayerCreature* GetPlayerCreature(int nParamA, int nParamB, int nParamC, int nParamD);
    void OnSaveComplete(const char* szSaveDirName);
    int SaveGame(const CExoString& sSaveName, int nSaveType);
};

int CCampaign::SaveGame(const CExoString& sSaveName, int nSaveType) {
    CExoString sSaveDirName;
    int bNotWait = (g_nWaitFlag == 0);
    CExoString sSavePath;
    CExoString sUnused;

    if (g_bDisableSavingA != 0 || g_bDisableSavingB != 0) {
        return 1;
    }

    g_pSoundSystem->PauseAudio();

    if (nSaveType == 1) {
        g_pExoBase->m_pExoDebug->Assert(0x6c2, ".\\ccampaign.cpp", "Plot Point saves are deprecated. Do not use because they are no longer supported.");
    }

    if (!PrepareSave(nSaveType)) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }

    if (g_pClientExoApp->m_pGuiManager->GetPanel(0x41) && nSaveType != 4) {
        g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->IncrementProgress();
        RenderLoadingFrame(0, bNotWait);
    }

    if (nSaveType == 3) {
        g_pSoundSystem->ResumeAudio();
        return 1;
    }
    if (nSaveType == 4) {
        g_pSoundSystem->ResumeAudio();
        return 1;
    }

    wchar_t wszSaveName[261];
    unsigned int nLen;

    if (nSaveType == 1) {
        sSaveDirName = "PP_";
        sSaveDirName = sSaveDirName + sSaveName;
        MultiByteToWideChar(CP_UTF8, 0, sSaveDirName.CStr(), -1, wszSaveName, 261);
        if (DoesSaveExist(wszSaveName)) {
            DeleteSaveGame(wszSaveName);
        }
    } else if (nSaveType == 2) {
        CTlkStringRes sTimeStr;
        CExoString sAutoLabel;
        int nSlotOrHours;
        GetNextAutoSaveSlot(&nSlotOrHours);
        sAutoLabel = g_pExoBase->GetTlkTable()->GetSimpleString(0xe1d2, 1, 0);
        sSaveDirName = sAutoLabel + " " + nSlotOrHours;

        int nMinutes;
        int nSeconds;
        g_pClientExoApp->GetTimeManager()->GetElapsedTime(&nSlotOrHours, &nMinutes, &nSeconds);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(nSlotOrHours));
        g_pExoBase->GetTlkTable()->SetCustomToken(1, CExoString(nMinutes));
        g_pExoBase->GetTlkTable()->SetCustomToken(2, CExoString(GetPlayerCreature(0, 5, 0, 1)->m_nLevel));
        g_pExoBase->GetTlkTable()->FetchSimple(0x115e7, sTimeStr, 1, 1);

        sSaveDirName = sSaveDirName + " " + sTimeStr;
        MultiByteToWideChar(CP_UTF8, 0, sSaveDirName.CStr(), -1, wszSaveName, 261);
        if (DoesSaveExist(wszSaveName) == 1) {
            DeleteSaveGame(wszSaveName);
        }
    } else {
        sSaveDirName = sSaveName;
        MultiByteToWideChar(CP_UTF8, 0, sSaveDirName.CStr(), -1, wszSaveName, 261);
    }

    sSavePath.Format("SAVE:%s", sSaveDirName.CStr());
    sSavePath = g_pExoBase->GetAliasList()->ResolveAlias(sSavePath, 0xffff, 0);
    if (!CreateDirectoryA(sSavePath.CStr(), 0)) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }

    if (g_pClientExoApp->m_pGuiManager->GetPanel(0x41)) {
        g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->IncrementProgress();
        RenderLoadingFrame(0, bNotWait);
    }

    CExoString sScratchDir;
    sScratchDir.Format("SCRATCH:%s\\", "INPROGRESS");
    sScratchDir = g_pExoBase->GetAliasList()->ResolveAlias(sScratchDir, 0xffff, 0);

    CExoString sSaveImagePath = sSavePath + CExoString("\\SaveImage.tga");
    CaptureSaveScreenshot(sSaveImagePath.CStr(), 0x200, 1);

    int nFileCount = 0;
    CExoString sFindPattern;
    CExoString sSacFile;

    if (g_pClientExoApp->m_pGuiManager->GetPanel(0x41)) {
        g_pClientExoApp->m_pGuiManager->GetPanel(0x41)->IncrementProgress();
        RenderLoadingFrame(0, bNotWait);
    }

    sSacFile.Format("SAVE:%s\\save.sac", sSaveDirName.CStr());
    CExoFile sacFile(sSacFile, 0xffff, g_nFileWriteMode, 0, 0);
    if (sacFile.m_hFile == INVALID_HANDLE_VALUE) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }

    if (sacFile.Write(&nFileCount, 4, 1) != 4) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }

    sFindPattern.Format("%s%s", sScratchDir.CStr(), "*");
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(sFindPattern.CStr(), &findData);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (findData.cFileName[0] != '.') {
                sSacFile.Format("SCRATCH:%s\\%s", "INPROGRESS", findData.cFileName);
                nLen = strlen(findData.cFileName) + 1;
                if (sacFile.Write(&nLen, 4, 1) != 4) {
                    g_pSoundSystem->ResumeAudio();
                    return 0;
                }
                if (sacFile.Write(findData.cFileName, nLen, 1) != nLen) {
                    g_pSoundSystem->ResumeAudio();
                    return 0;
                }

                CExoFile srcFile(sSacFile, 0xffff, g_nFileReadMode, 0, 0);
                nLen = srcFile.GetSize();
                char* pBuf = new char[nLen];
                if (srcFile.Read(pBuf, nLen, 1) != nLen) {
                    delete[] pBuf;
                    g_pSoundSystem->ResumeAudio();
                    return 0;
                }
                if (sacFile.Write(&nLen, 4, 1) != 4) {
                    delete[] pBuf;
                    g_pSoundSystem->ResumeAudio();
                    return 0;
                }
                if (sacFile.Write(pBuf, nLen, 1) != nLen) {
                    delete[] pBuf;
                    g_pSoundSystem->ResumeAudio();
                    return 0;
                }
                delete[] pBuf;
                nFileCount++;
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }

    if (!sacFile.Seek(0, 0, 0)) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }
    if (sacFile.Write(&nFileCount, 4, 1) != 4) {
        g_pSoundSystem->ResumeAudio();
        return 0;
    }

    g_pClientExoApp->m_pSaveInfo->SetSaveSlot(m_nCurrentSaveSlot);
    g_pClientExoApp->m_pSaveInfo->CommitSave();
    OnSaveComplete(sSaveDirName.CStr());
    return 1;
}
