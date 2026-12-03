// Function: je_game_0044d0c0
// Address:  0x0044d0c0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T16:41:14.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044d0c0
/*
 * Notes:
 * Default __thiscall constructor (this in ECX, no stack arguments, returns this in EAX because the class has a vtable) for a 124-byte polymorphic game-logic record. It installs the class vtable pointer at +0x00, default-constructs two embedded 16-byte reference records at +0x1c and +0x68 through an out-of-line constructor (je_res_00654d20, which zeroes all 16 bytes), and then initialises scalar members: eleven 32-bit fields (+0x04..+0x18, +0x34, +0x38, +0x48, +0x4c, +0x78) and the byte flag at +0x3c are cleared to 0, eight handle fields (+0x2c, +0x40, +0x44, +0x50..+0x5c, +0x64) receive the invalid-handle sentinel -1, and +0x60 is set to 1. The field at +0x30 is deliberately left untouched by this constructor. Under MSVC .NET 2003 /O2 the two constants are materialised once (xor eax,eax / or ecx,-1) and the stores are emitted grouped by constant register rather than in source order; the member constructor calls appear as lea ecx,[esi+off] / call with the vtable store scheduled between the first lea and its call. Modders extending this class must keep the declaration order and the pairing of the chained initialisers: either change alters the store sequence and the function no longer matches the retail binary.
 */

// Default constructor of CResHolder (game logic). The 16-byte resource
// reference record has its own constructor in another translation unit.
struct CResRef {
    char m_resRef[16];
    CResRef();
};

class CResHolder {
public:
    CResHolder();
    virtual void vfn_00();

    int32_t m_state04;
    int32_t m_state08;
    int32_t m_state0c;
    int32_t m_state10;
    int32_t m_state14;
    int32_t m_state18;
    CResRef m_ref1c;
    int32_t m_handle2c;
    int32_t m_unused30;
    int32_t m_state34;
    int32_t m_state38;
    int8_t m_flag3c;
    int8_t m_pad3d[3];
    int32_t m_state40;
    int32_t m_state44;
    int32_t m_state48;
    int32_t m_state4c;
    int32_t m_state50;
    int32_t m_state54;
    int32_t m_state58;
    int32_t m_state5c;
    int32_t m_state60;
    int32_t m_state64;
    CResRef m_ref68;
    int32_t m_state78;
};

CResHolder::CResHolder()
{
    m_state04 = m_state08 = 0;
    m_state0c = m_state10 = 0;
    m_state14 = m_state18 = 0;
    m_handle2c = -1;
    m_state34 = 0;
    m_state38 = 0;
    m_flag3c = 0;
    m_state40 = m_state44 = -1;
    m_state48 = 0;
    m_state4c = 0;
    m_state50 = -1;
    m_state54 = -1;
    m_state58 = -1;
    m_state5c = -1;
    m_state60 = 1;
    m_state64 = -1;
    m_state78 = 0;
}
