// Function: je_render_0061ca50
// Address:  0x0061ca50 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:33:29.217Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ca50
/*
 * Notes:
 * Third copy of the renderer buffer destructor family. Derived vtable store, delete of owned pointers at +0x38 and +0x3c, then base destructor 0x0061af40. Caller 0x0061ca30 is the deleting wrapper. No null checks and no pointer clears. EH state 0 protects the base teardown if a free throws. Layout matches 0x00598ae0 and 0x00598b60; only the vtable identity differs. Mods inspecting these objects can share one field map: vtable at +0x00, base payload through +0x37, buffer A at +0x38, buffer B at +0x3c.
 */

class Base_0061ca50 {
public:
    virtual ~Base_0061ca50();
    unsigned char pad[0x34];
};
class Cls_0061ca50 : public Base_0061ca50 {
public:
    void* m_pA;
    void* m_pB;
    virtual ~Cls_0061ca50();
};
Cls_0061ca50::~Cls_0061ca50() {
    delete m_pA;
    delete m_pB;
}
