// Function: je_render_005b1eb0
// Address:  0x005b1eb0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:06.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1eb0
/*
 * Notes:
 * Virtual destructor for a renderer owner object that holds a polymorphic child pointer at offset +0x44. After installing the derived vtable, it deletes the child if the pointer is non-null. The delete compiles to a null check, a vtable load, and an indirect call of the child's scalar deleting destructor with flag 1, which both destroys and frees the child. The pointer is not cleared afterwards. The base destructor then runs. Callers typically reach this through a scalar deleting destructor thunk. Modders who replace the child type must keep a virtual destructor at vtable slot 0, because this teardown always dispatches through slot 0 with flag 1. The function is thiscall with plain ret.
 */

class COwnedObj {
public:
    virtual ~COwnedObj();
};

class CRenderOwnerBase {
public:
    virtual ~CRenderOwnerBase();
};

class CRenderOwner1EB0 : public CRenderOwnerBase {
public:
    unsigned char m_pad[0x40];
    COwnedObj* m_pOwned;
    virtual ~CRenderOwner1EB0();
};

CRenderOwner1EB0::~CRenderOwner1EB0() {
    delete m_pOwned;
}
