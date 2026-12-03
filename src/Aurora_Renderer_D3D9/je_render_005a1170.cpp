// Function: je_render_005a1170
// Address:  0x005a1170 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:09.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1170
/*
 * Notes:
 * Purpose: Queries a renderer object/node by ID in CAuroraRendererD3D9 and retrieves its world/local translation and rotation. Struct offsets: The virtual lookup at vtable offset 0x188 (slot 98, 4 bytes per entry) returns a RenderNode* (or NULL). Within RenderNode, offset +0x08 holds a 12-byte Vector3 position (3 floats) and offset +0x14 holds a 16-byte Quaternion (or Vector4) rotation (4 floats). ABI & codegen rationale: As a non-static member function on x86 MSVC .NET 2003, sub_005a1170 uses __thiscall (this in ECX, 3 stack parameters cleaned via ret 0xc) and returns int (BOOL) in EAX. Under /O2, the 12-byte struct copy preserves EAX via push/pop esi and lea edx,[eax+0x8], whereas the final 16-byte copy consumes EAX directly with add eax,0x14 because EAX is overwritten by 1 on return. Edge cases: Returns 0 immediately when GetNode(id) returns NULL; either outPos or outRot may independently be NULL without error, in which case that output is skipped and 1 is still returned.
 */

#include "je_common.h"

struct RenderNode {
    uint32_t pad[2];
    Vector3 pos;
    Quaternion rot;
};

class CAuroraRendererD3D9 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual RenderNode* GetNode(uint32_t id) = 0;

    int sub_005a1170(uint32_t id, Vector3* outPos, Quaternion* outRot);
};

int CAuroraRendererD3D9::sub_005a1170(uint32_t id, Vector3* outPos, Quaternion* outRot) {
    RenderNode* node = GetNode(id);
    if (!node) {
        return 0;
    }
    if (outPos) {
        *outPos = node->pos;
    }
    if (outRot) {
        *outRot = node->rot;
    }
    return 1;
}
