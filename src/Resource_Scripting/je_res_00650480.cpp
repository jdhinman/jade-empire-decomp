// Function: je_res_00650480
// Address:  0x00650480 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:04:33.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650480
/*
 * Notes:
 * CResGFF::OnResourceFreed() is the 49-byte __thiscall resource-unload callback for Aurora's Generic File Format (GFF v3.2) resource wrapper in Resource_Scripting.cpp.
 * 
 * Object Layout (ECX = this):
 * - +0x40: m_pFileHeader (base pointer to the GFF header buffer)
 * - +0x44: m_pStructArray (GFF struct table pointer)
 * - +0x4c: m_pFieldArray (GFF field table pointer)
 * - +0x54: m_pLabelArray (GFF 16-byte label table pointer)
 * - +0x5c: m_pFieldDataBlock (GFF variable-length field data buffer)
 * - +0x64: m_pFieldIndices (GFF struct field-index array)
 * - +0x70: m_pListIndices (GFF list-index array)
 * - +0x94: m_bLoaded (resource-ready flag)
 * - +0x98: m_bDataValid (indicates section pointers were bound by OnResourceServiced at 0x0065040f)
 * 
 * Algorithm & Side Effects:
 * Unconditionally clears m_bLoaded (+0x94) to 0. If m_bDataValid (+0x98) is non-zero, resets all seven GFF section pointers (+0x70, +0x64, +0x5c, +0x54, +0x4c, +0x44, +0x40) to NULL and clears m_bDataValid to 0 so no dangling pointers remain after the resource manager frees the backing buffer. Always returns 1 (TRUE).
 * 
 * Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), EAX is zeroed once (xor eax, eax) and reused for both the cmp against [ecx+0x98] and every subsequent zero store, with the cmp scheduled ahead of mov [ecx+0x94], eax and a leaf ret with zero stack frame.
 */

#include "je_common.h"

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    void* m_pFileHeader;
    void* m_pStructArray;
    uint32_t m_nStructCount;
    void* m_pFieldArray;
    uint32_t m_nFieldCount;
    void* m_pLabelArray;
    uint32_t m_nLabelCount;
    void* m_pFieldDataBlock;
    uint32_t m_nFieldDataSize;
    void* m_pFieldIndices;
    uint32_t m_nFieldIndicesSize;
    uint32_t m_nListIndicesReserved;
    void* m_pListIndices;
    unsigned char m_pad74[0x20];
    int m_bLoaded;
    int m_bDataValid;

    int OnResourceFreed();
};

int CResGFF::OnResourceFreed() {
    m_bLoaded = 0;
    if (m_bDataValid) {
        m_pListIndices = 0;
        m_pFieldIndices = 0;
        m_pFieldDataBlock = 0;
        m_pLabelArray = 0;
        m_pFieldArray = 0;
        m_pStructArray = 0;
        m_pFileHeader = 0;
        m_bDataValid = 0;
    }
    return 1;
}
