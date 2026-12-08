// Function: je_ai_00568050
// Address:  0x00568050 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:40:28.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00568050
/*
 * Notes:
 * AI_Pathing_WalkMesh.cpp sub_00568050 is a small handle-based dispatch routine used by the walk-mesh pathing code. The object is a dispatcher whose sub-object pointer lives at +0x28; the handle values it accepts are the addresses of three embedded sub-objects at +0xa00, +0xcc4 and +0xf88. The caller passes a handle (likely a pointer to one of those embedded interfaces) plus one extra argument. On a match, the dispatcher forwards a request id (0x1fcd0, 0x1fcd1 or 0x1fcd2) to the target through virtual slot 0, receives back a completion object and invokes its no-argument Finish() member. The three ids differ by one, suggesting a family of related requests (e.g. per-subsystem refresh/flush). Unmatched handles simply return, so the routine is a safe no-op for foreign interfaces. The vtable-slot-0 call and the field offsets are the important invariants for modding: any reimplementation must keep the target pointer at +0x28 and the three embedded interface addresses, or the dispatch silently stops firing.
 */

#include "je_common.h"

// AI_Pathing_WalkMesh.cpp - sub_00568050 (0x00568050, 100 bytes).
// Handle dispatcher: a 32-bit handle is matched against three fixed
// offsets inside this object (0xa00, 0xcc4, 0xf88). Each match forwards
// a distinct request id to the sub-object at +0x28 via its first vtable
// slot, then hands the returned object to a second member call before
// returning. Unmatched handles fall through to a bare return.

class IRequestTarget {
public:
    virtual void* Dispatch(int id);
};

class ICompletionSink {
public:
    void Finish();
};

struct HandleDispatcher {
    char m_pad00[0x28];
    IRequestTarget* m_pTarget;

    void Route(int handle, int extra);
};

void HandleDispatcher::Route(int handle, int extra) {
    if (handle == (int)this + 0xa00) {
        ICompletionSink* sink = (ICompletionSink*)m_pTarget->Dispatch(0x1fcd0);
        sink->Finish();
        return;
    }
    if (handle == (int)this + 0xcc4) {
        ICompletionSink* sink = (ICompletionSink*)m_pTarget->Dispatch(0x1fcd1);
        sink->Finish();
        return;
    }
    if (handle == (int)this + 0xf88) {
        ICompletionSink* sink = (ICompletionSink*)m_pTarget->Dispatch(0x1fcd2);
        sink->Finish();
    }
}
