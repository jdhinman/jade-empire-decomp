// Function: je_game_00535760
// Address:  0x00535760 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:02:09.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00535760
/*
 * Notes:
 * Updates a flashing UI gem widget (`CFlashingGem::Update`, from `cflashinggem.h`), advancing its base animator when active, running base control updates, and stepping the timed flash animation.
 * 
 * Parameters & Key Fields:
 * - `this` (`CFlashingGem*`, `__thiscall` in `ECX`):
 *   - `+0x38` (`m_nFlags`): Widget flag bitmask; bit `0` (`0x1`) enables `m_BaseAnimator`.
 *   - `+0xa8` (`m_BaseAnimator`): Embedded animator with virtual `Update(float)` at vtable `+0x0c` (slot 3).
 *   - `+0x2c4` (`m_fFlashTime`, `float`): Remaining flash duration in seconds.
 *   - `+0x2c8` (`m_FlashAnimator`): Secondary flash animator with virtual `Update(float)` at vtable `+0x0c`.
 *   - `+0x2d4` (`m_nFlashCount`, `int`): Active flash counter asserted `> 0` while `m_fFlashTime > 0.0f`.
 * - `fDeltaTime` (`float`): Frame delta time in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nFlags & 1`, calls `m_BaseAnimator.Update(fDeltaTime)`.
 * 2. Calls `UpdateBase(fDeltaTime)` (`0x51efe0`).
 * 3. If `m_fFlashTime > 0.0f`, asserts `m_nFlashCount > 0` (`cflashinggem.h` line `0x35`), decrements `m_fFlashTime -= fDeltaTime`, and calls `m_FlashAnimator.Update(fDeltaTime)`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CFlashAnimator {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void Update(float fDeltaTime);
};

struct CFlashingGem {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;
    unsigned char m_pad3C[0x6c];
    CFlashAnimator m_BaseAnimator;
    unsigned char m_padAC[0x218];
    float m_fFlashTime;
    CFlashAnimator m_FlashAnimator;
    unsigned char m_pad2CC[0x08];
    int m_nFlashCount;

    void UpdateBase(float fDeltaTime);
    void Update(float fDeltaTime);
};

void CFlashingGem::Update(float fDeltaTime) {
    if (m_nFlags & 1) {
        m_BaseAnimator.Update(fDeltaTime);
    }
    UpdateBase(fDeltaTime);
    if (m_fFlashTime > 0.0f) {
        if (m_nFlashCount <= 0) {
            g_pExoBase->m_pDebug->Assert(0x35, "c:\\backup\\bioware\\jadepc\\warriors\\cflashinggem.h", 0);
        }
        m_fFlashTime -= fDeltaTime;
        m_FlashAnimator.Update(fDeltaTime);
    }
}
