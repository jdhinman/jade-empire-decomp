// Function: je_ai_004255f0
// Address:  0x004255f0 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:06:58.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004255f0
/*
 * Notes:
 * Plain __thiscall initializer for an AI pathing object. Loop 1 walks 26 entries: calls GetCost(int i), which returns a float in ST(0), and stores it with fstp into the float array at this+0x240. Loop 2 walks 5 entries: declares a 12-byte CVectorX temporary on the stack, calls GetV(CVectorX* pOut, int i) (pOut pushed last, i first), then copies the 3 floats into the array at this+0x2a8. Codegen register plan: ECX=this moves to EDI and stays pinned, array cursors in EBX (this+0x240 float stride 4, then this+0x2a8 vector stride 0x0c), loop counters in ESI, and the struct copy goes through EAX/EDX/ECX. The body must be a void method, not a constructor, otherwise MSVC 2003 materializes the implicit this return in EAX and adds one instruction. Verified 100% full-TU with fakematch_clean under MSVC 2003 flags /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope with /G7 pass.
 */

#include "je_common.h"

struct CVectorX {
    float x, y, z;
    CVectorX() {}
};

class CPathEngineX {
public:
    unsigned char m_pad00[0x240];
    float m_fArr[26];
    CVectorX m_vArr[5];

    float GetCost(int nIdx);
    CVectorX* GetV(CVectorX* pOut, int nIdx);

    void Init();
};

void CPathEngineX::Init() {
    for (int i = 0; i < 26; i++) {
        m_fArr[i] = GetCost(i);
    }
    for (int i = 0; i < 5; i++) {
        CVectorX tmp;
        CVectorX* pOut = GetV(&tmp, i);
        m_vArr[i] = *pOut;
    }
}
