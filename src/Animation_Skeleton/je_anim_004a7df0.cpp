// Function: je_anim_004a7df0
// Address:  0x004a7df0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:38.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7df0
/*
 * Notes:
 * Animation forwarder at 0x004A7DF0. this is ECX, one pointer argument, ret 4. The method reserves a 16-byte stack temporary, passes the address of that temporary and the original argument to the subobject at this+0x60, and returns. Callee 0x00655020 fills or consumes the temporary. Callers include 0x004ABA50, 0x004C09B0, and 0x004FD870. The incoming argument is loaded before the frame adjust so it survives the sub esp,0x10. Modders changing the subobject offset or the temporary size will break the lea/push pair. The function does not return a value; any result is written through the temporary or the argument object.
 */

struct CAnimBuf {
    int m_nWords[4];
};
struct CAnimSub {
    void Forward(CAnimBuf* pBuf, void* pArg);
};
struct CAnimOwner {
    char m_pad[0x60];
    CAnimSub m_sub;
    void Fwd(void* pArg);
};
void CAnimOwner::Fwd(void* pArg) {
    CAnimBuf buf;
    m_sub.Forward(&buf, pArg);
}
