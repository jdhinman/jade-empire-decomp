// Function: je_crt_0053c2a0
// Address:  0x0053c2a0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:51.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c2a0
/*
 * Notes:
 * GUI helper that opens a large child panel. The method is __thiscall with one stack argument and ret 4. It allocates 0x1798 bytes, constructs a panel with this owner and the caller argument, and stores the resulting pointer at +0x54. It then calls Show with that same pointer plus the constants 1 and 1. If operator new returns null, the constructor is skipped and a null pointer is stored and forwarded. The EH frame exists because the panel constructor runs under unwind state 0; if it throws, the allocated block is released by the new-expression cleanup. Mods that replace the panel class must keep the 0x1798 allocation size and the two-argument constructor, otherwise this opener will construct the wrong type. The owner pointer at +0x54 is overwritten without first deleting any previous panel, so callers must not invoke Open twice without an intervening teardown.
 */

class Cls_0053c2a0;
class Panel_0053c2a0 {
public:
    Panel_0053c2a0(Cls_0053c2a0* pOwner, void* pArg);
    unsigned char pad[0x1798];
};
class Cls_0053c2a0 {
public:
    unsigned char pad[0x54];
    Panel_0053c2a0* m_pPanel;
    void Open(void* pArg);
    void Show(Panel_0053c2a0* pPanel, int b, int c);
};
void Cls_0053c2a0::Open(void* pArg) {
    m_pPanel = new Panel_0053c2a0(this, pArg);
    Show(m_pPanel, 1, 1);
}
