// Function: je_render_00628890
// Address:  0x00628890 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:10:10.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628890
/*
 * Notes:
 * CAnimBinaryLoader::FixupAnimBinary (VA 0x00628890, Aurora_Renderer_D3D9.cpp) is a __thiscall (3 stack args, ret 0xc) binary-model deserialization fixup routine that relocates relative offsets inside a loaded CAnimBinary header, recursively fixes up its node tree, registers the root node key, updates global animation memory accounting, and installs runtime function pointers.
 * 
 * Struct Layout (CAnimBinary):
 * - +0x00: void (*m_pFuncA)() (set to 0x005b36d0).
 * - +0x04: void (*m_pFuncB)() (set to 0x0059cfb0).
 * - +0x28: unsigned int m_nRootNode (relocated by +nBaseOffset to CAnimNode*).
 * - +0x7c: unsigned int m_nEntries (relocated by +nBaseOffset if m_nNumEntries != 0, else zeroed).
 * - +0x80: int m_nNumEntries (entry count; each entry accounts for 40 bytes).
 * - +0x88: unsigned int m_nBaseOffset (stores nBaseOffset).
 * 
 * Algorithm & Side Effects:
 * 1. Stores nBaseOffset at +0x88, relocates +0x7c (or clears it when +0x80 is 0), and relocates +0x28.
 * 2. Calls this->FixupNodeTree((CAnimNode*)pBin->m_nRootNode, nBaseOffset, pContext) (VA 0x00628260, __thiscall) passing this in ecx unchanged.
 * 3. Registers the root node key via RegisterAnimNodeKey(pRoot->GetKey(), 1) (VAs 0x0059d190 and 0x0061d660).
 * 4. Adds 0x90 + m_nNumEntries * 40 to global g_nTotalAnimMemory (0x007ed6b0) and populates m_pFuncA/m_pFuncB.
 * 
 * Codegen Notes:
 * Declaring both FixupAnimBinary and FixupNodeTree as __thiscall methods on CAnimBinaryLoader keeps ecx live across the prologue, causing MSVC 7.1 (/O2) to save edi for pContext and match all 35 instructions (stack_delta=0).
 */

struct CAnimNode {
    void* GetKey();
};

extern void RegisterAnimNodeKey(void* pKey, int bFlag);
extern void AnimHandlerA();
extern void AnimHandlerB();
extern int g_nTotalAnimMemory;

struct CAnimBinary {
    void (*m_pFuncA)();          // +0x00
    void (*m_pFuncB)();          // +0x04
    unsigned char m_pad08[0x20];
    unsigned int m_nRootNode;    // +0x28
    unsigned char m_pad2c[0x50];
    unsigned int m_nEntries;     // +0x7c
    int m_nNumEntries;           // +0x80
    unsigned char m_pad84[0x04];
    unsigned int m_nBaseOffset;  // +0x88
};

class CAnimBinaryLoader {
public:
    void FixupNodeTree(CAnimNode* pRoot, unsigned int nBaseOffset, void* pContext);
    void FixupAnimBinary(CAnimBinary* pBin, unsigned int nBaseOffset, void* pContext);
};

void CAnimBinaryLoader::FixupAnimBinary(CAnimBinary* pBin, unsigned int nBaseOffset, void* pContext) {
    pBin->m_nBaseOffset = nBaseOffset;
    if (pBin->m_nNumEntries != 0) {
        pBin->m_nEntries += nBaseOffset;
    } else {
        pBin->m_nEntries = 0;
    }
    pBin->m_nRootNode += nBaseOffset;
    FixupNodeTree((CAnimNode*)pBin->m_nRootNode, nBaseOffset, pContext);
    RegisterAnimNodeKey(((CAnimNode*)pBin->m_nRootNode)->GetKey(), 1);
    g_nTotalAnimMemory += 0x90;
    g_nTotalAnimMemory += pBin->m_nNumEntries * 40;
    pBin->m_pFuncA = AnimHandlerA;
    pBin->m_pFuncB = AnimHandlerB;
}
