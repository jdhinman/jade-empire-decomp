// Function: je_res_00656aa0
// Address:  0x00656aa0 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:34:04.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656aa0
/*
 * Notes:
 * Role & Subsystem:
 * CExoResMan::ServiceFromResFile (VA 0x00656aa0, 249 bytes, Resource_Scripting.cpp / exoresman.cpp) loads a resource's raw byte payload directly from a packed archive file (BIF/RIM/ERF via CExoPackedFile) managed by the Aurora Engine resource manager into a caller-supplied destination buffer.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CExoResMan*`): owns the key-table linked list `m_lstKeyTables` (`CExoLinkedList<CExoKeyTable>`) at offset `+0x10`, whose head position pointer lives at `+0x10`.
 * - `pRes` (`CRes*`): resource descriptor. Uses packed 32-bit `m_nID` at `+0x08` (bits 0..13 = resource index within file, bits 14..19 = 6-bit key-table ID, bits 20..29 = 10-bit archive file index) and stores the final clamped byte count in `m_nSize` at `+0x18`.
 * - `nSize` (`int32_t`): maximum requested read size in bytes; clamped to the resource's actual archive size if larger.
 * - `pBuffer` (`void*`): destination buffer receiving the resource bytes.
 * - `CExoKeyTable`: stores a 28-bit `m_nTableID` bitfield at `+0x44` (bits 0..27) and `CExoPackedFile** m_pResFiles` at `+0x4c`.
 * - `CExoPackedFile` virtual dispatch: `CloseFile` (`+0x08`), `GetResourceSize` (`+0x14`), `OpenFile` (`+0x1c`), and `ReadResource` (`+0x20`).
 * 
 * Algorithm & Side Effects:
 * Returns 0 immediately if `pRes` is null. Extracts `nFileIndex = (pRes->m_nID >> 20) & 0x3ff` and traverses `m_lstKeyTables` via `GetHeadPos`, `GetAtPos` (0x00654b90), and `GetNext` (0x00654bc0) looking for a non-null `CExoKeyTable` whose 28-bit `m_nTableID` matches `(pRes->m_nID >> 14) & 0x3f`. When found, it opens `m_pResFiles[nFileIndex]`, queries `GetResourceSize(pRes->m_nID & 0x3fff)`, clamps `nSize` to the reported resource size, writes `pRes->m_nSize = nSize`, and calls `ReadResource(pRes->m_nID, pBuffer, nSize, 0)`. If fewer or more bytes than `nSize` are read, it logs an assertion through `g_pExoBase->m_pExoDebug` (`".\\exoresman.cpp"`, line `0x153f`, `"CExoResMan::ServiceFromResFile(): Failed to read"`) and returns 0 without closing the file handle. Otherwise it calls `CloseFile()` and returns 1.
 * 
 * Edge Cases & Codegen Details:
 * Wrapping the `while (pPos != 0)` loop inside `if (pPos != 0)` lets both the empty-list and key-not-found paths share a single `return 0` epilogue, preventing MSVC 7.1 from shrink-wrapping `push esi`. Because `pRes` is held in `ebp`, the compiler reuses the dead first-parameter stack slot (`[esp+0x14]`) for the address-taken `pPos` iterator with zero `sub esp` allocation. Comparing the 28-bit `m_nTableID` bitfield compiles to `xor eax, [esi+0x44]; test eax, 0x0fffffff; je`.
 */

#include "je_common.h"

struct CExoPackedFile {
    virtual ~CExoPackedFile();
    virtual void UnusedVfn04();
    virtual void CloseFile();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual int32_t GetResourceSize(uint32_t nResIndex);
    virtual void UnusedVfn18();
    virtual void OpenFile();
    virtual int32_t ReadResource(uint32_t nResID, void* pBuffer, int32_t nSize, int32_t nOffset);
};

struct CExoKeyTable {
    uint8_t          m_pad00[0x44];
    uint32_t         m_nTableID : 28;
    uint32_t         m_nTableType : 4;
    uint32_t         m_nNumResFiles;
    CExoPackedFile** m_pResFiles;
};

struct CExoLinkedListKeyTable {
    void* m_pHead;

    void* GetHeadPos() const { return m_pHead; }
    CExoKeyTable* GetAtPos(void* pPos);
    CExoKeyTable* GetNext(void*& pPos);
};

struct CRes {
    uint8_t  m_pad00[0x08];
    uint32_t m_nID;
    uint8_t  m_pad0C[0x0c];
    int32_t  m_nSize;
};

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t    m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoResMan {
    uint8_t                m_pad00[0x10];
    CExoLinkedListKeyTable m_lstKeyTables;

    int32_t ServiceFromResFile(CRes* pRes, int32_t nSize, void* pBuffer);
};

int32_t CExoResMan::ServiceFromResFile(CRes* pRes, int32_t nSize, void* pBuffer) {
    if (pRes == 0) {
        return 0;
    }

    uint32_t nFileIndex = (pRes->m_nID >> 20) & 0x3ff;
    void* pPos = m_lstKeyTables.GetHeadPos();
    if (pPos != 0) {
        CExoKeyTable* pKeyTable = m_lstKeyTables.GetAtPos(pPos);
        while (pPos != 0) {
            if (pKeyTable != 0 && pKeyTable->m_nTableID == ((pRes->m_nID >> 14) & 0x3f)) {
                pKeyTable->m_pResFiles[nFileIndex]->OpenFile();
                int32_t nResSize = pKeyTable->m_pResFiles[nFileIndex]->GetResourceSize(pRes->m_nID & 0x3fff);
                if (nSize > nResSize) {
                    nSize = nResSize;
                }
                pRes->m_nSize = nSize;
                if (pKeyTable->m_pResFiles[nFileIndex]->ReadResource(pRes->m_nID, pBuffer, nSize, 0) != nSize) {
                    g_pExoBase->m_pExoDebug->Assert(0x153f, ".\\exoresman.cpp", "CExoResMan::ServiceFromResFile(): Failed to read");
                    return 0;
                }
                pKeyTable->m_pResFiles[nFileIndex]->CloseFile();
                return 1;
            }
            pKeyTable = m_lstKeyTables.GetNext(pPos);
        }
    }
    return 0;
}
