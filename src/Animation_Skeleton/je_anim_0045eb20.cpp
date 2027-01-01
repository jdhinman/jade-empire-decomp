// Function: je_anim_0045eb20
// Address:  0x0045eb20 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:39.979Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045eb20
/*
 * Notes:
 * Animation forwarder at 0x0045EB20. this is ECX, four stack dwords, ret 0x10. The method builds a 16-byte stack temporary and calls the subobject at this+0x0C with the temporary address and the address of the first argument. Because the four arguments are contiguous on the stack, the callee can read a, b, c, and d through that pointer. Caller 0x004625C0 uses this path. The callee is the same 0x00655020 used by 0x004A7DF0, but this wrapper exposes four integer arguments rather than one pointer. Modders must keep ret 0x10 and the +0x0C subobject offset. The temporary is uninitialized on entry; the callee is responsible for filling it.
 */

struct CAnimBuf {
    int m_nWords[4];
};
struct CAnimSub {
    void Forward(CAnimBuf* pBuf, int* pArg);
};
struct CAnimOwner {
    char m_pad[0xc];
    CAnimSub m_sub;
    void Fwd(int a, int b, int c, int d);
};
void CAnimOwner::Fwd(int a, int b, int c, int d) {
    CAnimBuf buf;
    m_sub.Forward(&buf, &a);
}
