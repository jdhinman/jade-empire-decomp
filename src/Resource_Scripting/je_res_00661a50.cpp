// Function: je_res_00661a50
// Address:  0x00661a50 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:25:17.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661a50
/*
 * Notes:
 * Virtual destructor for a resource holder subclass. The body only calls Close to release the live resource. After Close returns, the compiler inlines the base destructor: it restores the base vtable at +0x00 and destroys the 12-byte string member at +0x04. The EH state is 0 while Close runs so a throw still destroys the string. Callers include resource-manager teardown. A sibling class uses the same layout with a different Close helper. Modders must keep the string at +0x04, because the destructor addresses it with lea ecx, [esi+4]. The derived vtable is installed on entry so virtual calls during Close dispatch to this class. The function is thiscall with plain ret.
 */

class CExoStringMember {
public:
    ~CExoStringMember();
    unsigned char m_data[12];
};

class CResHolderBaseA {
public:
    CExoStringMember m_sName;
    virtual ~CResHolderBaseA() {}
};

class CResHolderA : public CResHolderBaseA {
public:
    void Close();
    virtual ~CResHolderA();
};

CResHolderA::~CResHolderA() {
    Close();
}
