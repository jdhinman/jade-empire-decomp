// Function: je_crt_00641840
// Address:  0x00641840 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:04.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641840
/*
 * Notes:
 * CAurStreamProxy::GetStreamPosition checks whether the stream proxy is initialized before querying the current playback or read position from its underlying stream object. Using the __thiscall convention with zero stack parameters (ret), the method loads the 32-bit flag m_bInitialized from offset +0x1C into eax and tests it for zero.
 * 
 * If m_bInitialized is zero, it returns 0 immediately without dereferencing m_pInner. Otherwise, it loads CAurStreamInner* m_pInner from offset +0x08 into ecx and tail-calls CAurStreamInner::GetPosition() directly. No fields on CAurStreamProxy are modified.
 * 
 * Under MSVC 7.1 /O2, the early if (!m_bInitialized) return 0; guard combined with return m_pInner->GetPosition(); enables sibling tail-call optimization (jmp) and emits the exact 7-instruction sequence matching all 18 bytes.
 */

class CAurStreamInner {
public:
    int GetPosition();
};

class CAurStreamProxy {
public:
    unsigned char m_pad00[0x8];
    CAurStreamInner* m_pInner;
    unsigned char m_pad0c[0x10];
    int m_bInitialized;

    int GetStreamPosition();
};

int CAurStreamProxy::GetStreamPosition() {
    if (!m_bInitialized) {
        return 0;
    }
    return m_pInner->GetPosition();
}
