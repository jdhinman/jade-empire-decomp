// Function: je_res_0064ec70
// Address:  0x0064ec70 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:39:49.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ec70
/*
 * Notes:
 * CScriptResourceList::~CScriptResourceList (0x0064ec70, 75 bytes, Resource_Scripting.cpp) is the destructor for a dynamically allocated pointer array owning script/resource entry objects. It is invoked from resource/scripting teardown paths at 0x0064f380 and 0x0064f740, and pairs with the element-removal routine at 0x0064ec00.
 * 
 * Parameters and ABI:
 * - __thiscall on CScriptResourceList (this in ECX, 0 stack arguments, plain ret).
 * 
 * Struct layout and offsets:
 * - CScriptResourceList+0x00 (CScriptResourceEntry** m_pEntries): heap-allocated array of entry pointers freed via operator delete[] (0x006b423a).
 * - CScriptResourceList+0x04 (uint32_t m_nCount): unsigned 32-bit element count controlling loop bounds (jbe / jb).
 * - CScriptResourceEntry+0x08 (char* m_pPrimaryBuffer): array-allocated buffer freed via operator delete[] (0x006b423a).
 * - CScriptResourceEntry+0x10 (char* m_pSecondaryBuffer): second array-allocated buffer freed via operator delete[] (0x006b423a).
 * 
 * Algorithm and side effects:
 * - Iterates i from 0 while i < m_nCount. For each slot, loads m_pEntries[i]; if non-null, runs the inlined ~CScriptResourceEntry() destructor (calling operator delete[] on +0x08 and +0x10) followed by operator delete (0x006b2306) on the entry itself.
 * - After the loop completes (or immediately if m_nCount == 0), calls operator delete[] on m_pEntries.
 * 
 * Compiler codegen notes:
 * - Compiled with MSVC 7.1 /O2 /G7: emits add edi, 0x1 instead of inc edi and aligns the loop head with lea esp, [esp+0x0].
 * - Batches the three cdecl stack cleanups inside the non-null branch into a single add esp, 0xc.
 */

#include "je_common.h"

struct CScriptResourceEntry {
    uint32_t m_nId;
    uint32_t m_nType;
    char* m_pPrimaryBuffer;
    uint32_t m_nSecondarySize;
    char* m_pSecondaryBuffer;

    ~CScriptResourceEntry() {
        delete[] m_pPrimaryBuffer;
        delete[] m_pSecondaryBuffer;
    }
};

class CScriptResourceList {
public:
    CScriptResourceEntry** m_pEntries;
    uint32_t m_nCount;

    ~CScriptResourceList();
};

CScriptResourceList::~CScriptResourceList() {
    for (uint32_t i = 0; i < m_nCount; ++i) {
        delete m_pEntries[i];
    }
    delete[] m_pEntries;
}
