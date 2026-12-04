// Function: je_ui_00436600
// Address:  0x00436600 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:08:08.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436600
/*
 * Notes:
 * Purpose: advances the UI menu selection bookkeeping. On entry reads the current menu index from this+0x2c4. If that slot is unoccupied (first dword == -1), the whole menu is reset via tail call to Reset(), which fills all 11 64-byte slots with defaults (-1,-1,0,byte0,1.0f,0,0,1 and zeros) and zeroes m_2c0/m_2c4. Otherwise it scans forward from cur+1 (wrapping 0..9) for the next unoccupied slot; the found index (or cur if the scan wraps) is converted to m_2c0 = found-1, clamped to 9 when negative. Invariants: slot count is 11, slot stride 64 bytes, search range 0..9, sentinel empty value -1. Edge cases: cur out of 0..9 would read out of bounds; empty current slot triggers full reset instead of search; found index 0 yields m_2c0=9. Compiler quirks: MSVC 7.1 keeps cur in esi (callee-saved) across the tail call and loop; first candidate must be computed in eax then saved to edx, requiring a distinct `first` variable; epilogue must store m_2c0 before the conditional 9 store.
 */

struct Obj {
    struct Item {
        int f0;
        int f1;
        int f2;
        unsigned char f3;
        unsigned char _p0[3];
        int f4;
        int f5;
        int f6;
        int f7;
        int f8;
        int f9;
        int f10;
        int f11;
        int f12;
        int f13;
        int f14;
        int f15;
    };
    Item items[11];
    int m_2c0;
    int m_2c4;

    __declspec(noinline) void Reset();
    void Target();
};

__declspec(noinline) void Obj::Reset() {
    for (int i = 0; i < 11; i++) {
        Item &it = items[i];
        it.f0 = -1;
        it.f1 = -1;
        it.f2 = 0;
        it.f3 = 0;
        it.f4 = 0x3f800000;
        it.f5 = 0;
        it.f6 = 0;
        it.f7 = 1;
        it.f8 = 0;
        it.f9 = 0;
        it.f10 = 0;
        it.f11 = 0;
        it.f12 = 0;
        it.f13 = 0;
        it.f14 = 0;
    }
    m_2c0 = 0;
    m_2c4 = 0;
}

void Obj::Target() {
    int cur = m_2c4;
    if (items[cur].f0 == -1) {
        return Reset();
    }
    int first = cur + 1;
    if (first < 0) first = 9;
    else if (first >= 10) first = 0;
    int idx = first;

    if (items[idx].f0 != -1) {
        while (true) {
            int next = idx + 1;
            if (next < 0) next = 9;
            else if (next >= 10) next = 0;
            idx = next;
            if (next == cur) break;
            if (items[next].f0 == -1) break;
        }
    }

    m_2c0 = idx - 1;
    if (m_2c0 < 0) m_2c0 = 9;
}
