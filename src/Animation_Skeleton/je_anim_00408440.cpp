// Function: je_anim_00408440
// Address:  0x00408440 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:35.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00408440
/*
 * Notes:
 * Animation evaluator at 0x00408440. this is ECX, one mesh pointer argument, ret 4, float result in ST0. The method clears m_fTime at +8, sets bits 0xC0008 on the mesh flag dword at +0x1C, then calls BindMesh at 0x00407BA0 with the same mesh pointer. Caller 0x004DC880 uses the returned time. The OR mask 0xC0008 is a packed flag set, not a pointer. Modders who need the previous time must read +8 before this call, because the method always zeros it first. The helper is thiscall on the evaluator, so ECX is the evaluator and the mesh is the stack argument; changing that convention would desynchronize the callee.
 */

struct CAnimMesh {
    char m_pad[0x1c];
    unsigned int m_nFlags;
};
struct CAnimEval {
    char m_pad[8];
    float m_fTime;
    void BindMesh(CAnimMesh* pMesh);
    float Run(CAnimMesh* pMesh);
};
float CAnimEval::Run(CAnimMesh* pMesh) {
    m_fTime = 0;
    pMesh->m_nFlags |= 0xc0008;
    BindMesh(pMesh);
    return m_fTime;
}
