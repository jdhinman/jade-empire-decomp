// Function: je_render_00628490
// Address:  0x00628490 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:02:15.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00628490
/*
 * Notes:
 * Subsystem: Binary MDL Model Loader Pointer Relocation (Aurora_Renderer_D3D9.cpp).
 * Role: Performs in-place base-offset pointer fixup on a deserialized binary model node (`CModelNode`), relocating its name, optional parent pointer, and child pointer array, then recursively fixing up every child node.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CModelBinaryLoader*` in `ecx`, spilled across recursive calls to `[esp+0xc]`): loader instance whose `FixupChildNode(child, nBaseOffset, nModelFlags)` (`0x628260`) is invoked for each child.
 * - `pNode` (`CModelNode*`, `[esp+0x4]`):
 *   - `+0x08`: `m_nNameOffset` (unconditionally incremented by `nBaseOffset`).
 *   - `+0x0c`: `m_nParentOffset` (incremented by `nBaseOffset` if non-zero, else explicitly written as `0`).
 *   - `+0x2c`: `m_pChildren` (child pointer array base; relocated by `nBaseOffset` when `m_nChildCount != 0`, else cleared to `0`).
 *   - `+0x30`: `m_nChildCount` (number of child node entries to relocate and recurse into).
 * - `nBaseOffset` (`unsigned int`, `[esp+0x8]`): memory base address added to relative offsets from the binary MDL stream.
 * - `nModelFlags` (`int`, `[esp+0xc]`): forwarded unchanged to `FixupChildNode`.
 * 
 * Algorithm & Edge Cases:
 * Relocates `m_nNameOffset` unconditionally and `m_nParentOffset` conditionally on non-zero. If `m_nChildCount == 0`, sets `m_pChildren = 0` and exits immediately; otherwise adds `nBaseOffset` to `m_pChildren` and, when `m_nChildCount > 0`, iterates `i = 0..m_nChildCount-1` relocating `m_pChildren[i] += nBaseOffset` and calling `FixupChildNode(m_pChildren[i], nBaseOffset, nModelFlags)`. Note `ebp` is shrink-wrapped inside the `m_nChildCount > 0` loop. Modders building custom binary MDL tools can use these exact offsets (`+0x08`, `+0x0c`, `+0x2c`, `+0x30`) to validate node relocation tables.
 */

struct CModelNode {
    unsigned char m_pad00[0x8];
    unsigned int m_nNameOffset;       // +0x8
    unsigned int m_nParentOffset;     // +0xc
    unsigned char m_pad10[0x1c];
    unsigned int* m_pChildren;        // +0x2c
    int m_nChildCount;                // +0x30
};

class CModelBinaryLoader {
public:
    void FixupChildNode(unsigned int pChild, unsigned int nBaseOffset, int nModelFlags);
    void FixupNodeHierarchy(CModelNode* pNode, unsigned int nBaseOffset, int nModelFlags);
};

void CModelBinaryLoader::FixupNodeHierarchy(CModelNode* pNode, unsigned int nBaseOffset, int nModelFlags) {
    pNode->m_nNameOffset += nBaseOffset;
    if (pNode->m_nParentOffset != 0) {
        pNode->m_nParentOffset += nBaseOffset;
    } else {
        pNode->m_nParentOffset = 0;
    }
    if (pNode->m_nChildCount != 0) {
        pNode->m_pChildren = (unsigned int*)((unsigned int)pNode->m_pChildren + nBaseOffset);
        for (int i = 0; i < pNode->m_nChildCount; i++) {
            pNode->m_pChildren[i] += nBaseOffset;
            FixupChildNode(pNode->m_pChildren[i], nBaseOffset, nModelFlags);
        }
    } else {
        pNode->m_pChildren = 0;
    }
}
