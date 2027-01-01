// Function: je_game_00681910
// Address:  0x00681910 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:38:55.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681910
/*
 * Notes:
 * Panel681910::OpenPanel creates the large child panel object of size 0x90c, passing the parent as owner, and keeps the pointer at offset 0x84. It then calls Attach with the new child, a zero, and a one, which likely registers or shows the child. Modders replacing this screen must keep the 0x90c allocation size and the +0x84 slot; a mismatched size will desync later field accesses. If allocation fails the stored pointer is null and Attach still runs, so callers should not assume the child exists. The owner pointer is the parent itself, which the child constructor uses to bind callbacks.
 */

class Panel681910;
class Child681910 {
public:
    char data[0x90c];
    Child681910(Panel681910* pOwner);
};
class Panel681910 {
public:
    char pad[0x84];
    Child681910* m_pChild;
    void Attach(Child681910* p, int a, int b);
    void OpenPanel();
};
void Panel681910::OpenPanel() {
    m_pChild = new Child681910(this);
    Attach(m_pChild, 0, 1);
}
