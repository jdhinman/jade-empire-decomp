// Function: je_res_006569c0
// Address:  0x006569c0 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:54:22.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006569c0
/*
 * Notes:
 * Implements `CExoResManInternal::ServiceFromEncapsulatedFile(CExoKeyTableEntry* pEntry, uint32_t nSize, void* pBuffer)` in the Aurora resource manager (`.\\exoresman.cpp`, line 5373 / `0x14fd`, `Resource_Scripting.cpp`, `__thiscall`, `ret 0xc`).
 * 
 * Parameters & key structs:
 * - `this` (`ECX`): `CExoResManInternal` holding `CExoLinkedList<CExoKeyTable*> m_lstEncapsulatedTables` at `+0x34` (`GetAtPos` at `0x00654b90`, `GetNext` at `0x00654bc0`).
 * - `pEntry`: `CExoKeyTableEntry*` containing packed 32-bit resource ID at `+0x08` (`m_nResIndex : 14`, `m_nTableIndex : 6`) and byte size `m_nSize` at `+0x18`.
 * - `nSize`, `pBuffer`: Expected resource size and destination buffer.
 * - `CExoKeyTable`: holds 28-bit bitfield `uint32_t m_nTableID : 28` at `+0x44` and `CExoPackedFileHandle* m_pFileHandle` at `+0x4c` (dereferenced twice to `CExoPackedFile*` with virtual `SeekResource` at `+0x14` and `ReadResource` at `+0x20`).
 * 
 * Algorithm & side effects:
 * 1. Returns `0` if `pEntry == NULL`.
 * 2. Walks `m_lstEncapsulatedTables` from `GetHeadPos()`, calling `GetAtPos(pPos)` and advancing with `GetNext(pPos)`.
 * 3. For each non-null `pTable` where `pTable->m_nTableID == pEntry->m_nTableIndex`:
 *    - Seeks to `pEntry->m_nResIndex` (`m_nRawID & 0x3fff`), stores `pEntry->m_nSize = nSize`, and calls `PrepareResourceEntry(pEntry)` (`0x00655d00`); returns `0` if preparation fails.
 *    - Reads `nSize` bytes via `ReadResource(pEntry->m_nRawID, pBuffer, nSize, 0)`. If fewer bytes are returned, asserts `exoresman.cpp:0x14fd` (`0x005a3290`) and returns `0`; otherwise returns `1`.
 * 4. Returns `0` if no matching table is found.
 * 
 * Compiler codegen notes:
 * - Placing the 28-bit unsigned bitfield `pTable->m_nTableID` on the LHS of `==` triggers MSVC 7.1's `xor eax, DWORD PTR [esi+0x44]; test eax, 0xfffffff; je` peephole, matching all 88 instructions verbatim.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoPackedFile {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void SeekResource(uint32_t nResIndex);                                     // +0x14 (slot 5)
    virtual void V6();
    virtual void V7();
    virtual uint32_t ReadResource(uint32_t nResID, void* pBuf, uint32_t nSize, int nFlag); // +0x20 (slot 8)
};

struct CExoPackedFileHandle {
    CExoPackedFile* m_pFile;
};

struct CExoKeyTable {
    uint8_t m_aPad00[0x44];
    uint32_t m_nTableID : 28;             // +0x44
    uint32_t m_nTableFlags : 4;
    uint32_t m_nPad48;
    CExoPackedFileHandle* m_pFileHandle;  // +0x4c
};

struct CExoLinkedListNode;

template <typename T>
struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    T GetAtPos(CExoLinkedListNode* pPos);
    T GetNext(CExoLinkedListNode*& rpPos);
};

struct CExoKeyTableEntry {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    union {
        uint32_t m_nRawID;
        struct {
            uint32_t m_nResIndex : 14;
            uint32_t m_nTableIndex : 6;
            uint32_t m_nExtra : 12;
        };
    };                       // +0x08
    uint8_t m_aPad0C[0x0c];
    uint32_t m_nSize;        // +0x18
};

struct CExoResManInternal {
    uint8_t m_aPad00[0x34];
    CExoLinkedList<CExoKeyTable*> m_lstEncapsulatedTables; // +0x34

    int PrepareResourceEntry(CExoKeyTableEntry* pEntry);
    int ServiceFromEncapsulatedFile(CExoKeyTableEntry* pEntry, uint32_t nSize, void* pBuffer);
};

int CExoResManInternal::ServiceFromEncapsulatedFile(CExoKeyTableEntry* pEntry, uint32_t nSize, void* pBuffer)
{
    if (!pEntry) {
        return 0;
    }

    CExoLinkedListNode* pPos = m_lstEncapsulatedTables.GetHeadPos();
    if (pPos) {
        CExoKeyTable* pTable = m_lstEncapsulatedTables.GetAtPos(pPos);
        while (pPos) {
            if (pTable && pTable->m_nTableID == pEntry->m_nTableIndex) {
                pTable->m_pFileHandle->m_pFile->SeekResource(pEntry->m_nResIndex);
                pEntry->m_nSize = nSize;
                if (!PrepareResourceEntry(pEntry)) {
                    return 0;
                }
                if (pTable->m_pFileHandle->m_pFile->ReadResource(pEntry->m_nRawID, pBuffer, nSize, 0) != nSize) {
                    g_pExoBase->m_pDebug->Assert(
                        0x14fd,
                        ".\\exoresman.cpp",
                        "CExoResManInternal::ServiceFromEncapsulatedFile(): Read failed");
                    return 0;
                }
                return 1;
            }
            pTable = m_lstEncapsulatedTables.GetNext(pPos);
        }
    }

    return 0;
}
