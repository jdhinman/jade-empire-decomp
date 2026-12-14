// Function: je_res_00662450
// Address:  0x00662450 (486 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:47:20.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00662450
/*
 * Notes:
 * Builds the resource hash key table from an opened RIM archive's header and directory entries (CExoKeyTable::BuildRimTable, Resource_Scripting.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` (CExoKeyTable*) in ECX and `int bFlag` at [esp+0x4] (`ret 0x4`), returning 1 on success or 0 on failure.
 * 
 * Key Struct Offsets (CExoKeyTable):
 * - +0x00: uint32_t m_bLoaded (set to 1 once key table is allocated, 0 on failure)
 * - +0x04: uint32_t m_nKeyCount (reset to 0 before loading)
 * - +0x18: uint32_t m_nTableSize (hash bucket count)
 * - +0x1c: void* m_pKeys (hash table storage returned by AllocateKeyTable at 0x00661820)
 * - +0x44: uint32_t m_nTableID (10-bit archive table index packed into bits 20..29 of each ResID)
 * - +0x48: uint32_t m_nFileType (cleared to 0 on failure)
 * - +0x4c: CExoPackedFile** m_ppPackedFile (indirect handle to the RIM reader; header pointer at (*m_ppPackedFile)+0x30)
 * 
 * Algorithm & Edge Cases:
 * 1. Calls (*m_ppPackedFile)->LoadHeader() via vtable slot +0x34 and checks that m_pHeader is non-null and m_nEntryCount (+0x0c) > 0; otherwise tears down *m_ppPackedFile and m_ppPackedFile and returns 0.
 * 2. Computes hash table size as (uint32_t)(count * 1.1f) when count > 256, else (uint32_t)(count * 1.5f), and bumps even non-zero sizes by +1 so the bucket count is odd.
 * 3. Allocates the key table; on allocation failure cleans up the packed file handle, clears m_nTableSize/m_ppPackedFile/m_nFileType, and returns 0.
 * 4. Iterates through each 32-byte CRimEntry at m_pHeader + m_nEntryOffset (+0x10) + i*0x20, copies its 16-byte ResRef name via 0x00655060, tags entry.m_nID with the RIM flag bit 30 (0x40000000) and 10-bit m_nTableID, and inserts the key via AddKey (0x00661530).
 * 
 * Codegen Notes:
 * - Uses an inline CExoPackedFile::GetRimEntry(uint32_t) accessor to match MSVC 7.1's exact loop register coloring and offset addition order, plus `/GS` stack cookie protection due to the 16-byte char array in CExoResRef/CRimEntry.
 */

#include "je_common.h"

class CExoResRef {
public:
    char m_resRef[16];
    CExoResRef();
    CExoResRef AssignFromString(const char* pszName);
};

struct CRimEntry {
    char m_szResRef[16];
    uint32_t m_nType;
    uint32_t m_nID;
    uint32_t m_nOffset;
    uint32_t m_nSize;
};

struct CRimHeader {
    uint32_t m_nFileType;
    uint32_t m_nFileVersion;
    uint32_t m_nReserved;
    uint32_t m_nEntryCount;
    uint32_t m_nEntryOffset;
};

class CExoPackedFile {
public:
    virtual ~CExoPackedFile();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void LoadHeader();

    unsigned char m_pad04[0x2C];
    CRimHeader* m_pHeader;

    CRimEntry GetRimEntry(uint32_t i) {
        return *(CRimEntry*)((char*)m_pHeader + (m_pHeader->m_nEntryOffset + i * sizeof(CRimEntry)));
    }
};

class CExoKeyTable {
public:
    uint32_t m_bLoaded;
    uint32_t m_nKeyCount;
    unsigned char m_pad08[0x10];
    uint32_t m_nTableSize;
    void* m_pKeys;
    unsigned char m_pad20[0x24];
    uint32_t m_nTableID;
    uint32_t m_nFileType;
    CExoPackedFile** m_ppPackedFile;

    void* AllocateKeyTable(uint32_t nSize);
    void AddKey(CExoResRef* pResRef, uint32_t nType, uint32_t nID, int bFlag);
    int BuildRimTable(int bFlag);
};

int CExoKeyTable::BuildRimTable(int bFlag) {
    CExoResRef resRef;
    (*m_ppPackedFile)->LoadHeader();
    m_nKeyCount = 0;

    CRimHeader* pHeader = (*m_ppPackedFile)->m_pHeader;
    if (pHeader != 0 && pHeader->m_nEntryCount > 0) {
        if (pHeader->m_nEntryCount > 256) {
            m_nTableSize = (uint32_t)(pHeader->m_nEntryCount * 1.1f);
        } else {
            m_nTableSize = (uint32_t)(pHeader->m_nEntryCount * 1.5f);
        }

        if (m_nTableSize != 0 && m_nTableSize == (m_nTableSize / 2) * 2) {
            m_nTableSize++;
        }

        m_pKeys = AllocateKeyTable(m_nTableSize);
        if (m_pKeys == 0) {
            m_bLoaded = 0;
            if (*m_ppPackedFile != 0) {
                delete *m_ppPackedFile;
            }
            delete m_ppPackedFile;
            m_nTableSize = 0;
            m_ppPackedFile = 0;
            m_nFileType = 0;
            return 0;
        }

        m_bLoaded = 1;
        for (uint32_t i = 0; i < pHeader->m_nEntryCount; i++) {
            CRimEntry entry = (*m_ppPackedFile)->GetRimEntry(i);
            resRef.AssignFromString(entry.m_szResRef);
            entry.m_nID = (((m_nTableID & 0x3FF) | 0x400) << 20) | (entry.m_nID & 0xFFFFF);
            AddKey(&resRef, entry.m_nType, entry.m_nID, bFlag);
        }
        return 1;
    }

    m_bLoaded = 0;
    if (*m_ppPackedFile != 0) {
        delete *m_ppPackedFile;
    }
    delete m_ppPackedFile;
    m_ppPackedFile = 0;
    m_nFileType = 0;
    return 0;
}
