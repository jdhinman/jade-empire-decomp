// Function: je_render_005b4050
// Address:  0x005b4050 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:11.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4050
/*
 * Notes:
 * Factory for a large 0x3C4-byte renderer node. Allocation, parent-linked construction, and virtual Init at vtable+0xBC follow the same template as the smaller node factories. Because the object is large, a wrong sizeof here immediately corrupts the heap. Keep Init at slot 47. SEH state 0 covers new and the constructor so a throw frees the block. Callers receive the initialized node pointer and should treat Init as the post-construct hook that registers the node with renderer state.
 */

#include "je_common.h"
class CParent_005b4050;
class CNode_005b4050 {
public:
    CNode_005b4050(CParent_005b4050* pParent);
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
    unsigned char m_data[0x3c0];
};
class CParent_005b4050 {
public:
    CNode_005b4050* Create();
};
CNode_005b4050* CParent_005b4050::Create() {
    CNode_005b4050* p = new CNode_005b4050(this);
    p->Init();
    return p;
}
