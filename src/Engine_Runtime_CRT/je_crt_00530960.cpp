// Function: je_crt_00530960
// Address:  0x00530960 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T15:41:19.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530960
/*
 * Notes:
 * Purpose: main-object event dispatcher. If the second signed parameter arg2 < 1, or the state-query callback SubA::Fn(MainObj+0xe3e4) invoked on the embedded sub-object pair (+0xe3e4 receiver, +0xe3f0 argument) returns zero, the function raises notification m_00530200(this, 0, 1) via a single shared tail block reached from both the guard's jl edge and the callback-gate's je edge. On a non-zero callback result it instead posts global subsystem activity (GlobalSys->m_pInner->Method1(1) through the g_pGlobalSys double-indirect global) and plays a UI sound sequence through the SoundManager at +0x28: vtable slot 0 fetch of sound 7 with flag 0 finished by je_crt_005653b0, a second zero-argument slot-0 dispatch yielding a query object, Query(7) (je_crt_0055d9f0), Label(0x1e339) on the returned handle (je_crt_00533b10), and event id 0x29 with the panel pointer and a relocated tag address on the sub-object at handle+0x2c4 (je_crt_00521f30). ABI: __thiscall, ECX=this, two stack args (arg1 unused, arg2 tested at [esp+8]), callee-cleanup ret 0x8, void return. Edge cases: arg2 is signed (cmp 1 / jl); the +0xe3e4/+0xe3f0 sub-objects are embedded (lea, never null-checked); the sound-chain objects are assumed valid after a non-zero callback (no null checks); the notification fires exactly once per path. Codegen quirks (MSVC .NET 2003 /O2): writing the notify as an if/else arm caused C2 to CSE the two literal-1 pushes and hoist one above the branch (95.65); expressing notify as the single common successor (fallthrough after the guarded chain with return) keeps push 0x1 adjacent to each call, byte-identical at 100. The Get0()->Query(7) chain must be split into two statements or C2 hoists push 0x7 above the preceding indirect call.
 */

#include "je_common.h"

struct InnerObj {
    void Method1(int32_t a);
};
struct GlobalSys {
    uint8_t pad00[0xb4];
    InnerObj *m_pInner;
};
extern GlobalSys *g_pGlobalSys;

struct SubB { uint8_t d; };
struct SubA {
    uint8_t opaque[0xC];
    int32_t Fn(SubB *b);
};

struct HandleA { void Finish(); };
struct EvtSub  { void Evt(int32_t id, void *panel, const char *tag); };
struct HandleB {
    uint8_t pad_00[0x2C4];
    EvtSub  sub;
    void    Label(int32_t id);
};
struct QueryRes { HandleB *Query(int32_t id); };
struct SndIfaceA { virtual HandleA  *Get7(int32_t a, int32_t b); };
struct SndIfaceB { virtual QueryRes *Get0(); };

extern const char g_tag29[];

class MainObj {
public:
    uint8_t    pad_00[0x28];
    void      *m_soundMgr;
    uint8_t    pad_2C[0xE3E4 - 0x2C];
    SubA       m_sub;
    SubB       m_sub2;
    uint8_t    pad_E3F1[0x40];

    void m_00530200(int32_t a, int32_t b);
    void sub_00530960(int32_t arg1, int32_t arg2);
};

void MainObj::sub_00530960(int32_t /*arg1*/, int32_t arg2) {
    if (arg2 >= 1) {
        g_pGlobalSys->m_pInner->Method1(1);
        if (m_sub.Fn(&m_sub2) != 0) {
            (reinterpret_cast<SndIfaceA *>(m_soundMgr))->Get7(7, 0)->Finish();
            QueryRes *q = (reinterpret_cast<SndIfaceB *>(m_soundMgr))->Get0();
            HandleB *h = q->Query(7);
            h->Label(0x1e339);
            h->sub.Evt(0x29, this, g_tag29);
            return;
        }
    }
    this->m_00530200(0, 1);
}
