// Function: je_render_005b2730
// Address:  0x005b2730 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:07.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2730
/*
 * Notes:
 * Renderer factory that heap-allocates a 0xC4-byte scene node, constructs it with the owning parent pointer, then invokes virtual Init at vtable offset 0xBC (slot 47) before returning the new node. MSVC new still emits the null check around the constructor even though a failed allocation would crash on the subsequent virtual call; callers treat the result as a live node. The SEH state is 0 across operator new and the constructor so a throwing constructor frees the block. Modders adding fields to this node type must keep sizeof 0xC4 and the Init slot at 0xBC; moving Init in the vtable silently breaks every factory of this family. The parent pointer passed to the constructor is the factory this, so node lifetime is tied to that owner.
 */

#include "je_common.h"
class CParent_005b2730;
class CNode_005b2730 {
public:
    CNode_005b2730(CParent_005b2730* pParent);
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual void Init();
    unsigned char m_data[0xc0];
};
class CParent_005b2730 {
public:
    CNode_005b2730* Create();
};
CNode_005b2730* CParent_005b2730::Create() {
    CNode_005b2730* p = new CNode_005b2730(this);
    p->Init();
    return p;
}
