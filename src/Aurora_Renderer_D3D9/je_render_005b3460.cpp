// Function: je_render_005b3460
// Address:  0x005b3460 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:10.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3460
/*
 * Notes:
 * Factory for a 0xA0-byte renderer node. It news the object, constructs it with the parent this pointer, calls virtual Init at vtable+0xBC, and returns the pointer. The 0xA0 size includes the vtable. Modders extending this node must keep that size and the Init slot. SEH protects the constructor; the virtual call after the join assumes the object exists. This helper is the create path used when the parent wants a fully initialized node rather than a raw allocation.
 */

#include "je_common.h"
class CParent_005b3460;
class CNode_005b3460 {
public:
    CNode_005b3460(CParent_005b3460* pParent);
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
    unsigned char m_data[0x9c];
};
class CParent_005b3460 {
public:
    CNode_005b3460* Create();
};
CNode_005b3460* CParent_005b3460::Create() {
    CNode_005b3460* p = new CNode_005b3460(this);
    p->Init();
    return p;
}
