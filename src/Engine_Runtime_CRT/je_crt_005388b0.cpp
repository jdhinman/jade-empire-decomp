// Function: je_crt_005388b0
// Address:  0x005388b0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:32.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005388b0
/*
 * Notes:
 * This is the virtual destructor of a derived animation/control object. On entry it writes the derived vtable and, if the owned pointer at +0x98 is non-null, invokes that object's scalar deleting destructor with flag 1 and then stores null back to +0x98. After the owned object is released, control transfers to the base destructor. The function is thiscall with no stack arguments and a plain ret, guarded by an SEH frame at state 0. Modders replacing the owned object must keep a virtual destructor in slot 0 and the +0x98 pointer, because this teardown path always deletes through the vtable rather than a named free helper.
 */

class COwnedObj388b0 {
public:
    virtual ~COwnedObj388b0();
};
class CAnimBase388b0 {
public:
    virtual ~CAnimBase388b0();
};
class CAnimDerived388b0 : public CAnimBase388b0 {
public:
    unsigned char m_pad04[0x94];
    COwnedObj388b0* m_pOwned;
    virtual ~CAnimDerived388b0();
};
CAnimDerived388b0::~CAnimDerived388b0() {
    delete m_pOwned;
    m_pOwned = 0;
}
