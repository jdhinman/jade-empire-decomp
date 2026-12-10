// Function: je_res_00655fb0
// Address:  0x00655fb0 (868 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:25:38.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655fb0
/*
 * Notes:
 * CExoResMan::ServiceFromDirectory(CExoRes* pRes, int bAsync) (0x00655fb0, 868 bytes, __thiscall, ret 0x8, .\exoresman.cpp) services a resource request directly from an unpacked directory key table, supporting both synchronous and asynchronous file reads.
 * 
 * Key struct layouts and fields:
 * - CExoResMan: +0x1c m_dirList (CExoDirectoryList linked list of CExoDirectoryTable*), +0x5c m_pAsyncFile (active CExoFile* when bAsync != 0).
 * - CExoRes: +0x08 bitfield m_nTableIdx (6 bits at bits 14..19), +0x0c m_nFlags (bit 2 = 0x4 indicates already serviced), +0x10 m_pData (allocated buffer), +0x14 m_pKeyEntry (CExoKeyTableEntry* with uint16_t m_nResType at +0x1a), +0x18 m_nSize (file byte size), vtable +0x14 OnResourceServiced().
 * - CExoDirectoryTable: +0x2c m_sDirPath (CExoString), +0x44 bitfield m_nTableIdx (28 bits at bits 0..27).
 * - CExoFile (0x1c bytes): +0x04 m_hFile (-1 on open failure), ctor(path, resType, g_nFileReadFlags, 1, 0).
 * 
 * Algorithm and side effects:
 * 1. Validates pRes != 0, verifies (pRes->m_nFlags & 4) == 0 (logging line 0x10b7 in .\exoresman.cpp on failure), and verifies pRes->m_pKeyEntry != 0 (logging line 0x10c2 on failure).
 * 2. Iterates m_dirList via GetAtPos/GetNext until finding a non-null CExoDirectoryTable whose 28-bit m_nTableIdx matches pRes's 6-bit m_nTableIdx.
 * 3. Queries the filename from pRes->m_pKeyEntry->GetFileName(&sFileName), builds sFullPath = pDirTable->m_sDirPath + "\\" + sFileName, and opens a new CExoFile.
 * 4. Validates pFile != 0, m_hFile != -1, nFileSize = pFile->GetSize() != 0 (storing pRes->m_nSize), and AllocateResourceBuffer(pRes) != 0, deleting pFile and returning 0 on any failure.
 * 5. If bAsync != 0, stores m_pAsyncFile = pFile, initiates pFile->ReadAsync(pRes->m_pData, nFileSize, 1), and returns 1.
 * 6. Otherwise synchronously reads nFileSize bytes via pFile->Read, deletes pFile, logs line 0x1135 if nBytesRead != nFileSize, sets bit 0x4 on pRes->m_nFlags, and returns pRes->OnResourceServiced().
 * 
 * Compiler codegen notes:
 * Placing the 28-bit bitfield on the LHS (pDirTable->m_nTableIdx == pRes->m_nTableIdx) emits MSVC 7.1's exact xor+test 0xfffffff sequence; using implicit "\\" conversion in operator+ and separate if checks for m_hFile == -1 and nFileSize == 0 match all 256 instructions and 22 stack slots with stack_delta=0.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szText);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    CExoStringLocal operator+(const CExoStringLocal& rhs) const;
};

class CDebugLog {
public:
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CDebugLog* m_pDebugLog;
};

extern CExoBase* g_pExoBase;
extern uint32_t g_nFileReadFlags;

class CExoKeyTableEntry {
public:
    uint8_t m_nPad00[0x1a];
    uint16_t m_nResType;

    void GetFileName(CExoStringLocal* pOut);
};

class CExoRes {
public:
    int m_nPad04;
    uint32_t m_nPadBits : 14;
    uint32_t m_nTableIdx : 6;
    uint32_t m_nFlags;
    void* m_pData;
    CExoKeyTableEntry* m_pKeyEntry;
    uint32_t m_nSize;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual int OnResourceServiced();
};

class CExoDirectoryTable {
public:
    int m_nPad00[11];
    CExoStringLocal m_sDirPath;
    int m_nPad38[3];
    uint32_t m_nTableIdx : 28;
};

struct CExoLinkedListNode {
    int m_nDummy;
};

class CExoDirectoryList {
public:
    CExoLinkedListNode* m_pHead;

    CExoDirectoryTable* GetAtPos(CExoLinkedListNode* pNode);
    CExoDirectoryTable* GetNext(CExoLinkedListNode** ppNode);
};

class CExoFile {
public:
    int m_nPad00;
    int m_hFile;
    int m_nPad08[5];

    CExoFile(CExoStringLocal* pPath, uint16_t nResType, uint32_t nFlags, int bArg4, int bArg5);
    ~CExoFile();

    uint32_t GetSize();
    void ReadAsync(void* pBuffer, uint32_t nSize, int bFlag);
    uint32_t Read(void* pBuffer, uint32_t nSize, int bFlag);
};

class CExoResMan {
public:
    int m_nPad00[7];
    CExoDirectoryList m_dirList;
    int m_nPad20[15];
    CExoFile* m_pAsyncFile;

    int AllocateResourceBuffer(CExoRes* pRes);
    int ServiceFromDirectory(CExoRes* pRes, int bAsync);
};

int CExoResMan::ServiceFromDirectory(CExoRes* pRes, int bAsync) {
    CExoStringLocal sFullPath;
    CExoStringLocal sFileName;

    if (pRes == 0) {
        return 0;
    }

    if ((pRes->m_nFlags & 4) != 0) {
        g_pExoBase->m_pDebugLog->LogError(0x10b7, ".\\exoresman.cpp", 0);
        return 0;
    }

    if (pRes->m_pKeyEntry == 0) {
        g_pExoBase->m_pDebugLog->LogError(0x10c2, ".\\exoresman.cpp", 0);
        return 0;
    }

    CExoLinkedListNode* pNode = m_dirList.m_pHead;
    if (pNode != 0) {
        CExoDirectoryTable* pDirTable = m_dirList.GetAtPos(pNode);
        while (pNode != 0) {
            if (pDirTable != 0 && pDirTable->m_nTableIdx == pRes->m_nTableIdx) {
                pRes->m_pKeyEntry->GetFileName(&sFileName);
                sFullPath = pDirTable->m_sDirPath + "\\" + sFileName;

                CExoFile* pFile = new CExoFile(&sFullPath, pRes->m_pKeyEntry->m_nResType, g_nFileReadFlags, 1, 0);
                if (pFile == 0) {
                    return 0;
                }

                if (pFile->m_hFile == -1) {
                    delete pFile;
                    return 0;
                }
                uint32_t nFileSize = pFile->GetSize();
                pRes->m_nSize = nFileSize;
                if (nFileSize == 0) {
                    delete pFile;
                    return 0;
                }

                if (AllocateResourceBuffer(pRes) == 0) {
                    delete pFile;
                    return 0;
                }

                if (bAsync != 0) {
                    m_pAsyncFile = pFile;
                    pFile->ReadAsync(pRes->m_pData, nFileSize, 1);
                    return 1;
                }

                uint32_t nBytesRead = pFile->Read(pRes->m_pData, nFileSize, 1);
                delete pFile;

                if (nBytesRead != nFileSize) {
                    g_pExoBase->m_pDebugLog->LogError(0x1135, ".\\exoresman.cpp", "CExoResMan::ServiceFromDirectory(): Failed to read entire file");
                }

                pRes->m_nFlags |= 4;
                return pRes->OnResourceServiced();
            }
            pDirTable = m_dirList.GetNext(&pNode);
        }
    }

    return 0;
}
