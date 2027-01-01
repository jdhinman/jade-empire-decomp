// Function: je_render_005b20e0
// Address:  0x005b20e0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:45.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b20e0
/*
 * Notes:
 * Derived Aurora render-object destructor that releases a primary resource handle before chaining to the base destructor. Offset +0x00 holds the handle or node-type word; a zero value skips ReleaseHandle. After a successful release the field is cleared so the base destructor, which repeats a similar null check, becomes a no-op for that handle. The base destructor then frees remaining arrays, subobjects, and texture references. Callers include higher-level scene teardown paths. Because the handle is cleared before the base destructor runs, a hook that skips the clear will cause the base destructor to release the same handle a second time. The function is thiscall, returns with plain ret, and relies on the EH frame only to unwind the base subobject if ReleaseHandle throws.
 */

class CRenderMesh {
public:
    void* m_pHandle00;
    void ReleaseHandle();
    ~CRenderMesh();
};

class CRenderMeshDerived : public CRenderMesh {
public:
    ~CRenderMeshDerived();
};

CRenderMeshDerived::~CRenderMeshDerived() {
    if (m_pHandle00 != 0) {
        ReleaseHandle();
    }
    m_pHandle00 = 0;
}
