// Function: je_render_005d9140
// Address:  0x005d9140 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:09:32.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9140
/*
 * Notes:
 * CMaterialLoader::ResolveMaterialById (0x005d9140, 201 B) looks up a material definition by ID from the top material table on the loader's stack, logs an error if out of bounds, and constructs either a direct or cached renderer material instance.
 * 
 * Parameters & Layout:
 * - this (CMaterialLoader*): uint8_t m_bCacheMaterials (+0x00), CMaterialPtrArray m_aMaterials (+0x2C), CMaterialTable** m_pStackData (+0x38), and int m_nStackDepth (+0x3C).
 * - nMaterialId (uint32_t): zero-based material ID from a model/scene node (callee-cleaned ret 0x4).
 * - CMaterialTable: CMaterialDef** m_pElements (+0x00) and uint32_t m_nCount (+0x04).
 * - CMaterialDef: int m_nCachedIndex at +0x120.
 * - Stack frame (0x208 bytes): 4-byte by-value Add temporary at [esp+0x00], 512-byte char szMsg[512] at [esp+0x04], and 4-byte /GS cookie at [esp+0x204].
 * 
 * Algorithm & Side Effects:
 * 1. Reads the top material table pTable = m_pStackData[m_nStackDepth - 1]; returns nullptr if null.
 * 2. Checks pTable->m_nCount <= nMaterialId (unsigned ja skips error). If out of bounds, formats "Node %s references materialid %d, which was not found in the .mat file." with global g_szCurrentNodeName (0x0076edc0) via FormatMaterialError (0x005d5030) and returns nullptr.
 * 3. Fetches pDef = pTable->m_pElements[nMaterialId] and resets pDef->m_nCachedIndex = -1.
 * 4. If m_bCacheMaterials == 0, delegates directly to CreateMaterialDirect(pDef) (0x005d8bc0). Otherwise invokes CreateMaterialCached(pDef) (0x005d8ff0), appends the resulting pointer to m_aMaterials via Add (0x005b1bd0), and returns it.
 * 
 * Codegen Notes:
 * - Passing pCreated by value into an inline Add(void*) wrapper that forwards to AddRef(void* const&) keeps pCreated non-address-taken in shrink-wrapped edi while materializing the 4-byte stack temporary at [esp+0x00], matching all 56 instructions byte-for-byte.
 */

#include "je_common.h"

extern char g_szCurrentNodeName[];

extern void __cdecl FormatMaterialError(char* pBuf, int nBufSize, const char* szFmt, ...);

struct CMaterialDef {
    uint8_t m_pad00[0x120];
    int m_nCachedIndex; // +0x120
};

struct CMaterialTable {
    CMaterialDef** m_pElements; // +0x00
    uint32_t m_nCount;          // +0x04
};

class CMaterialPtrArray {
public:
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void AddRef(void* const& pMat);
    void Add(void* pMat) { AddRef(pMat); }
};

class CMaterialLoader {
public:
    uint8_t m_bCacheMaterials;       // +0x00
    uint8_t m_pad01[0x2B];
    CMaterialPtrArray m_aMaterials;  // +0x2C
    CMaterialTable** m_pStackData;   // +0x38
    int m_nStackDepth;               // +0x3C

    void* CreateMaterialDirect(CMaterialDef* pDef);
    void* CreateMaterialCached(CMaterialDef* pDef);
    void* ResolveMaterialById(uint32_t nMaterialId);
};

void* CMaterialLoader::ResolveMaterialById(uint32_t nMaterialId) {
    CMaterialTable* pTable = m_pStackData[m_nStackDepth - 1];
    if (pTable == 0) {
        return 0;
    }

    if (pTable->m_nCount <= nMaterialId) {
        char szMsg[512];
        FormatMaterialError(
            szMsg,
            512,
            "Node %s references materialid %d, which was not found in the .mat file.",
            g_szCurrentNodeName,
            nMaterialId
        );
        return 0;
    }

    CMaterialDef* pDef = pTable->m_pElements[nMaterialId];
    pDef->m_nCachedIndex = -1;

    if (m_bCacheMaterials == 0) {
        return CreateMaterialDirect(pDef);
    }

    void* pCreated = CreateMaterialCached(pDef);
    m_aMaterials.Add(pCreated);
    return pCreated;
}
