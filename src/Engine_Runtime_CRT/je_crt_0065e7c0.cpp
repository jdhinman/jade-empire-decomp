// Function: je_crt_0065e7c0
// Address:  0x0065e7c0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:25.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e7c0
/*
 * Notes:
 * Subsystem & Role:
 * Resource stream wrapper teardown helper CResStreamWrapper::ReleaseIfActive. When the active flag at offset +0x20 is non-zero, invokes virtual slot 6 (vtable offset +0x18) on the attached stream interface at offset +0x08 and resets m_bActive to 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResStreamWrapper* containing:
 *   - +0x08: CResStreamInterface* m_pStream (virtual ReleaseStream at vtable +0x18).
 *   - +0x20: int m_bActive (cleared to 0 after release).
 * 
 * Algorithm & Side Effects:
 * 1. Tests m_bActive (+0x20); returns immediately if 0.
 * 2. Calls m_pStream->ReleaseStream() via vtable slot 6 and clears m_bActive to 0.
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 guarded virtual release method with zero stack delta.
 */

class CResStreamInterface {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void ReleaseStream();
};

class CResStreamWrapper {
public:
    unsigned char m_pad00[0x8];
    CResStreamInterface* m_pStream;
    unsigned char m_pad0c[0x14];
    int m_bActive;

    void ReleaseIfActive();
};

void CResStreamWrapper::ReleaseIfActive() {
    if (m_bActive != 0) {
        m_pStream->ReleaseStream();
        m_bActive = 0;
    }
}
