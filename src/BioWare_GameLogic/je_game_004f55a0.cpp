// Function: je_game_004f55a0
// Address:  0x004f55a0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:43:31.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f55a0
/*
 * Notes:
 * Obj4f55a0 destructor releases two owned polymorphic children, one at +0x28 on the derived object and one at +0x04 on the base. It first writes the derived vtable, clears the integer at +0x1c, deletes the +0x28 child with flag 1 if present, then nulls that slot. The base destructor then restores the base vtable, deletes the +0x04 child, and nulls it. Modders must keep both ownership slots; leaking either child is a heap leak, and double-delete is avoided by the null stores. The +0x1c clear is part of derived teardown and may be a state flag consumers read during destruction. Callers should not free the children themselves before this destructor.
 */

class Child4f {
public:
    virtual ~Child4f();
};
class Base4f {
public:
    virtual ~Base4f();
    Child4f* m_pChild;
    char pad[0x1c - 8];
    int m_nField1c;
    char pad2[0x28 - 0x20];
    Child4f* m_pOther;
};
class Obj4f55a0 : public Base4f {
public:
    ~Obj4f55a0();
};
Base4f::~Base4f() {
    if (m_pChild != 0) {
        delete m_pChild;
    }
    m_pChild = 0;
}
Obj4f55a0::~Obj4f55a0() {
    m_nField1c = 0;
    if (m_pOther != 0) {
        delete m_pOther;
    }
    m_pOther = 0;
}
