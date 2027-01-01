// Function: je_crt_00459400
// Address:  0x00459400 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:06.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459400
/*
 * Notes:
 * Apply at 0x00459400 writes the incoming integer into GameEntry+4, constructs a small polymorphic helper on the stack, and asks that helper to attach the GameEntry instance. The helper constructor writes a vtable, and the destructor restores it. Script opcode handling in 0x0049B770 constructs a GameEntry, stores the first popped value at +0, and calls Apply with the second value. Modders hooking Apply can intercept the stored field at +4 and the helper attach call. The method is thiscall, ret 4, and uses an SEH frame because the helper has a non-trivial destructor.
 */

#include "je_common.h"

class Helper {
public:
    Helper();
    ~Helper();
    void Attach(void* pOwner);
};

class GameEntry {
public:
    int m_nField0;
    int m_nField4;
    void Apply(int nValue);
};

void GameEntry::Apply(int nValue) {
    m_nField4 = nValue;
    Helper local;
    local.Attach(this);
}
