// Function: je_ui_005276e0
// Address:  0x005276e0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:52.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005276e0
/*
 * Notes:
 * Virtual destructor for a derived GUI object in UI_GUI_Menus.cpp. The object inherits a polymorphic base whose embedded UI subobject sits at +0x14 and is destroyed by je_ui_0052aab0. Derived fields are an owned polymorphic child pointer at +0x58 and a string/buffer member at +0x5C destroyed by je_render_005a1a50. On entry the destructor writes the derived vtable, then if +0x58 is non-null invokes vtable slot 0 with scalar-delete flag 1 and clears the slot. EH state 1 covers that body and the +0x5C member; after the string destructor the state drops to -1, the base vtable is restored, and the +0x14 base member is destroyed. Callers include several GUI teardown paths such as je_ui_0052cd30 and je_crt_00517f60. The owned child must implement a virtual destructor because the listing uses an indirect call rather than a direct destructor. Clearing +0x58 after delete prevents a second teardown from double-freeing the child. Modders adding derived members with destructors must place them so reverse destruction still happens before the base +0x14 member; otherwise EH funclets and the base vtable restore will run in the wrong order. The 0x18-byte base size (vtable, 0x10 pad, 4-byte subobject) is shared with related GUI bases in this address range.
 */

class COwned76e0 {
public:
    virtual ~COwned76e0();
};
class CGuiMember14_76e0 {
public:
    ~CGuiMember14_76e0();
    unsigned char m_data[4];
};
class CGuiBase76e0 {
public:
    virtual ~CGuiBase76e0() {}
    unsigned char m_pad04[0x10];
    CGuiMember14_76e0 m_member;
};
class CGuiStr5c {
public:
    ~CGuiStr5c();
};
class CGuiDerived76e0 : public CGuiBase76e0 {
public:
    unsigned char m_pad18[0x58 - 0x18];
    COwned76e0* m_pOwned;
    CGuiStr5c m_str;
    virtual ~CGuiDerived76e0();
};
CGuiDerived76e0::~CGuiDerived76e0() {
    if (m_pOwned != 0) {
        delete m_pOwned;
        m_pOwned = 0;
    }
}
