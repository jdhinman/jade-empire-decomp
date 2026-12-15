// Function: je_render_005ab7b0
// Address:  0x005ab7b0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:57:43.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab7b0
/*
 * Notes:
 * Subsystem / Role:
 * Dynamic array append wrapper (`CAuroraSceneGraph::AddSceneNode`) in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Appends a pointer/element to an internal `CAuroraArrayList` (`CExoArrayList`-style dynamic array) owned by `m_pInternal`, growing the backing buffer geometrically when full.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraSceneGraph`:
 *   - `+0x08`: `CAuroraSceneGraphInternal* m_pInternal` — internal state object.
 * - `CAuroraSceneGraphInternal` layout:
 *   - `+0x30`: `CAuroraArrayList<CAuroraSceneNode*> m_aNodes`:
 *     - `+0x30` (`+0x00`): `CAuroraSceneNode** m_pElements` — heap buffer of 4-byte elements.
 *     - `+0x34` (`+0x04`): `int m_nCount` — current element count.
 *     - `+0x38` (`+0x08`): `int m_nCapacity` — allocated element capacity.
 * - `pNode` (`[esp+0x4]`, callee-cleaned `ret 0x4`): 32-bit element/pointer to append.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `m_aNodes.m_nCount == m_aNodes.m_nCapacity`.
 * 2. If full, computes `nNewCapacity = (m_nCapacity != 0) ? (m_nCapacity * 2) : 8` and calls `m_aNodes.Allocate(nNewCapacity)`.
 * 3. Stores `pNode` at `m_pElements[m_nCount]` and increments `m_nCount` by 1.
 * 
 * Edge Cases & Codegen Notes:
 * - Assumes `m_pInternal` is non-null; initial allocation starts at 8 entries and doubles thereafter.
 * - MSVC 7.1 `/O2 /G7` loads `m_nCapacity` before advancing `ESI` by `+0x30`, doubles via `add eax, eax`, and increments `m_nCount` with `add DWORD PTR [esi+0x4], 1`.
 */

template <typename T>
class CAuroraArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nCapacity);

    void Add(T value) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? (m_nCapacity * 2) : 8);
        }
        m_pElements[m_nCount] = value;
        m_nCount++;
    }
};

class CAuroraSceneNode;

struct CAuroraSceneGraphInternal {
    unsigned char m_pad00[0x30];
    CAuroraArrayList<CAuroraSceneNode*> m_aNodes;
};

class CAuroraSceneGraph {
public:
    unsigned char m_pad00[8];
    CAuroraSceneGraphInternal* m_pInternal;

    void AddSceneNode(CAuroraSceneNode* pNode);
};

void CAuroraSceneGraph::AddSceneNode(CAuroraSceneNode* pNode) {
    m_pInternal->m_aNodes.Add(pNode);
}
