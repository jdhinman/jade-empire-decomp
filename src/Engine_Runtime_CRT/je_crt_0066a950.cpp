// Function: je_crt_0066a950
// Address:  0x0066a950 (1813 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:49:02.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a950
/*
 * Notes:
 * CSoundManager::LoadSoundCueList() (Engine_Runtime_CRT / audio resource subsystem) parses the text-formatted SOUND:cuesheet manifest and populates the engine's sound bank and sound cue tables.
 * 
 * Parameters & Key Struct Offsets:
 * - Implicit this pointer (ECX) points to CSoundManager.
 * - +0x2b0: CSoundCue* m_pSoundCues (allocated array, 0x3c bytes per cue; fields: +0x00 m_nHandle initialized to -1, +0x04 m_nCueId, +0x08 m_nBankIndex, +0x1c m_nField1C, +0x28 CExoString m_sName, +0x34/+0x38 zeroed flags).
 * - +0x2b4: unsigned int m_nSoundCueCount.
 * - +0x2b8: CSoundBankEntry* m_pSoundBankEntries (0x24 bytes per entry; +0x04 m_nIndex, +0x08 CSoundBankNode* m_pNode with +0x20 m_nBankData, +0x10 CExoString m_sName).
 * - +0x2bc: CSoundBank* m_pSoundBanks (0x24 bytes per bank; +0x00 m_nBankData, +0x0c CExoString m_sName).
 * - +0x2c4 / +0x2c8: unsigned int m_nSoundBankCount and m_nSoundBankCap.
 * 
 * Algorithm & Side Effects:
 * 1. Opens "SOUND:cuesheet" via CExoFile(const CExoString&, 0xa, g_dwOpenReadMode, 0, 0), validates the file handle (m_hFile != -1) and nonzero byte size, allocates a raw read buffer, and reads the full file.
 * 2. Tokenizes lines on '\r' via strtok: reads the bank count, allocates m_pSoundBanks and m_pSoundBankEntries arrays, then iterates while (pTok && i < m_nSoundBankCount) advancing each token by +1 past '\n' to assign names to both the entry and bank objects, link each entry's node bank data from the corresponding bank, and store its index.
 * 3. Reads the cue count line, allocates m_pSoundCues, zero-fills the entire cue array with memset (overwriting default-constructed cue fields), then parses comma/CR-delimited rows (bank index, cue name, cue ID), populating each CSoundCue and registering it into m_pSoundBankEntries[bankIndex].AddCue(&m_pSoundCues[j]).
 * 4. On any failure, logs "LoadSoundCueList FAIL: Line:%i\n" with the source line number, deletes the open CExoFile and read buffer as appropriate, and returns 0; on success, frees both and returns 1.
 * 
 * Edge Cases & Codegen Notes:
 * - Token checks advance the strtok result by 1 before testing for NULL (preserving the original line-skipping idiom).
 * - Compiled under MSVC 7.1 /O2 /G7 with 9 C++ EH unwind states (local CExoString, CExoFile allocation/temp argument cleanup, three operator new[] array allocations, and two temporary CExoString assignments in the bank loop).
 * - Using while (pTok && i < m_nSoundBankCount) keeps the first loop top-tested and allows the compiler to hoist the shared strtok(0, szCR) push setup across the loop exit; signed loop indices i/j match the loop-2 base/index addressing order, and pointer-arg SetName(&CExoString(pTok)) plus local pNode->SetBankData reproduce the exact Pentium 4 address calculation and load scheduling.
 */

#include <stdlib.h>
#include <string.h>

extern "C" void __cdecl DebugPrint(const char* szFmt, ...);
extern unsigned int g_dwOpenReadMode;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* szText);
};

struct CExoFile {
    unsigned int m_nField00;
    int m_hFile;
    unsigned char m_pad08[0x14];

    CExoFile(const CExoString& sName, int nType, unsigned int dwMode, int nArg4, int nArg5);
    ~CExoFile();

    unsigned int GetSize();
    unsigned int Read(void* pBuf, unsigned int nElemSize, unsigned int nCount);
};

struct CSoundBank {
    int m_nBankData;
    unsigned char m_pad04[0x08];
    CExoString m_sName;
    unsigned char m_pad18[0x0c];

    CSoundBank();
    ~CSoundBank();
    void SetName(const CExoString* pName) { m_sName = *pName; }
};

struct CSoundCue {
    int m_nHandle;                  // +0x00
    int m_nCueId;                   // +0x04
    int m_nBankIndex;               // +0x08
    unsigned char m_pad0C[0x10];    // +0x0c..+0x1b
    int m_nField1C;                 // +0x1c
    unsigned char m_pad20[0x08];    // +0x20..+0x27
    CExoString m_sName;             // +0x28..+0x33
    int m_nField34;                 // +0x34
    int m_nField38;                 // +0x38

    CSoundCue();
    ~CSoundCue();
};

struct CSoundBankNode {
    unsigned char m_pad00[0x20];
    int m_nBankData;
    void SetBankData(int d) { m_nBankData = d; }
};

