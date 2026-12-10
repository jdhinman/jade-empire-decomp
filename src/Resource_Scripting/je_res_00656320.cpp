// Function: je_res_00656320
// Address:  0x00656320 (402 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:35:11.884Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656320
/*
 * Notes:
 * CExoResMan::ServiceFromEncapsulatedFile (0x00656320, 402 B) in exoresman.cpp (Resource_Scripting.cpp) loads a resource from a mounted ERF/RIM encapsulated archive in CExoResMan's encapsulated key-table list, either asynchronously or synchronously.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EBX): CExoResMan* resource manager; +0x28: CExoKeyTableList m_encapList; +0x5c: void* m_pAsyncFileHandle.
 * - pRes (CRes*, [esp+4] -> ESI): resource object (+0x08 m_nResId, +0x0c m_nFlags bit 2 = already serviced, +0x10 m_pData, +0x18 m_nSize, vtable +0x14 OnResourceServiced).
 * - bAsync (int, [esp+8]): non-zero initiates an async read via ReadResourceAsync; zero performs a synchronous read and immediately marks the resource serviced.
 * - CExoKeyTable +0x44: 28-bit bitfield m_nTableId matched against (pRes->m_nResId >> 14) & 0x3f; +0x4c: CExoPackedFileHolder* -> CExoPackedFile* (vtable +0x04 OpenFile, +0x0c CloseFile, +0x10 GetAsyncFileHandle, +0x14 GetResourceSize, +0x20 ReadResource, +0x24 ReadResourceAsync).
 * 
 * Algorithm & Side Effects:
 * - Rejects NULL pRes or already-serviced resources (bit 0x4 set -> assertion at exoresman.cpp:0x1161, returns 0).
 * - Walks m_encapList via GetHeadPos/GetAtPos/GetNext until finding the CExoKeyTable whose 28-bit m_nTableId matches bits 14..19 of m_nResId.
 * - Opens the archive, queries GetResourceSize(m_nResId & 0x3fff), stores pRes->m_nSize, and allocates pRes->m_pData via AllocateResourceMemory (0x00655d00); on failure closes the archive and returns 0.
 * - In async mode, caches m_pAsyncFileHandle, dispatches ReadResourceAsync, and returns 1. In sync mode, reads all nSize bytes (asserting at exoresman.cpp:0x11c6 on short read), closes the archive, sets flag 0x4, and returns pRes->OnResourceServiced().
 * 
 * Compiler Codegen & Modding Notes:
 * - Nesting the if (bAsync) / else service blocks directly inside the while-loop match check with early-return CloseFile() blocks lets MSVC 7.1 tail-merge the AllocateResourceMemory failure path and emit exact bitfield xor/test 0xfffffff across all 162 instructions.
 * - Modders adding custom ERF/MOD override archives can hook this method or trace m_encapList traversal priority.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CExoPackedFile {
public:
    virtual void Pad00() = 0;
    virtual void OpenFile() = 0;
    virtual void Pad02() = 0;
    virtual void CloseFile() = 0;
    virtual void* GetAsyncFileHandle() = 0;
    virtual unsigned long GetResourceSize(unsigned long nLocalId) = 0;
    virtual void Pad06() = 0;
    virtual void Pad07() = 0;
    virtual unsigned long ReadResource(unsigned long nResId, void* pData, unsigned long nSize, unsigned long nOffset) = 0;
    virtual void ReadResourceAsync(unsigned long nResId, void* pData, unsigned long nSize, unsigned long nOffset) = 0;
};

struct CExoPackedFileHolder {
    CExoPackedFile* m_pFile;
};

struct CExoKeyTable {
    unsigned char m_pad00[0x44];
    unsigned int m_nTableId : 28;
    unsigned int m_nTableFlags : 4;
    unsigned char m_pad48[0x4];
    CExoPackedFileHolder* m_pFileHolder;
};

struct CExoLinkedListNode;

class CExoKeyTableList {
public:
    CExoLinkedListNode* m_pHead;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    CExoKeyTable* GetAtPos(CExoLinkedListNode* pNode);
    CExoKeyTable* GetNext(CExoLinkedListNode*& pNode);
};

class CRes {
public:
    virtual void Pad00() = 0;
    virtual void Pad01() = 0;
    virtual void Pad02() = 0;
    virtual void Pad03() = 0;
    virtual void Pad04() = 0;
    virtual int OnResourceServiced() = 0;

    unsigned char m_pad04[0x4];
    unsigned long m_nResId;
    unsigned int m_nFlags;
    void* m_pData;
    unsigned char m_pad14[0x4];
    unsigned long m_nSize;
};

class CExoResMan {
public:
    unsigned char m_pad00[0x28];
    CExoKeyTableList m_encapList;
    unsigned char m_pad2c[0x30];
    void* m_pAsyncFileHandle;

    int AllocateResourceMemory(CRes* pRes);
    int ServiceFromEncapsulatedFile(CRes* pRes, int bAsync);
};

int CExoResMan::ServiceFromEncapsulatedFile(CRes* pRes, int bAsync) {
    if (pRes == 0) {
        return 0;
    }
    if ((pRes->m_nFlags & 4) != 0) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x1161, ".\\exoresman.cpp", 0);
        return 0;
    }

    CExoLinkedListNode* pPos = m_encapList.GetHeadPos();
    if (pPos != 0) {
        CExoKeyTable* pTable = m_encapList.GetAtPos(pPos);
        while (pPos != 0) {
            if (pTable != 0 && pTable->m_nTableId == ((pRes->m_nResId >> 14) & 0x3f)) {
                if (bAsync != 0) {
                    pTable->m_pFileHolder->m_pFile->OpenFile();
                    unsigned long nSize = pTable->m_pFileHolder->m_pFile->GetResourceSize(pRes->m_nResId & 0x3fff);
                    pRes->m_nSize = nSize;
                    if (!AllocateResourceMemory(pRes)) {
                        pTable->m_pFileHolder->m_pFile->CloseFile();
                        return 0;
                    }
                    m_pAsyncFileHandle = pTable->m_pFileHolder->m_pFile->GetAsyncFileHandle();
                    pTable->m_pFileHolder->m_pFile->ReadResourceAsync(pRes->m_nResId, pRes->m_pData, nSize, 0);
                    return 1;
                } else {
                    pTable->m_pFileHolder->m_pFile->OpenFile();
                    unsigned long nSize = pTable->m_pFileHolder->m_pFile->GetResourceSize(pRes->m_nResId & 0x3fff);
                    pRes->m_nSize = nSize;
                    if (!AllocateResourceMemory(pRes)) {
                        pTable->m_pFileHolder->m_pFile->CloseFile();
                        return 0;
                    }
                    if (pTable->m_pFileHolder->m_pFile->ReadResource(pRes->m_nResId, pRes->m_pData, nSize, 0) != nSize) {
                        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x11c6, ".\\exoresman.cpp", "CExoResMan::ServiceFromEncapsulatedFile(): Failed to read resource");
                        pTable->m_pFileHolder->m_pFile->CloseFile();
                        return 0;
                    }
                    pTable->m_pFileHolder->m_pFile->CloseFile();
                    pRes->m_nFlags |= 4;
                    return pRes->OnResourceServiced();
                }
            }
            pTable = m_encapList.GetNext(pPos);
        }
    }
    return 0;
}
