// Function: je_game_0041eed0
// Address:  0x0041eed0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:54.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041eed0
/*
 * Notes:
 * Virtual destructor for a game-logic object derived through an intermediate base. On entry it writes the derived vtable, then if the helper pointer at +0x28 is non-null it calls Notify (0x004e8c80) with event id 0x1073. After the body it writes the intermediate-base vtable and calls the root destructor 0x005dea50. The helper pointer is non-owning: this destructor does not free it. EH state 0 covers the Notify call so a throw still runs the base destructor. Sibling 0x0041f9e0 is identical except for id 0x1074. Caller 0x004212e0 is the scalar deleting wrapper. Modders changing the unregister id must keep 0x1073 for this type; using the sibling id would notify the wrong event. A null helper skips the notify and still runs base teardown.
 */

class Helper_0041eed0 {
public:
    void Notify(unsigned int id);
};
class Root_0041eed0 {
public:
    unsigned char pad[0x24];
    Helper_0041eed0* m_p28;
    virtual ~Root_0041eed0();
};
class Base_0041eed0 : public Root_0041eed0 {
public:
    virtual ~Base_0041eed0() {}
};
class Cls_0041eed0 : public Base_0041eed0 {
public:
    virtual ~Cls_0041eed0();
};
Cls_0041eed0::~Cls_0041eed0() {
    if (m_p28 != 0) {
        m_p28->Notify(0x1073);
    }
}
