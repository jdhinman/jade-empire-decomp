// Function: je_res_00661d20
// Address:  0x00661d20 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:54:30.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661d20
/*
 * Notes:
 * Role & Subsystem:
 * CResBif::ReadResourceData is a resource archive reader method in the BioWare Aurora Engine resource manager (Resource_Scripting / BIF archive loader). It copies resource payload bytes from an in-memory BIF fixed-resource archive into a caller-supplied buffer.
 * 
 * Parameters & Key Struct Layout:
 * - this (CResBif*, ecx): Archive wrapper containing m_bLoaded (+0x20) and m_pHeader (+0x30, SBifHeader*).
 * - nResId (unsigned long): Packed resource identifier whose low 14 bits (nResId & 0x3fff) select the fixed-resource table index.
 * - pDest (void*): Destination output buffer; returns 0 if null.
 * - nMaxSize (unsigned long): Maximum number of bytes to copy into pDest.
 * - nUnused (unsigned long): Unused fourth argument preserved by the __thiscall interface (ret 0x10).
 * - SBifHeader: +0x0c m_nNumFixedResources, +0x10 m_nFixedTableOffset (byte offset to pointer array of SBifFixedResourceEntry*).
 * - SBifFixedResourceEntry: +0x18 m_nOffset (byte offset relative to SBifHeader base), +0x1c m_nFileSize.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_bLoaded == 0 or pDest == 0.
 * 2. Masks nIndex = nResId & 0x3fff and returns 0 if nIndex >= pHeader->m_nNumFixedResources.
 * 3. Resolves pEntry from the pointer table at (char*)m_pHeader + m_pHeader->m_nFixedTableOffset.
 * 4. Clamps the copy count nBytes = (pEntry->m_nFileSize < nMaxSize) ? pEntry->m_nFileSize : nMaxSize.
 * 5. Copies nBytes from (char*)pHeader + pEntry->m_nOffset into pDest via intrinsic memcpy and returns nBytes.
 * 
 * Compiler Codegen Details:
 * Using the ternary min expression keeps pEntry in eax and nBytes in edx before copying via inline rep movsd / rep movsb with eax holding the preserved return count, matching all 42 instructions under MSVC 7.1 (/O2).
 */

#include <string.h>

struct SBifFixedResourceEntry {
    int m_nPad0[6];
    unsigned long m_nOffset;
    unsigned long m_nFileSize;
};

struct SBifHeader {
    int m_nPad0[3];
    unsigned long m_nNumFixedResources;
    unsigned long m_nFixedTableOffset;
};

class CResBif {
public:
    int m_nPad0[8];
    int m_bLoaded;
    int m_nPad24[3];
    SBifHeader* m_pHeader;

    unsigned long ReadResourceData(unsigned long nResId, void* pDest, unsigned long nMaxSize, unsigned long nUnused);
};

unsigned long CResBif::ReadResourceData(unsigned long nResId, void* pDest, unsigned long nMaxSize, unsigned long nUnused) {
    if (m_bLoaded == 0 || pDest == 0) {
        return 0;
    }
    SBifHeader* pHeader = m_pHeader;
    unsigned long nIndex = nResId & 0x3fff;
    if (nIndex >= pHeader->m_nNumFixedResources) {
        return 0;
    }
    SBifFixedResourceEntry** ppTable = (SBifFixedResourceEntry**)((char*)m_pHeader + m_pHeader->m_nFixedTableOffset);
    SBifFixedResourceEntry* pEntry = ppTable[nIndex];
    unsigned long nBytes = (pEntry->m_nFileSize < nMaxSize) ? pEntry->m_nFileSize : nMaxSize;
    memcpy(pDest, (char*)pHeader + pEntry->m_nOffset, nBytes);
    return nBytes;
}
