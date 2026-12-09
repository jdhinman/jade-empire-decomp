// Function: je_res_00657640
// Address:  0x00657640 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:39:37.740Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657640
/*
 * Notes:
 * CExoResMan::ServiceFromEncapsulatedFile services a resource request from an encapsulated BioWare ERF/MOD/RIM archive in exoresman.cpp. It takes three stack arguments (CExoKeyTableEntry* pEntry, unsigned int nSize, void* pData; ret 0xc) and returns 1 on success or 0 on failure.
 * 
 * If pEntry is null, it returns 0 immediately. Otherwise it obtains the head node pointer from the embedded CExoLinkedList<CExoKeyTable> at this+0x28 and iterates through the registered encapsulated key tables using GetAtPos() and GetNext(pPos). For each non-null table, it compares the 28-bit table identifier bitfield CExoKeyTable::m_nTableId (+0x44) against the 6-bit table index encoded in bits 14..19 of CExoKeyTableEntry::m_nResourceId (+0x8).
 * 
 * When a matching table is located, it opens the underlying CExoPackedFile via pTable->m_pFile (+0x4c)->m_pPackedFile (+0x0) virtual OpenFile() (vtable slot 1, +0x4), records nSize into pEntry->m_nSize (+0x18), and reads nSize bytes via virtual ReadResource(m_nResourceId, pData, nSize, 0) (vtable slot 8, +0x20). If the bytes read do not equal nSize, it logs an error at .\exoresman.cpp line 0x14b4 via g_pExoBase->m_pDebug and returns 0. On full read, it calls MarkResourceServiced(pEntry, 1), invokes virtual CloseFile() (vtable slot 3, +0xc), and returns 1. Under MSVC 7.1 (/O2), placing the 28-bit bitfield on the left of == generates xor / test 0xfffffff and aligns all 88 instructions identically.
 */

class CExoDebug {
public:
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoPackedFile {
public:
    virtual void V0();
    virtual void OpenFile();
    virtual void V2();
    virtual void CloseFile();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual unsigned int ReadResource(unsigned int nId, void* pData, unsigned int nSize, unsigned int nOffset);
};

struct CExoEncapsulatedFile {
    CExoPackedFile* m_pPackedFile;
};

struct CExoKeyTable {
    unsigned char m_pad00[0x44];
    unsigned int m_nTableId : 28;
    unsigned char m_pad48[0x4];
    CExoEncapsulatedFile* m_pFile;
};

struct CExoKeyTableEntry {
    unsigned char m_pad00[0x8];
    union {
        unsigned int m_nResourceId;
        struct {
            unsigned int m_nResIndex : 14;
            unsigned int m_nTableId : 6;
        };
    };
    unsigned char m_pad0C[0xc];
    unsigned int m_nSize;
};

template <typename T>
struct CExoLinkedList {
    void* m_pHead;

    void* GetHeadPos() { return m_pHead; }
    T* GetAtPos(void* pPos);
    T* GetNext(void*& pPos);
};

class CExoResMan {
public:
    unsigned char m_pad00[0x28];
    CExoLinkedList<CExoKeyTable> m_EncapsulatedTables;

    void MarkResourceServiced(CExoKeyTableEntry* pEntry, int bServiced);
    int ServiceFromEncapsulatedFile(CExoKeyTableEntry* pEntry, unsigned int nSize, void* pData);
};

int CExoResMan::ServiceFromEncapsulatedFile(CExoKeyTableEntry* pEntry, unsigned int nSize, void* pData) {
    if (!pEntry) {
        return 0;
    }

    void* pPos = m_EncapsulatedTables.GetHeadPos();
    if (pPos) {
        CExoKeyTable* pTable = m_EncapsulatedTables.GetAtPos(pPos);
        while (pPos) {
            if (pTable && pTable->m_nTableId == pEntry->m_nTableId) {
                pTable->m_pFile->m_pPackedFile->OpenFile();
                pEntry->m_nSize = nSize;
                if (pTable->m_pFile->m_pPackedFile->ReadResource(pEntry->m_nResourceId, pData, nSize, 0) != nSize) {
                    g_pExoBase->m_pDebug->LogError(0x14b4, ".\\exoresman.cpp", "CExoResMan::ServiceFromEncapsulatedFile(): Failed");
                    return 0;
                }
                MarkResourceServiced(pEntry, 1);
                pTable->m_pFile->m_pPackedFile->CloseFile();
                return 1;
            }
            pTable = m_EncapsulatedTables.GetNext(pPos);
        }
    }

    return 0;
}
