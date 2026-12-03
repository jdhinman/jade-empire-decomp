// Function: je_render_005e0020
// Address:  0x005e0020 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:15:47.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0020
/*
 * Notes:
 * CDerived::SetTarget attaches or clears a 0x70-byte helper/wrapper node on a multiply-inherited render object (CDerived : public CBase1, public CBase2, where CBase2 sits at offset +0x04). When the incoming target pointer pArg is non-null, it allocates 0x70 bytes via operator new under an EH guard (state 0), performs the standard C++ null-checked multiple-inheritance pointer adjustment from CDerived* to CBase2* (+0x04), constructs CNode70((CBase2*)this, pArg), resets the EH state to -1, and dispatches the resulting pointer to virtual slot +0x8c (SetNode(pNode, 1)). When pArg is null, it skips allocation entirely and directly calls SetNode(0, 1) to clear the attached node. Modders hooking SetNode or inspecting CNode70 back-pointers should account for the +0x04 CBase2 subobject offset rather than assuming the owner pointer points to the start of CDerived.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CArg;
class CBase2;

class CNode70 {
public:
    uint8_t m_pad[0x70];
    CNode70(CBase2* pOwner, CArg* pArg);
};

class CBase1 {
public:
    virtual void V0();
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
    virtual void SetNode(CNode70* pNode, int32_t flag);
};

class CBase2 {
public:
    uint32_t m_val;
};

class CDerived : public CBase1, public CBase2 {
public:
    void SetTarget(CArg* pArg);
};

void CDerived::SetTarget(CArg* pArg) {
    if (pArg) {
        CNode70* pNode = new CNode70(this, pArg);
        SetNode(pNode, 1);
    } else {
        SetNode(0, 1);
    }
}
