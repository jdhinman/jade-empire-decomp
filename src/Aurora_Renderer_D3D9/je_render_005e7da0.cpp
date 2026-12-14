// Function: je_render_005e7da0
// Address:  0x005e7da0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:10:27.740Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7da0
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraCullNode::IsVolumeIntersecting() is a spatial visibility/intersection query in Aurora_Renderer_D3D9.cpp. It checks whether the node's associated render volume has its active/cullable flag set and, if so, tests whether the node's bounding box intersects the volume's bounding box.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, 32-bit int boolean 0/1 returned in EAX, plain ret).
 * - CAuroraCullNode layout:
 *   - +0x24: CAuroraBounds m_NodeBounds (embedded bounding volume).
 *   - +0x44: CAuroraRenderVolume* m_pVolume (assumed non-null pointer to target render volume).
 * - CAuroraRenderVolume layout:
 *   - +0x08: CAuroraBounds m_Bounds (embedded bounding volume).
 *   - +0x51: unsigned char m_nVolumeFlags (bit 0 = active/testable flag, or bit 8 of a 32-bit flag field at +0x50).
 * - Helper: IntersectBounds(const CAuroraBounds*, const CAuroraBounds*) is a 2-arg __cdecl helper returning bool in AL.
 * 
 * Algorithm & Side Effects:
 * Tests (m_pVolume->m_nVolumeFlags & 1) != 0; if false, returns 0 immediately without calling IntersectBounds. Otherwise calls IntersectBounds(&m_NodeBounds, &m_pVolume->m_Bounds) and returns 1 if true, else 0. Pure read-only query.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads m_pVolume into EAX, tests bit 0 directly in memory (test byte ptr [eax+0x51], 1; je -> xor eax, eax; ret), adjusts EAX by +0x08 and ECX by +0x24 in place for the two __cdecl pointer pushes, cleans the 8 stack bytes with add esp, 8, tests AL, and returns 1 or 0 via separate ret epilogues.
 */

struct CAuroraBounds {
    float m_aData[6];
};

struct CAuroraRenderVolume {
    unsigned char m_pad00[0x08];
    CAuroraBounds m_Bounds;
    unsigned char m_pad20[0x31];
    unsigned char m_nVolumeFlags;
};

extern bool __cdecl IntersectBounds(const CAuroraBounds* pLeft, const CAuroraBounds* pRight);

class CAuroraCullNode {
public:
    int IsVolumeIntersecting();

    unsigned char m_pad00[0x24];
    CAuroraBounds m_NodeBounds;
    unsigned char m_pad3c[0x08];
    CAuroraRenderVolume* m_pVolume;
};

int CAuroraCullNode::IsVolumeIntersecting() {
    if ((m_pVolume->m_nVolumeFlags & 1) != 0) {
        if (IntersectBounds(&m_NodeBounds, &m_pVolume->m_Bounds)) {
            return 1;
        }
    }
    return 0;
}
