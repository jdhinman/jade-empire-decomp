// Function: je_crt_00640d90
// Address:  0x00640d90 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:02.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640d90
/*
 * Notes:
 * CAurResourceProxy::GetResourceStateB checks whether the resource proxy is initialized before forwarding a secondary state query to its inner resource implementation. Using the __thiscall convention with zero stack parameters (ret), the method reads the 32-bit flag m_bInitialized at offset +0x1C into eax and tests it for zero.
 * 
 * If m_bInitialized is zero, it clears eax and returns 0 immediately without touching the inner resource pointer. Otherwise, it loads CAurResourceInner* m_pInner from offset +0x08 into ecx and tail-jumps directly to CAurResourceInner::GetStateB(). No fields on the proxy are mutated.
 * 
 * Under MSVC 7.1 /O2, checking if (!m_bInitialized) return 0; followed by return m_pInner->GetStateB(); triggers sibling tail-call optimization (jmp) and emits the exact 7-instruction sequence matching all 18 bytes.
 */

class CAurResourceInner {
public:
    int GetStateB();
};

class CAurResourceProxy {
public:
    unsigned char m_pad00[0x8];
    CAurResourceInner* m_pInner;
    unsigned char m_pad0c[0x10];
    int m_bInitialized;

    int GetResourceStateB();
};

int CAurResourceProxy::GetResourceStateB() {
    if (!m_bInitialized) {
        return 0;
    }
    return m_pInner->GetStateB();
}
