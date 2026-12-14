// Function: je_crt_00641820
// Address:  0x00641820 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:03.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641820
/*
 * Notes:
 * CAurStreamProxy::IsStreamActive checks whether the stream proxy has been initialized before querying active status from its underlying stream implementation. Using the __thiscall convention with zero stack parameters (ret), the method loads the 32-bit flag m_bInitialized from offset +0x1C into eax and tests it for zero.
 * 
 * If m_bInitialized is zero, it returns 0 immediately without dereferencing m_pInner. Otherwise, it loads CAurStreamInner* m_pInner from offset +0x08 into ecx and tail-calls CAurStreamInner::IsActive() directly. No state is modified on the proxy object.
 * 
 * Under MSVC 7.1 /O2, the early if (!m_bInitialized) return 0; guard combined with return m_pInner->IsActive(); enables sibling tail-call optimization (jmp) and matches all 7 instructions across 18 bytes.
 */

class CAurStreamInner {
public:
    int IsActive();
};

class CAurStreamProxy {
public:
    unsigned char m_pad00[0x8];
    CAurStreamInner* m_pInner;
    unsigned char m_pad0c[0x10];
    int m_bInitialized;

    int IsStreamActive();
};

int CAurStreamProxy::IsStreamActive() {
    if (!m_bInitialized) {
        return 0;
    }
    return m_pInner->IsActive();
}
