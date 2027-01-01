// Function: je_game_0047a3e0
// Address:  0x0047a3e0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:44:52.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a3e0
/*
 * Notes:
 * Game-logic opener that creates a 0xf0-byte child object and attaches it to the controller. The method is __thiscall with one stack argument, matching the ApplyResRef-style caller at 0x0048fd70. It allocates the child, constructs it with this owner and the incoming argument, stores the pointer at +0x5c, and then calls Show with that pointer and the constants 1 and 1. A null allocation skips construction and stores null. The SEH frame covers the child constructor so a throwing constructor frees the block. Mods that change the child size or constructor signature must update this site. Like the GUI twin, Open overwrites +0x5c without releasing a previous child, so repeated calls leak unless the caller destroys the old object first.
 */

class Cls_0047a3e0;
class Panel_0047a3e0 {
public:
    Panel_0047a3e0(Cls_0047a3e0* pOwner, void* pArg);
    unsigned char pad[0xf0];
};
class Cls_0047a3e0 {
public:
    unsigned char pad[0x5c];
    Panel_0047a3e0* m_pPanel;
    void Open(void* pArg);
    void Show(Panel_0047a3e0* pPanel, int b, int c);
};
void Cls_0047a3e0::Open(void* pArg) {
    m_pPanel = new Panel_0047a3e0(this, pArg);
    Show(m_pPanel, 1, 1);
}
