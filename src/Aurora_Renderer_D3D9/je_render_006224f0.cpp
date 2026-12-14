// Function: je_render_006224f0
// Address:  0x006224f0 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:43:20.482Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006224f0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer light-part model lifecycle handler (`CAurPartLight::HandleModelEvent`). Handles two model post-load/bind event codes: event `1` lazily computes the light's radius when its float field holds the uninitialized sentinel `0x501502F9` (`1.0e10f`), and event `0` resizes the resolved-target pointer list and resolves each raw target entry in reverse index order.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `ebx`): `CAurPartLight` model part instance.
 *   - `+0x08`: `CAurModelHeader* m_pModelHeader`; root node pointer resides at `m_pModelHeader + 0x64`.
 *   - `+0x38`: `float m_fRadius` (checked via raw IEEE-754 bit pattern `0x501502F9` before computing via `ComputeLightRadius` at `0x61DB00`).
 *   - `+0x40..+0x4B`: `CPtrArrayList m_aResolvedTargets` (`m_pElement` at `+0x40`, `m_nNum` at `+0x44`, `m_nArraySize` at `+0x48`).
 *   - `+0x70..+0x7B`: `CPtrArrayList m_aRawTargets` (`m_pElement` at `+0x70`, `m_nNum` at `+0x74`).
 * - `nEventType` (`[esp+0x4]`): event discriminator (`1` or `0`).
 * - `nParam`: unused second stack argument (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. If `nEventType == 1` and `m_fRadius` matches the sentinel bit pattern `0x501502F9`, calls `ComputeLightRadius(m_pModelHeader->m_pRootNode, this)` and stores the x87 return value into `m_fRadius`.
 * 2. If `nEventType == 0`, calls `m_aResolvedTargets.SetSize(m_aRawTargets.m_nNum)` (allocating and setting `m_nNum`), then iterates `i` down from `m_aRawTargets.m_nNum - 1` to `0`, calling `ResolveModelTarget` (`0x59CD00`) on each raw target and storing the resolved pointer into `m_aResolvedTargets`.
 * 
 * Compiler Codegen Details:
 * - Computing `nOffset = i * 4` and capturing `pDst` before calling `ResolveModelTarget(pSrc)` reproduces the exact `ebp/esi/edi/ebx` register coloring and `[eax+edx*1]` SIB base/index order.
 */

class CPtrArrayList {
public:
    void** m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);
    void SetSize(int nSize) {
        Allocate(nSize);
        m_nNum = nSize;
    }
};

struct CAurModelHeader {
    unsigned char m_pad00[0x64];
    void* m_pRootNode;
};

extern void* ResolveModelTarget(void* pRawTarget);

class CAurPartLight {
public:
    unsigned char m_pad00[0x08];
    CAurModelHeader* m_pModelHeader;
    unsigned char m_pad0C[0x2C];
    float m_fRadius;
    unsigned char m_pad3C[0x04];
    CPtrArrayList m_aResolvedTargets;
    unsigned char m_pad4C[0x24];
    CPtrArrayList m_aRawTargets;

    float ComputeLightRadius(void* pRootNode, CAurPartLight* pSelf);
    void HandleModelEvent(int nEventType, int nParam);
};

void CAurPartLight::HandleModelEvent(int nEventType, int nParam) {
    if (nEventType == 1) {
        if (*(unsigned int*)&m_fRadius == 0x501502F9) {
            m_fRadius = ComputeLightRadius(m_pModelHeader->m_pRootNode, this);
        }
        return;
    }
    if (nEventType == 0) {
        m_aResolvedTargets.SetSize(m_aRawTargets.m_nNum);
        int i = m_aRawTargets.m_nNum;
        while (i != 0) {
            i--;
            int nOffset = i * 4;
            void** pDst = (void**)((char*)m_aResolvedTargets.m_pElement + nOffset);
            void* pSrc = *(void**)(nOffset + (char*)m_aRawTargets.m_pElement);
            *pDst = ResolveModelTarget(pSrc);
        }
    }
}
