// Function: je_render_00614070
// Address:  0x00614070 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:09:04.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614070
/*
 * Notes:
 * Free function TestNodeAgainstPlanes(CSceneNode* pNode, const CPlaneList* pPlanes) in the scene-graph frustum/visibility culling subsystem (0x00614070, 201 bytes, __cdecl, 0x18-byte local frame).
 * 
 * Role and Algorithm:
 * Classifies a scene node against an array of culling planes (CPlaneList: SPlane* m_pData at +0x00, int m_nCount at +0x04; each SPlane is 16 bytes), returning 0 (culled/outside), 1 (partially visible / special override), or 2 (fully inside/visible).
 * 1. First queries pNode->HasFlag(0x100000) via virtual slot 24 (vtable offset 0x60); if set, returns 2 when HasFlag(0x80000) is true and 1 otherwise.
 * 2. Otherwise, zero-initializes two local CVector3 bounds (vMin, vMax) on the 0x18-byte stack frame and populates them via pNode->GetWorldBounds(&vMin, &vMax) (virtual slot 90, vtable offset 0x168).
 * 3. Iterates over all pPlanes->m_nCount planes, calling ClassifyBoxAgainstPlane(&vMin, &vMax, &pPlanes->m_pData[i]) (0x005c0480); if any plane returns a signed distance > 0.0f, returns 0 immediately.
 * 4. If all planes pass, returns 2.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 lowers the boolean ternary pNode->HasFlag(0x80000) ? 2 : 1 branchlessly via neg al / sbb eax, eax / neg eax / add eax, 1, shrink-wraps ebx and edi inside the plane loop, and uses a 16-byte stride offset in ebx.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SPlane {
    float a;
    float b;
    float c;
    float d;
};

struct CPlaneList {
    SPlane* m_pData;
    int m_nCount;
};

extern float ClassifyBoxAgainstPlane(const CVector3* pMin, const CVector3* pMax, const SPlane* pPlane);

class CSceneNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual bool HasFlag(unsigned int nFlag);
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76();
    virtual void V77(); virtual void V78(); virtual void V79(); virtual void V80();
    virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88();
    virtual void V89();
    virtual void GetWorldBounds(CVector3* pMin, CVector3* pMax);
};

int TestNodeAgainstPlanes(CSceneNode* pNode, const CPlaneList* pPlanes) {
    if (pNode->HasFlag(0x100000)) {
        return pNode->HasFlag(0x80000) ? 2 : 1;
    }

    CVector3 vMin;
    CVector3 vMax;
    pNode->GetWorldBounds(&vMin, &vMax);

    for (int i = 0; i < pPlanes->m_nCount; ++i) {
        if (ClassifyBoxAgainstPlane(&vMin, &vMax, &pPlanes->m_pData[i]) > 0.0f) {
            return 0;
        }
    }

    return 2;
}
