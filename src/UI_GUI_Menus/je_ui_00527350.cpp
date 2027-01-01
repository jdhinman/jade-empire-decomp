// Function: je_ui_00527350
// Address:  0x00527350 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:36:17.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527350
/*
 * Notes:
 * This virtual destructor releases a GUI object that owns a child control at +0x68 and embeds a destructor-bearing member at +0x14. If the child pointer is non-null it is deleted through vtable slot 0 with flag 1 and then cleared. The destructor then restores the base vtable and destroys the +0x14 member. Clearing the pointer only inside the non-null branch is required for the observed instruction order. Modders replacing the child must keep a scalar deleting destructor in slot 0 and the +0x68 pointer, otherwise this teardown will either leak the child or call the wrong virtual slot.
 */

class COwnedObj7350 {
public:
    virtual ~COwnedObj7350();
};
class CGuiMember14 {
public:
    ~CGuiMember14();
    unsigned char m_data[4];
};
class CGuiBase7350 {
public:
    virtual ~CGuiBase7350() {}
    unsigned char m_pad04[0x10];
    CGuiMember14 m_member;
};
class CGuiDerived7350 : public CGuiBase7350 {
public:
    unsigned char m_pad18[0x68 - 0x18];
    COwnedObj7350* m_pOwned;
    virtual ~CGuiDerived7350();
};
CGuiDerived7350::~CGuiDerived7350() {
    if (m_pOwned != 0) {
        delete m_pOwned;
        m_pOwned = 0;
    }
}
