// Function: je_render_005e4410
// Address:  0x005e4410 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:12.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4410
/*
 * Notes:
 * Factory that allocates a 0xA8-byte renderer node, constructs it with the parent pointer, calls virtual Init at vtable+0xBC, and returns the node. Same create/init contract as the 005b node factories. Preserve sizeof 0xA8 and the Init vtable slot. SEH covers construction. The returned pointer is the constructed node; Init is the hook that finishes renderer registration after the constructor runs.
 */

#include "je_common.h"
class CParent_005e4410;
class CNode_005e4410 {
public:
    CNode_005e4410(CParent_005e4410* pParent);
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
    unsigned char m_data[0xa4];
};
class CParent_005e4410 {
public:
    CNode_005e4410* Create();
};
CNode_005e4410* CParent_005e4410::Create() {
    CNode_005e4410* p = new CNode_005e4410(this);
    p->Init();
    return p;
}
