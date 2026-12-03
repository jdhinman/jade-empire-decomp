// Function: je_crt_0054bd90
// Address:  0x0054bd90 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T15:29:50.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bd90
/*
 * Notes:
 * Purpose: UI panel event/focus handler. When the event tag argument matches the primary event marker (const void*)1 or the relocated global sentinel &g_altTag, and the associated StateData record at UIPanel+0x1080 holds a non-negative signed value, it plays a contextual audio-feedback sequence: fetch sound record 7 with flag 0 from the SoundManager at UIPanel+0x28 via vtable slot 0 and finish playback (je_crt_005653b0), then obtain a query result from the same manager through a second zero-argument vtable dispatch, query resource id 7 out of it (je_crt_0055d9f0), label the returned handle with cue id 0x17687 (je_crt_00533b10), and finally raise three panel events with ids 5, 9 and 0x29 on the embedded sub-object at handle+0x2c4 (je_crt_00521f30), each passing the panel pointer (this) and a distinct global tag string. ABI: __thiscall, this in ECX, two stack args (arg1 unused, event tag in [esp+0x8]), callee-cleanup ret 0x8, no return value. Edge-case invariants: the StateData pointer at +0x1080 is dereferenced WITHOUT null check (callers guarantee validity); the >= test is signed (jl skip when value < 0); both vtable dispatches reuse the same SoundManager slot 0 through two distinct interface casts because the binary's object exposes different first-slot signatures at different call sites. Codegen quirk: MSVC .NET 2003 /O2 hoists a constant push for a following direct call above a preceding indirect vtable call when both live in one expression (Get0()->Query(7) emits push 0x7 before call DWORD PTR [eax]); splitting the chain into 'QueryRes *q = ...Get0(); HandleB *h = q->Query(7);' pins the push after the vtable call, which is the target order (97.87 -> 100).
 */

#include "je_common.h"

extern uint32_t g_altTag;
extern const char g_tagA[];
extern const char g_tagB[];
extern const char g_tagC[];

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

struct StateData {
    uint8_t pad_00[0x10];
    int32_t value;
};

class UIPanel {
public:
    uint8_t    pad_00[0x28];
    void      *m_soundMgr;
    uint8_t    pad_2C[0x1080 - 0x2C];
    StateData *m_state;

    void sub_0054bd90(int32_t arg1, const void *v);
};

void UIPanel::sub_0054bd90(int32_t /*arg1*/, const void *v) {
    if (v == (const void *)1 || v == &g_altTag) {
        if (m_state->value >= 0) {
            (reinterpret_cast<SndIfaceA *>(m_soundMgr))->Get7(7, 0)->Finish();
            QueryRes *q = (reinterpret_cast<SndIfaceB *>(m_soundMgr))->Get0();
            HandleB *h = q->Query(7);
            h->Label(0x17687);
            h->sub.Evt(5, this, g_tagA);
            h->sub.Evt(9, this, g_tagB);
            h->sub.Evt(0x29, this, g_tagC);
        }
    }
}
