// Function: je_render_005ab000
// Address:  0x005ab000 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:32:08.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab000
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer scene/model node accessor in Aurora_Renderer_D3D9.cpp (CAuroraModelNode::GetNodeOrientation). Looks up the node's transform record by its stored node ID and copies its 16-byte orientation quaternion (or 4-float vector) into a caller-supplied output buffer.
 * 
 * Parameters & Struct Layout:
 * __thiscall member function taking one stack argument: Quaternion* pOutOrientation (at [esp+0x8] after push ebx; callee cleanup ret 0x4).
 * - CAuroraModelNode+0x6c: int m_nNodeId, passed to __thiscall helper FindNodeTransform(int nNodeId).
 * - CNodeTransform+0x14: 16-byte Quaternion m_qOrientation (four 32-bit fields).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bool bResult = false.
 * 2. Calls FindNodeTransform(m_nNodeId) on this to locate the node's transform entry.
 * 3. If both the returned CNodeTransform* and pOutOrientation are non-null, copies all 16 bytes from pNode+0x14 into *pOutOrientation and sets bResult = true.
 * 4. Returns bResult in AL (true on copy, false otherwise).
 * 
 * Edge Cases & Codegen Notes:
 * Null lookup result or null output pointer safely returns false without writing memory. Initializing bResult = false before the call makes MSVC 7.1 (/O2) hold it in BL (xor bl, bl) across the call and emit an inline 4-DWORD copy plus two separate pop ebx; ret 0x4 epilogues, matching all 25 instructions and 61 bytes identically.
 */

#include "je_common.h"

struct CNodeTransform {
    unsigned char m_pad00[0x14];
    Quaternion m_qOrientation;
};

class CAuroraModelNode {
public:
    unsigned char m_pad00[0x6c];
    int m_nNodeId;

    CNodeTransform* FindNodeTransform(int nNodeId);
    bool GetNodeOrientation(Quaternion* pOutOrientation);
};

bool CAuroraModelNode::GetNodeOrientation(Quaternion* pOutOrientation) {
    bool bResult = false;
    CNodeTransform* pNode = FindNodeTransform(m_nNodeId);
    if (pNode && pOutOrientation) {
        *pOutOrientation = pNode->m_qOrientation;
        bResult = true;
    }
    return bResult;
}
