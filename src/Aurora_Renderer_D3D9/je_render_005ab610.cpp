// Function: je_render_005ab610
// Address:  0x005ab610 (402 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:15:07.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab610
/*
 * Notes:
 * CAurNode::~CAurNode is the scene-graph node destructor in Jade Empire's Aurora D3D9 renderer, recursively tearing down child nodes, controller buffers, animation keys, and inherited base-node arrays.
 * 
 * Layout & Key Offsets:
 * - Base `CAurBaseNode`: owns two dynamic arrays at `+0x30` and `+0x3C` whose destructors are inlined at the end of `~CAurNode`.
 * - `CAurNode` derived fields: `m_nNodeType` (`uint8_t`, `+0x4C`), `m_children` (`CAurArray<CAurNode*>`, `+0x58`), `m_nMeshId` (`int`, `+0xB0`), `m_controllers` (`CAurArray<void*>`, `+0xC0`), and `m_animKeys` (`CAurArray<CAurAnimKey>`, `+0xD0`, element size `0x24` with non-trivial destructor).
 * 
 * Algorithm & Side Effects:
 * If `m_nNodeType != 0`, it clears `m_nNodeType` to `0`, pops and recursively destroys every child via `DestroyAurNode` from back to front, resets `m_nMeshId = -1`, deletes every entry in `m_controllers`, releases `m_controllers` via inlined `Allocate(0)` and `m_nNumElements = 0`, and clears `m_animKeys` via `Clear()` (calling out-of-line `Allocate(0)`). Member destructors then run in reverse order (`+0xD0` with `__ehvec_dtor`, `+0xC0`, `+0x58`), followed by the inlined `CAurBaseNode` destructor (`+0x3C`, `+0x30`).
 * 
 * Compiler Codegen:
 * SEH unwind states transition `3 -> 2 -> 1 -> 0 -> 4 -> -1`, where state `4` comes from inlining `~CAurBaseNode`. The inlined `Allocate(0)` on `m_controllers` produces the branchless `setg / sub 1 / and` copy-count clamp.
 */

#include "je_common.h"

class CAurNode;

extern void DestroyAurNode(CAurNode* pNode);

struct CAurAnimKey {
    uint8_t m_data[0x24];
    ~CAurAnimKey();
};

template <typename T>
class CAurArray {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    ~CAurArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nNewSize) {
        int nCopyCount = (nNewSize < m_nNumElements) ? nNewSize : m_nNumElements;
        T* pOld = m_pElements;
        m_nArraySize = nNewSize;
        if (nNewSize != 0) {
            m_pElements = new T[nNewSize];
        } else {
            m_pElements = 0;
        }
        for (int i = 0; i < nCopyCount; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void Clear() {
        Allocate(0);
        m_nNumElements = 0;
    }
};

template <>
void CAurArray<CAurAnimKey>::Allocate(int nNewSize);

class CAurBaseNode {
public:
    uint8_t m_pad00[0x30];
    CAurArray<uint8_t> m_baseArrayA;
    CAurArray<uint8_t> m_baseArrayB;
    uint8_t m_pad48[0x4];

    ~CAurBaseNode() {}
};

class CAurNode : public CAurBaseNode {
public:
    uint8_t m_nNodeType;
    uint8_t m_pad4d[0xb];
    CAurArray<CAurNode*> m_children;
    uint8_t m_pad64[0x4c];
    int m_nMeshId;
    uint8_t m_padb4[0xc];
    CAurArray<void*> m_controllers;
    uint8_t m_padcc[0x4];
    CAurArray<CAurAnimKey> m_animKeys;

    ~CAurNode();
};

CAurNode::~CAurNode() {
    if (m_nNodeType != 0) {
        m_nNodeType = 0;
        for (int nChildren = m_children.m_nNumElements; nChildren != 0; m_children.m_nNumElements = nChildren) {
            DestroyAurNode(m_children.m_pElements[--nChildren]);
        }
        m_nMeshId = -1;
        for (int i = 0; i < m_controllers.m_nNumElements; ++i) {
            delete m_controllers.m_pElements[i];
        }
        m_controllers.Allocate(0);
        m_controllers.m_nNumElements = 0;
        m_animKeys.Clear();
    }
}
