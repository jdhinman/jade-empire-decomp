// Function: je_game_00535700
// Address:  0x00535700 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:24:03.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00535700
/*
 * Notes:
 * Default constructor for a game/UI panel subclass. It first runs the base constructor that fills the 0x2C4-byte base subobject, then installs the derived vtable, then constructs the non-trivial member at offset +0x2C8. After that member is live, the float at +0x2C4 is set to -1.0f, which is the usual unset-timer or unset-alpha sentinel. The EH frame exists because the member has a destructor; if the member constructor throws, the runtime destroys the base. The constructor returns this in EAX. Callers embed or allocate this panel and rely on the -1.0f sentinel until a later setter writes a real value. Modders must keep +0x2C4 and +0x2C8 adjacent, because the member constructor is invoked with lea ecx, [esi+0x2C8] immediately after the vtable store.
 */

class CGamePanelBase {
public:
    CGamePanelBase();
    virtual ~CGamePanelBase();
    unsigned char m_pad[0x2c0];
};

class CGamePanelMember {
public:
    CGamePanelMember();
    ~CGamePanelMember();
    unsigned char m_data[4];
};

class CGamePanel35700 : public CGamePanelBase {
public:
    float m_fField2C4;
    CGamePanelMember m_member;
    CGamePanel35700();
};

CGamePanel35700::CGamePanel35700() {
    m_fField2C4 = -1.0f;
}
