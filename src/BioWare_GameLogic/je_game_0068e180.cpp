// Function: je_game_0068e180
// Address:  0x0068e180 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:29.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e180
/*
 * Notes:
 * Default constructor for the same BioWare game-logic object whose destructor is je_game_006817d0. The constructor body is empty; all work is member initialization. The base subobject at +0x00 is constructed first through je_crt_00653480, the shared default constructor for the engine string/buffer type. Then members at +0x20, +0x2C, +0x38, and +0x58 are default-constructed with the same helper, advancing EH states 0 through 3 so a throw can unwind already-built strings. The final member at +0x64 is constructed through je_res_00654d20, a different constructor (typical of a 16-byte CResRef or similar POD-backed identifier) and it does not appear in the destructor, so that member is treated as trivially destructible. The constructor returns this in EAX and uses a thiscall ABI with no stack arguments. Because construction is implicit, modders adding a sixth owned string must place it so reverse destruction still matches the destructor's EH state numbers; inserting a field between existing members without updating both constructor and destructor will leak or double-destroy buffers. The 0x20-byte base size and the 12-byte gaps at +0x20/+0x2C/+0x58 are part of the live layout used by later game-logic code.
 */

class Str0068e180 {
public:
    Str0068e180();
    ~Str0068e180();
    unsigned char m_data[12];
};
class Base0068e180 {
public:
    Base0068e180();
    ~Base0068e180();
    unsigned char m_pad[0x20];
};
class Mem20_0068e180 {
public:
    Mem20_0068e180();
    ~Mem20_0068e180();
    unsigned char m_pad[0x2c - 0x20];
};
class Mem2c_0068e180 {
public:
    Mem2c_0068e180();
    ~Mem2c_0068e180();
    unsigned char m_pad[0x38 - 0x2c];
};
class Mem38_0068e180 {
public:
    Mem38_0068e180();
    ~Mem38_0068e180();
    unsigned char m_pad[0x58 - 0x38];
};
class Mem58_0068e180 {
public:
    Mem58_0068e180();
    ~Mem58_0068e180();
    unsigned char m_pad[0x64 - 0x58];
};
class Mem64_0068e180 {
public:
    Mem64_0068e180();
};
class Cls0068e180 : public Base0068e180 {
public:
    Mem20_0068e180 m20;
    Mem2c_0068e180 m2c;
    Mem38_0068e180 m38;
    Mem58_0068e180 m58;
    Mem64_0068e180 m64;
    Cls0068e180();
};
Cls0068e180::Cls0068e180() {}
