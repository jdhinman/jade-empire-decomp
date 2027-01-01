// Function: je_render_005b2940
// Address:  0x005b2940 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:09.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2940
/*
 * Notes:
 * Allocates a 0xC4-byte renderer node, constructs it with the factory parent pointer, invokes virtual Init at vtable offset 0xBC, and returns the node. Sibling of the other 0xC4 factory at 005b2730; the bodies match and only the constructor target differs. Keep the allocation size and Init slot stable when extending the node. SEH state 0 covers new and the constructor. After construction the code always dereferences the node vtable, so this path assumes operator new succeeded or threw.
 */

#include "je_common.h"
class CParent_005b2940;
class CNode_005b2940 {
public:
    CNode_005b2940(CParent_005b2940* pParent);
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
class CParent_005b2940 {
public:
    CNode_005b2940* Create();
};
CNode_005b2940* CParent_005b2940::Create() {
    CNode_005b2940* p = new CNode_005b2940(this);
    p->Init();
    return p;
}
