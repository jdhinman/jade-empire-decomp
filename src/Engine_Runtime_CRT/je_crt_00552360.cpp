// Function: je_crt_00552360
// Address:  0x00552360 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:49.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552360
/*
 * Notes:
 * Virtual destructor for a GUI/runtime derived class whose only extra state is a non-trivial member at offset +0xD4. The destructor body is empty: the compiler writes the derived vtable, destroys the +0xD4 member, then invokes the base destructor that lives at the end of the 0xD4-byte base subobject. The EH state machine exists so a throw in the member destructor still runs the base destructor. Callers typically reach this through a scalar deleting destructor thunk that is a separate function. Modders adding fields must place them after +0xD4 or the member destructor will run on the wrong address. The base size 0xD4 is required because the member destructor is invoked with lea ecx, [esi+0xD4]. The function is thiscall and returns with plain ret.
 */

class CGuiBase52360 {
public:
    virtual ~CGuiBase52360();
    unsigned char m_pad[0xd0];
};

class CGuiMemberD4 {
public:
    ~CGuiMemberD4();
    unsigned char m_data[4];
};

class CGuiDerived52360 : public CGuiBase52360 {
public:
    CGuiMemberD4 m_member;
    virtual ~CGuiDerived52360();
};

CGuiDerived52360::~CGuiDerived52360() {
}
