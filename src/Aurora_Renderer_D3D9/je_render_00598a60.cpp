// Function: je_render_00598a60
// Address:  0x00598a60 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:16.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598a60
/*
 * Notes:
 * Virtual destructor for a renderer array holder. After installing the derived vtable, it frees the heap pointer at offset +0x38 even if that pointer is null, because the CRT free helper accepts null. The pointer is not cleared afterwards, so a second destructor pass would free a dangling pointer. The base destructor then runs to tear down the polymorphic base. Callers typically reach this through a scalar deleting destructor thunk. A sibling class at a nearby address uses the same layout and the same base destructor, differing only in the derived vtable address. Modders replacing the array allocator must keep the +0x38 offset and the unconditional free. The function is thiscall with plain ret.
 */

extern void __cdecl je_free(void* ptr);

class CRenderArrBase {
public:
    virtual ~CRenderArrBase();
};

class CRenderArrA : public CRenderArrBase {
public:
    unsigned char m_pad[0x34];
    void* m_pData;
    virtual ~CRenderArrA();
};

CRenderArrA::~CRenderArrA() {
    je_free(m_pData);
}
