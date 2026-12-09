// Function: je_render_005a9b50
// Address:  0x005a9b50 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:19:15.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a9b50
/*
 * Notes:
 * Subsystem: 3D Mesh Rendering / Per-Part Alpha Propagation (`CRenderMesh`, `CMeshPart`).
 * 
 * Role: `CRenderMesh::SetAlpha(float fAlpha)` (`__thiscall`, 1 stack parameter) stores `m_fAlpha = fAlpha` on the mesh and updates every sub-part's `m_fAlpha`: when `fAlpha < 1e-6f` (essentially zero/default), each part evaluates its animation controller's alpha; otherwise `fAlpha` is broadcast directly to all parts.
 * 
 * Parameters & Key Struct Offsets (`CRenderMesh`):
 * - `this` (`ecx`, preserved in `esi`): Mesh instance.
 *   - `+0x44`: `void* m_pModelData` — passed to `EvaluateMeshAlpha` (`0x607ed0`).
 *   - `+0x148`: `float m_fAlpha` — mesh-level alpha override.
 *   - `+0x268`: `CMeshPart** m_apParts` — array of part pointers (`CMeshPart::m_pNode` at `+0xc`, `CPartNode::m_Transform` at `+0x8`, `CMeshPart::m_fAlpha` at `+0x2c`).
 *   - `+0x26c`: `int m_nPartCount` — number of mesh parts.
 * - `fAlpha` (`[esp+0x4]` at entry): Requested alpha value (`0x358637bd` = `1e-6f`).
 * 
 * Algorithm & Side Effects:
 * 1. Stores `m_fAlpha = fAlpha` (`[esi+0x148]`) and tests `fAlpha < 1e-6f` (`fld; fcomp 1e-6f; fnstsw ax; test ah, 0x5; jp`).
 * 2. If `fAlpha < 1e-6f`: loops `i` (`edi`) from `0` while `i < m_nPartCount`, resolving `pCtrl = ResolveMeshController(this, pPart->m_pNode->m_Transform, &fAlpha)` (`0x603470`, `__cdecl`) and storing `pPart->m_fAlpha = EvaluateMeshAlpha(this, m_pModelData, pCtrl, fAlpha)` (`0x607ed0`, `__cdecl`, returning `float` in `st0`).
 * 3. Otherwise: loops `i` (`eax`) from `0` while `i < m_nPartCount`, writing `m_apParts[i]->m_fAlpha = fAlpha`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` defers stack cleanup for both `__cdecl` calls into a single `add esp, 0x1c`, shrink-wraps `push ebx` inside the first loop, and 16-byte aligns both loop heads (`lea ebx, [ebx+0x0]` and `lea esp, [esp+0x0]`).
 */

struct CPartNode {
    unsigned char m_pad00[0x8];
    unsigned char m_Transform[4];
};

struct CMeshPart {
    unsigned char m_pad00[0xc];
    CPartNode* m_pNode;
    unsigned char m_pad10[0x1c];
    float m_fAlpha;
};

class CRenderMesh;

extern void* ResolveMeshController(CRenderMesh* pMesh, void* pTransform, float* pfAlpha);
extern float EvaluateMeshAlpha(CRenderMesh* pMesh, void* pModelData, void* pController, float fAlpha);

class CRenderMesh {
public:
    unsigned char m_pad00[0x44];
    void* m_pModelData;
    unsigned char m_pad48[0x100];
    float m_fAlpha;
    unsigned char m_pad14C[0x11c];
    CMeshPart** m_apParts;
    int m_nPartCount;

    void SetAlpha(float fAlpha);
};

void CRenderMesh::SetAlpha(float fAlpha) {
    m_fAlpha = fAlpha;
    if (fAlpha < 1e-6f) {
        for (int i = 0; i < m_nPartCount; ++i) {
            CMeshPart* pPart = m_apParts[i];
            void* pCtrl = ResolveMeshController(this, pPart->m_pNode->m_Transform, &fAlpha);
            pPart->m_fAlpha = EvaluateMeshAlpha(this, m_pModelData, pCtrl, fAlpha);
        }
    } else {
        for (int i = 0; i < m_nPartCount; ++i) {
            m_apParts[i]->m_fAlpha = fAlpha;
        }
    }
}
