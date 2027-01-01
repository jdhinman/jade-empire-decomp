// Function: je_crt_004e3d60
// Address:  0x004e3d60 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:19:53.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3d60
/*
 * Notes:
 * This destructor belongs to a small owner object whose first dword at +0x00 is a header or owner pointer and whose +0x04 field is an embedded list. The destructor body invokes a Teardown helper on the whole object, which is the first thiscall in the listing, and only afterwards does the compiler destroy the list member. Destruction order is therefore body first, then the +0x04 list, which matches reverse construction order after the user body. EH state 0 is live during Teardown so a throw still unwinds the list. Callers include animation and game-logic paths that release these owners. When replacing the list type, keep the 4-byte header so the lea +4 remains valid, and keep Teardown as an explicit body call rather than folding it into the list destructor, or the call order will swap. ABI is thiscall, this in ECX, plain ret, no stack arguments.
 */

struct List {
    void* m_pHead;
    ~List();
};
struct Cls {
    int m_n00;
    List m_list;
    void Teardown();
    ~Cls();
};
Cls::~Cls() {
    Teardown();
}
