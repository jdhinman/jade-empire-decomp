// Function: je_crt_00582ac0
// Address:  0x00582ac0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:47:28.729Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00582ac0
/*
 * Notes:
 * This destructor belongs to a GUI panel derived from the 0xe8-byte base destroyed by 0x0051e490. It writes the derived vtable, then if the owned pointer at +0xe8 is non-null it deletes that object through virtual slot 0 with flag 1. Unlike the sibling destructor at 0x005507c0, this one does not clear the pointer after delete, so a second destruction of the same panel would double-free unless the caller drops the panel. After the delete it calls the global manager at 0x00669ce0 with argument 0, then reads the unsigned short at +0x2f0 of the second global manager and calls 0x00669280 with that word and two zero arguments. The word is loaded with a 16-bit move, so the field is a uint16. EH state is 0 during the body and -1 before the base destructor. The function is thiscall, takes no stack arguments, and returns with a plain ret. Mods that swap the owned object must keep a virtual destructor in slot 0.
 */

struct Owned582ac0 {
    virtual ~Owned582ac0();
};
struct MgrA {
    void Notify(int n);
};
struct MgrB {
    char pad[0x2f0];
    unsigned short m_w;
    void Apply(unsigned short w, int a, int b);
};
extern MgrA* g_pMgrA582;
extern MgrB* g_pMgrB582;
struct Base582ac0 {
    virtual ~Base582ac0();
    char pad[0xe4];
};
struct Panel582ac0 : Base582ac0 {
    Owned582ac0* m_pOwned;
    virtual ~Panel582ac0();
};
Panel582ac0::~Panel582ac0() {
    if (m_pOwned != 0) {
        delete m_pOwned;
    }
    g_pMgrA582->Notify(0);
    g_pMgrB582->Apply(g_pMgrB582->m_w, 0, 0);
}
