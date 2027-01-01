// Function: je_res_00661c40
// Address:  0x00661c40 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:25:38.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661c40
/*
 * Notes:
 * Virtual destructor for the second resource holder subclass. The body calls its Close helper to release the live resource, then the inlined base destructor restores the base vtable and destroys the 12-byte string at +0x04. The EH state is 0 during Close so a throw still destroys the string. This is the twin of the neighboring holder destructor and differs only by vtable identity and by which Close helper it calls. Callers include the matching resource-manager teardown path. Modders must keep the string at +0x04. The function is thiscall with plain ret.
 */

class CExoStringMemberB {
public:
    ~CExoStringMemberB();
    unsigned char m_data[12];
};

class CResHolderBaseB {
public:
    CExoStringMemberB m_sName;
    virtual ~CResHolderBaseB() {}
};

class CResHolderB : public CResHolderBaseB {
public:
    void Close();
    virtual ~CResHolderB();
};

CResHolderB::~CResHolderB() {
    Close();
}
