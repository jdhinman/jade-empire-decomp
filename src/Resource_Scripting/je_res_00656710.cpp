// Function: je_res_00656710
// Address:  0x00656710 (684 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T21:58:01.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656710
/*
 * Notes:
 * CExoResMan::ReadResourceFromDir loads raw resource bytes from a loose directory registered in the resource manager directory list at offset 0x1c. After verifying that both the key entry pointer and its attached CRes pointer at offset 0x14 are non-null, it walks the directory list comparing the 6-bit directory index encoded in bits 14..19 of the key flags (offset 0x8) against the 28-bit directory ID at offset 0x44 of each CDirEntry. When a matching directory entry is found, it queries the resource filename via CRes::GetFileName, concatenates the directory path (offset 0x2c), a path separator, and the filename into a full path CExoString, and opens a CExoFile using the resource type word at offset 0x1a. If allocation succeeds and the file handle at offset 0x4 is valid (not -1), it records nSize into key offset 0x18, reads nSize bytes into pBuf, deletes the CExoFile, asserts through the engine logger if fewer bytes were read than requested, and returns 1.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
};

struct CRes {
    uint8_t m_pad[0x1a];
    uint16_t m_wType1a;
    void GetFileName(CExoString* pOut);
};

struct CKeyEntry {
    uint32_t m_n00;
    uint32_t m_n04;
    uint32_t m_nFlags;
    uint32_t m_n0c;
    uint32_t m_n10;
    CRes* m_pRes;
    int32_t m_nSize18;
};

struct CDirEntry {
    uint8_t m_pad0[0x2c];
    CExoString m_sPath2c;
    uint8_t m_pad1[0x44 - 0x38];
    uint32_t m_nIdRaw;
};

struct CListNode {};

struct CDirList {
    CListNode* m_pHead;
    CDirEntry* GetAtPos(CListNode* pPos);
    CDirEntry* GetNext(CListNode*& pPos);
};

extern const char* g_szReadMode;

struct CExoFile {
    uint32_t m_n00;
    int32_t m_nHandle;
    uint8_t m_pad[0x1c - 0x08];
    CExoFile(const CExoString& sPath, uint16_t wType, const char* szMode, int32_t a, int32_t b);
    ~CExoFile();
    int32_t Read(void* pBuf, int32_t nSize, int32_t nCount);
};

struct CExoResMan {
    uint8_t m_pad0[0x1c];
    CDirList m_dirList;

    int32_t ReadResourceFromDir(CKeyEntry* pKey, int32_t nSize, void* pBuf);
};

int32_t CExoResMan::ReadResourceFromDir(CKeyEntry* pKey, int32_t nSize, void* pBuf) {
    CExoString sFullPath;
    CExoString sFileName;

    if (pKey == 0) {
        return 0;
    }
    if (pKey->m_pRes == 0) {
        return 0;
    }

    CListNode* pPos = m_dirList.m_pHead;
    CDirEntry* pDir = (pPos != 0) ? m_dirList.GetAtPos(pPos) : 0;
    while (pPos != 0) {
        if (pDir != 0 && (((((pKey->m_nFlags >> 14) & 0x3f) ^ pDir->m_nIdRaw) & 0x0fffffff) == 0)) {
            pKey->m_pRes->GetFileName(&sFileName);
            {
                CExoString sSep("\\");
                sFullPath = pDir->m_sPath2c + sSep + sFileName;
            }

            CExoFile* pFile = new CExoFile(sFullPath, pKey->m_pRes->m_wType1a, g_szReadMode, 1, 0);
            if (pFile != 0) {
                if (pFile->m_nHandle == -1) {
                    delete pFile;
                    return 0;
                }
                pKey->m_nSize18 = nSize;
                int32_t nRead = pFile->Read(pBuf, nSize, 1);
                delete pFile;
                if (nRead != nSize) {
                    g_pLogHolder->m_pLog->Assert(0x1475, "ExoResMan.cpp", "Read mismatch");
                }
                return 1;
            }
            return 0;
        }
        pDir = m_dirList.GetNext(pPos);
    }

    return 0;
}
