// Function: je_crt_0058b4c0
// Address:  0x0058b4c0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:29:41.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b4c0
/*
 * Notes:
 * stdcall callback taking one pointer argument, cleaned with ret 4. It constructs a temporary sender object with a vtable, then invokes SendId (0x00519700) with the 32-bit identifier stored at argument+4 and a by-value CId copied from the global invalid-id sentinel. The CId copy constructor is the source of the cmp eax, global-address / je skip sequence: self-copy is skipped, otherwise the sentinel dword is loaded from the global. The sender temporary is 8 bytes on the stack because of the vtable plus alignment/EH spill, and /EHsc installs a frame because the by-value CId and the temporary have non-trivial lifetime. Caller 0x0058b720 is the surrounding CRT/UI path. Modders intercepting this helper should preserve the +4 id field on the message and the invalid-id global; passing a live object id instead of the sentinel would retarget the feedback send. The function does not inspect other message fields.
 */

struct CId {
    unsigned int m_nVal;
    CId(const CId& rhs) {
        if (this != &rhs) {
            m_nVal = rhs.m_nVal;
        }
    }
};
extern CId g_idInvalid;
struct CMsg {
    unsigned int m_n00;
    unsigned int m_nId;
};
struct CSender {
    CSender() {}
    virtual ~CSender() {}
    void SendId(unsigned int nId, CId idTarget);
};
void __stdcall sub_0058b4c0(CMsg* pMsg) {
    CSender().SendId(pMsg->m_nId, g_idInvalid);
}
