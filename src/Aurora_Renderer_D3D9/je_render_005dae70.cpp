// Function: je_render_005dae70
// Address:  0x005dae70 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:07.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dae70
/*
 * Notes:
 * Out-of-line constructor for the primary Aurora D3D9 renderer base. It writes the vtable at +0x00, constructs the 0x60-byte member at +0x04, then initializes five integer slots to -1 in the order +0x74, +0x70, +0x6C, +0x64, +0x68. Those -1 values are unset resource or state sentinels. The constructor returns this in EAX. A factory later heap-allocates a 0x88-byte derived object and calls this constructor for the primary base. The EH frame exists so a throw in the member constructor can unwind the root subobject. Modders must keep the five sentinel offsets and the -1 stores; later renderer setup treats any other value as a live handle. The member at +0x04 must remain 0x60 bytes so the sentinels stay at +0x64 through +0x74.
 */

class CAuroraRoot {
public:
    virtual void PrimaryMethod();
    ~CAuroraRoot();
};

class CAuroraMember4 {
public:
    CAuroraMember4();
    ~CAuroraMember4();
    unsigned char m_data[0x60];
};

class CAuroraD3D9Base : public CAuroraRoot {
public:
    CAuroraMember4 m_member;
    int m_nField64;
    int m_nField68;
    int m_nField6C;
    int m_nField70;
    int m_nField74;
    CAuroraD3D9Base();
};

CAuroraD3D9Base::CAuroraD3D9Base() {
    m_nField74 = -1;
    m_nField70 = -1;
    m_nField6C = -1;
    m_nField64 = -1;
    m_nField68 = -1;
}
