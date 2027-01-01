// Function: je_game_0041f9e0
// Address:  0x0041f9e0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:55.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f9e0
/*
 * Notes:
 * Sibling virtual destructor of 0x0041eed0. It writes the derived vtable, optionally notifies the non-owning helper at +0x28 through 0x004e8c80 with event id 0x1074, restores the intermediate-base vtable, and calls root destructor 0x005dea50. EH state 0 covers Notify. Caller 0x00421560 is the deleting wrapper. The only semantic difference from the sibling is the notify id, so the two types are parallel registrations on the same helper interface. Mods should not swap 0x1073 and 0x1074. Null helper is safe and still destroys the base. The helper is not deleted here.
 */

class Helper_0041f9e0 {
public:
    void Notify(unsigned int id);
};
class Root_0041f9e0 {
public:
    unsigned char pad[0x24];
    Helper_0041f9e0* m_p28;
    virtual ~Root_0041f9e0();
};
class Base_0041f9e0 : public Root_0041f9e0 {
public:
    virtual ~Base_0041f9e0() {}
};
class Cls_0041f9e0 : public Base_0041f9e0 {
public:
    virtual ~Cls_0041f9e0();
};
Cls_0041f9e0::~Cls_0041f9e0() {
    if (m_p28 != 0) {
        m_p28->Notify(0x1074);
    }
}
