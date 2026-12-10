// Function: je_ui_00440150
// Address:  0x00440150 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:35:57.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00440150
/*
 * Notes:
 * CCombatAnimationController::QueueAnimation constructs a 64-byte SAnimRequest descriptor with default parameters, populates the animation ID, flags, and priority fields, and pushes it onto the embedded animation queue.
 * 
 * Parameters: int nAnimId (animation identifier), int nFlags (playback flags), and unsigned char nPriority (8-bit priority byte; ret 0xC).
 * 
 * Key fields: CCombatAnimationController::m_cQueue (+0x14, CAnimQueue with PushRequest(const SAnimRequest*)). SAnimRequest is 0x40 bytes: m_nAnimId (+0x0), m_nSlot (+0x4, default -1), m_nFlags (+0x8), m_nPriority (+0xC, byte), m_fSpeed (+0x10, default 1.0f / 0x3F800000), boolean/enable flags at +0x1C and +0x28 (default 1), and remaining 32-bit fields zeroed.
 * 
 * Algorithm: Default-initializes SAnimRequest on the stack, sets m_nAnimId, m_nFlags, and m_nPriority from parameters, and calls m_cQueue.PushRequest(&cReq).
 * 
 * Compiler codegen details: MSVC 7.1 allocates a 0x40-byte stack frame, shares xor eax, eax across all nine zeroed dwords and mov edx, 1 across both unit fields, and defers the -1, 1.0f, and priority stores after pushing &cReq.
 */

struct SAnimRequest {
    int m_nAnimId;
    int m_nSlot;
    int m_nFlags;
    unsigned char m_nPriority;
    float m_fSpeed;
    int m_nField14;
    int m_nField18;
    int m_nField1C;
    int m_nField20;
    int m_nField24;
    int m_nField28;
    int m_nField2C;
    int m_nField30;
    int m_nField34;
    int m_nField38;
    int m_nField3C;

    SAnimRequest() {
        m_nAnimId = -1;
        m_nSlot = -1;
        m_nFlags = 0;
        m_nPriority = 0;
        m_fSpeed = 1.0f;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 1;
        m_nField20 = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2C = 0;
        m_nField30 = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3C = 0;
    }
};

class CAnimQueue {
public:
    void PushRequest(const SAnimRequest* pReq);
};

class CCombatAnimationController {
public:
    int m_nPad0[5];
    CAnimQueue m_cQueue;

    void QueueAnimation(int nAnimId, int nFlags, unsigned char nPriority);
};

void CCombatAnimationController::QueueAnimation(int nAnimId, int nFlags, unsigned char nPriority) {
    SAnimRequest cReq;
    cReq.m_nAnimId = nAnimId;
    cReq.m_nFlags = nFlags;
    cReq.m_nPriority = nPriority;
    cReq.m_nField28 = 1;
    m_cQueue.PushRequest(&cReq);
}
