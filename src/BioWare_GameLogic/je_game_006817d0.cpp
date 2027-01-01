// Function: je_game_006817d0
// Address:  0x006817d0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:24.263Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006817d0
/*
 * Notes:
 * This is the destructor for a BioWare game-logic object that owns four embedded string-or-buffer members sitting on a 0x20-byte base subobject. Layout recovered from the listing: base occupies +0x00..+0x1F and is destroyed last; members live at +0x20 (12 bytes), +0x2C (12 bytes), +0x38 (0x20 bytes of span before the next member), and +0x58. Each of those five subobjects is torn down through the same out-of-line helper at je_render_005a1a50, which releases an owned character buffer. The destructor body itself is empty; MSVC 2003 /EHsc therefore emits the standard fs:0 unwind frame, stores this for the funclets, writes EH state 3, and destroys members in reverse declaration order before dropping to state -1 and destroying the base. There is no vtable rewrite, so the type is non-polymorphic. A paired constructor at je_game_0068e180 default-constructs the same four members plus a fifth POD-like subobject at +0x64. Modders who insert fields must preserve reverse destruction order and the 12-byte / 0x20-byte member spacing, otherwise EH state numbers and unwind funclets will not match the original binary. Partial construction is safe because each member destructor is only invoked after its matching constructor completed.
 */

class Str006817d0 {
public:
    ~Str006817d0();
    unsigned char m_data[12];
};
class Base006817d0 {
public:
    ~Base006817d0();
    unsigned char m_pad[0x20];
};
class Mem20_006817d0 {
public:
    ~Mem20_006817d0();
    unsigned char m_pad[0x2c - 0x20];
};
class Mem2c_006817d0 {
public:
    ~Mem2c_006817d0();
    unsigned char m_pad[0x38 - 0x2c];
};
class Mem38_006817d0 {
public:
    ~Mem38_006817d0();
    unsigned char m_pad[0x58 - 0x38];
};
class Mem58_006817d0 {
public:
    ~Mem58_006817d0();
};
class Cls006817d0 : public Base006817d0 {
public:
    Mem20_006817d0 m20;
    Mem2c_006817d0 m2c;
    Mem38_006817d0 m38;
    Mem58_006817d0 m58;
    ~Cls006817d0();
};
Cls006817d0::~Cls006817d0() {}
