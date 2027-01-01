// Function: je_render_005b2860
// Address:  0x005b2860 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:08.340Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2860
/*
 * Notes:
 * Renderer factory that allocates a 0x80-byte node, constructs it with the parent this pointer, then calls virtual Init at vtable+0xBC and returns the node. This is the same factory template as the neighboring 0xC4 and 0xA8 node creators; only the allocation size and constructor callee change. Modders must preserve sizeof 0x80 including the vtable pointer. Because Init is virtual slot 47, inserting virtual methods above it retargets every factory in this group. The SEH frame covers new plus construction so a throwing constructor releases the heap block. A null return from new is not handled after the join; the virtual call assumes allocation succeeded.
 */

#include "je_common.h"
class CParent_005b2860;
class CNode_005b2860 {
public:
    CNode_005b2860(CParent_005b2860* pParent);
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
    unsigned char m_data[0x7c];
};
class CParent_005b2860 {
public:
    CNode_005b2860* Create();
};
CNode_005b2860* CParent_005b2860::Create() {
    CNode_005b2860* p = new CNode_005b2860(this);
    p->Init();
    return p;
}
