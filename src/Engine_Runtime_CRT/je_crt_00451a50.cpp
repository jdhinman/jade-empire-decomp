// Function: je_crt_00451a50
// Address:  0x00451a50 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:16:05.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451a50
/*
 * Notes:
 * Subsystem: Game Event Queue / Parameter Packing (Engine_Runtime_CRT.cpp).
 * Role: Packs nine caller-supplied scalar parameters together with default sentinel/zero fields into a `0x40`-byte stack-allocated `CEventPayload` structure and dispatches it via `QueueEvent` (`0x451970`).
 * 
 * Parameters & Local Struct Layout (`0x40` bytes at `[esp+0x00..0x3f]`):
 * - `+0x00..+0x18`: `nArg0..nArg6` (first seven parameters copied directly into slots `0..6`).
 * - `+0x1c`: initialized to `-1` (`0xffffffff`, invalid/default handle sentinel).
 * - `+0x20`: zero-initialized.
 * - `+0x24`: `nArg7`.
 * - `+0x28`: `nArg8`.
 * - `+0x2c..+0x38`: four consecutive zero-initialized fields (`+0x3c` left uninitialized padding/reserved).
 * - Passes `&payload` to `CEventDispatcher::QueueEvent(CEventPayload*)` (`0x451970`) preserving `this` in `ecx`, then restores the `0x40`-byte frame and returns `ret 0x24`.
 * 
 * Compiler Codegen & Modding Notes:
 * Completely straight-line (`0` branches) with no callee-saved register spills. MSVC 7.1 interleaves parameter loads into `eax`/`edx`, clears `eax` once via `xor eax, eax` for all five zeroed fields, and schedules the `-1` and `nArg8` writes immediately after `push eax` (`&payload`). Modders injecting custom engine events can hook `QueueEvent` (`0x451970`) and inspect this exact `0x40`-byte payload layout.
 */

struct CEventPair {
    int m_nFirst;
    int m_nSecond;
};

struct CEventPayload {
    int m_nField00;
    CEventPair m_pair1;
    CEventPair m_pair2;
    CEventPair m_pair3;
    int m_nField1c;
    int m_nField20;
    int m_nField24;
    int m_nField28;
    int m_nField2c;
    int m_nField30;
    int m_nField34;
    int m_nField38;
    int m_nField3c;
};

class CEventDispatcher {
public:
    void QueueEvent(CEventPayload* pPayload);
    void DispatchParams(int nArg0, CEventPair pair1, CEventPair pair2, CEventPair pair3,
                        int nArg7, int nArg8);
};

void CEventDispatcher::DispatchParams(int nArg0, CEventPair pair1, CEventPair pair2, CEventPair pair3,
                                      int nArg7, int nArg8) {
    CEventPayload payload;
    payload.m_nField00 = nArg0;
    payload.m_pair1 = pair1;
    payload.m_pair2 = pair2;
    payload.m_pair3 = pair3;
    payload.m_nField1c = -1;
    payload.m_nField20 = 0;
    payload.m_nField24 = nArg7;
    payload.m_nField28 = nArg8;
    payload.m_nField2c = 0;
    payload.m_nField30 = 0;
    payload.m_nField34 = 0;
    payload.m_nField38 = 0;
    QueueEvent(&payload);
}
