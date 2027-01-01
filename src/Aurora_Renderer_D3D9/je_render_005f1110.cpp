// Function: je_render_005f1110
// Address:  0x005f1110 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:48:57.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f1110
/*
 * Notes:
 * This constructor builds a CAABBHitInfo collision query object. The base portion zeros the three dwords at +0x4c/+0x50/+0x54 and the two result vectors at +0x60 and +0x6c. The derived portion then constructs the weak mesh-node pointer at +0x7c, which starts null, and zeros the hit-position vector at +0x84. It does not write the face index at +0x80 or the field at +0x78; those are left for Init and Reset. After member construction it calls Init at 0x005efbb0 with the two integer arguments, which stores them at +0x00 and +0x58 and sets the default filter flags. The constructor is thiscall, takes two stack arguments, returns this in EAX, and ends with ret 8. EH state becomes 0 after the base constructor and 1 after the weak pointer is constructed, so a throw from Init unwinds the weak pointer and the base. Mods that stack-allocate this object must call Init or Reset before reading hit results, because several hit fields are intentionally left uninitialized here.
 */

struct CWeakNodePtr {
    void* m_pNode;
    CWeakNodePtr() { m_pNode = 0; }
    ~CWeakNodePtr();
};
struct HitBase5f1110 {
    char pad[0x4c];
    int m_nField4c;
    int m_nField50;
    int m_nField54;
    int m_nField58;
    int m_bHit;
    int m_vNormal[3];
    int m_vOther[3];
    int m_nField78;
    HitBase5f1110();
    ~HitBase5f1110();
};
HitBase5f1110::HitBase5f1110() {
    m_nField50 = 0;
    m_nField54 = 0;
    m_nField4c = 0;
    m_vNormal[0] = 0;
    m_vNormal[1] = 0;
    m_vNormal[2] = 0;
    m_vOther[0] = 0;
    m_vOther[1] = 0;
    m_vOther[2] = 0;
}
struct CAABBHitInfo : HitBase5f1110 {
    CWeakNodePtr m_pMeshNode;
    int m_nFaceIndex;
    int m_vHitPos[3];
    CAABBHitInfo(int a, int b);
    void Init(int a, int b);
};
CAABBHitInfo::CAABBHitInfo(int a, int b) {
    m_vHitPos[0] = 0;
    m_vHitPos[1] = 0;
    m_vHitPos[2] = 0;
    Init(a, b);
}
