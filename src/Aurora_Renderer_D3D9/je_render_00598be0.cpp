// Function: je_render_00598be0
// Address:  0x00598be0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:17.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598be0
/*
 * Notes:
 * Virtual destructor for the second renderer array holder that shares its shape with the neighboring +0x38 class. After installing this class's derived vtable, it frees the heap pointer at offset +0x38 even if that pointer is null. The pointer is not cleared afterwards. The base destructor then runs. Callers typically reach this through a scalar deleting destructor thunk that is a separate function. The two sibling destructors differ only by vtable identity and by which deleting thunk calls them; their field offset and free behavior are the same. Modders replacing the array allocator must keep the +0x38 offset and the unconditional free. The function is thiscall with plain ret.
 */

extern void __cdecl je_free(void* ptr);

class CRenderArrBaseB {
public:
    virtual ~CRenderArrBaseB();
};

class CRenderArrB : public CRenderArrBaseB {
public:
    unsigned char m_pad[0x34];
    void* m_pData;
    virtual ~CRenderArrB();
};

CRenderArrB::~CRenderArrB() {
    je_free(m_pData);
}
