// Function: je_render_00616580
// Address:  0x00616580 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:18.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00616580
/*
 * Notes:
 * Cdecl factory that heap-allocates a 0x54-byte renderer object and returns the constructed pointer. operator new is asked for 0x54 bytes; if it returns null the factory returns null without calling the constructor. On success the out-of-line constructor initializes the object and the factory returns that pointer in EAX. The EH frame exists because operator new and the constructor can throw; if the constructor throws, the runtime deletes the allocation. Callers store or immediately use the returned pointer and must tolerate a null result under allocation failure. Modders changing the object size must keep the 0x54 allocation in sync with the constructor's field writes, otherwise the constructor will overrun the block. The function takes no arguments and returns with plain ret.
 */

class CRenderFactoryObj {
public:
    CRenderFactoryObj();
    unsigned char m_data[0x54];
};

CRenderFactoryObj* __cdecl sub_00616580() {
    return new CRenderFactoryObj();
}
