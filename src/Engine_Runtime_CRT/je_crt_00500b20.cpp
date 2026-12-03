// Function: je_crt_00500b20
// Address:  0x00500b20 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:49.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500b20
/*
 * Notes:
 * Function je_crt_00500b20 (sub_00500b20) is a 79-byte __thiscall member function taking a single 1-byte unsigned argument (uint8_t, cleaned via ret 0x4). At offset 0x90 of the owning class lies a pointer to a polymorphic sub-object (CInnerObj*). When m_pObj is non-null and the input byte equals 0xFE, the method invokes virtual slot 36 (vtable offset 0x90) with arguments (0, 0, 0, 3) to perform teardown/notification, executes delete m_pObj (emitting a null guard plus scalar deleting destructor call at vtable offset 0x0 with flag 1), and clears m_pObj to NULL. Note that MSVC 2003 reloads [esi+0x90] before the delete null check because the virtual call could alias this. For any other byte value or when m_pObj is null, the function delegates directly to the sibling member method je_crt_004ff820(a) using the same ecx this pointer.
 */

#include "je_common.h"

class CInnerObj {
public:
    virtual ~CInnerObj();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36(int, int, int, int);
};

class COuterObj {
public:
    uint8_t m_pad[0x90];
    CInnerObj* m_pObj;

    void je_crt_004ff820(uint8_t a);
    void sub_00500b20(uint8_t a);
};

void COuterObj::sub_00500b20(uint8_t a) {
    if (m_pObj && a == 0xFE) {
        m_pObj->V36(0, 0, 0, 3);
        delete m_pObj;
        m_pObj = 0;
    } else {
        je_crt_004ff820(a);
    }
}