struct CSoundBankEntry {
    unsigned int m_nField00;
    unsigned int m_nIndex;          // +0x04
    CSoundBankNode* m_pNode;        // +0x08
    unsigned int m_nField0C;
    CExoString m_sName;             // +0x10..+0x1b
    unsigned char m_pad1C[0x08];

    CSoundBankEntry();
    ~CSoundBankEntry();

    void AddCue(CSoundCue* pCue);
    void SetName(const CExoString* pName) { m_sName = *pName; }
};

struct CSoundManager {
    unsigned char m_pad00[0x2b0];
    CSoundCue* m_pSoundCues;                // +0x2b0
    unsigned int m_nSoundCueCount;          // +0x2b4
    CSoundBankEntry* m_pSoundBankEntries;   // +0x2b8
    CSoundBank* m_pSoundBanks;              // +0x2bc
    unsigned int m_nField2C0;               // +0x2c0
    unsigned int m_nSoundBankCount;         // +0x2c4
    unsigned int m_nSoundBankCap;           // +0x2c8

    int LoadSoundCueList();
};

int CSoundManager::LoadSoundCueList() {
    char szComma[2];
    char szCR[2];
    szComma[0] = ',';
    szComma[1] = '\0';
    szCR[0] = '\r';
    szCR[1] = '\0';

    CExoString sUnused;

    CExoFile* pFile = new CExoFile("SOUND:cuesheet", 0xa, g_dwOpenReadMode, 0, 0);
    if (!pFile) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x477);
        return 0;
    }
    if (pFile->m_hFile == -1) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x478);
        delete pFile;
        return 0;
    }

    unsigned int nSize = pFile->GetSize();
    if (nSize == 0) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x47b);
        delete pFile;
        return 0;
    }

    char* pBuf = new char[nSize];
    if (!pBuf) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x47f);
        delete pFile;
        return 0;
    }

    if (pFile->Read(pBuf, 1, nSize) != nSize) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x482);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    char* pTok = strtok(pBuf, szCR);
    if (!pTok) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x486);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    m_nSoundBankCount = atoi(pTok);
    if (m_nSoundBankCount == 0) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x488);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    m_nSoundBankCap = m_nSoundBankCount;
    m_pSoundBanks = new CSoundBank[m_nSoundBankCount];
    if (!m_pSoundBanks) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x48d);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    m_pSoundBankEntries = new CSoundBankEntry[m_nSoundBankCount];
    if (!m_pSoundBankEntries) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x493);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    int i = 0;
    while (pTok && i < m_nSoundBankCount) {
        pTok = strtok(0, szCR) + 1;
        if (!pTok) {
            DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x49a);
            delete pFile;
            delete[] pBuf;
            return 0;
        }
        m_pSoundBankEntries[i].SetName(&CExoString(pTok));
        m_pSoundBanks[i].SetName(&CExoString(pTok));
        CSoundBankNode* pNode = m_pSoundBankEntries[i].m_pNode;
        pNode->SetBankData(m_pSoundBanks[i].m_nBankData);
        m_pSoundBankEntries[i].m_nIndex = i;
        i++;
    }

    char* szCueCount = strtok(0, szCR) + 1;
    if (!szCueCount) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x4af);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    m_nSoundCueCount = atoi(szCueCount);
    if (m_nSoundCueCount == 0) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x4b1);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    int j = 0;
    m_pSoundCues = new CSoundCue[m_nSoundCueCount];
    if (!m_pSoundCues) {
        DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x4b9);
        delete pFile;
        delete[] pBuf;
        return 0;
    }

    memset(m_pSoundCues, 0, sizeof(CSoundCue) * m_nSoundCueCount);

    char* szBankIdx = strtok(0, szComma);
    while (szBankIdx && j < m_nSoundCueCount) {
        szBankIdx++;
        atoi(szBankIdx);
        char* szCueName = strtok(0, szComma);
        if (!szCueName) {
            DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x4ce);
            delete pFile;
            delete[] pBuf;
            return 0;
        }
        char* szCueId = strtok(0, szCR);
        if (!szCueId) {
            DebugPrint("LoadSoundCueList FAIL: Line:%i\n", 0x4d1);
            delete pFile;
            delete[] pBuf;
            return 0;
        }

        m_pSoundCues[j].m_sName = szCueName;
        m_pSoundCues[j].m_nBankIndex = atoi(szBankIdx);
        m_pSoundCues[j].m_nCueId = atoi(szCueId);
        m_pSoundCues[j].m_nField34 = 0;
        m_pSoundCues[j].m_nField38 = 0;
        m_pSoundCues[j].m_nHandle = -1;
        m_pSoundCues[j].m_nField1C = 0;
        m_pSoundBankEntries[m_pSoundCues[j].m_nBankIndex].AddCue(&m_pSoundCues[j]);

        j++;
        if (j < m_nSoundCueCount) {
            szBankIdx = strtok(0, szComma);
        }
    }

    delete pFile;
    delete[] pBuf;
    return 1;
}
