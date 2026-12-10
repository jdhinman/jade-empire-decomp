// Function: je_crt_004b8df0
// Address:  0x004b8df0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:44:38.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b8df0
/*
 * Notes:
 * Subsystem: Creature animation playback rate control (Engine_Runtime_CRT / CCreatureAnimProxy).
 * Role: CCreatureAnimProxy::SetAnimPlaybackRate(float fRate) propagates a new animation playback speed multiplier to both the primary (0xFF) and secondary (0xFE) animation tables of the creature's attached CAnimController.
 * Parameters and struct layout:
 * - this (ecx): CCreatureAnimProxy (creature object) with m_pAnimController (+0x520).
 * - fRate ([esp+0x04]): floating-point playback speed multiplier forwarded to each table.
 * - CAnimController vtable: GetAnimTable(int nSlot) at +0x0C.
 * - CAnimTable vtable: SetPlaybackRate(float) at +0x11C.
 * Algorithm and edge cases:
 * If m_pAnimController (+0x520) is null, returns immediately. Otherwise queries GetAnimTable(0xFF) and, if non-null, re-queries it and calls SetPlaybackRate(fRate); then queries GetAnimTable(0xFE) and, if non-null, re-queries it and calls SetPlaybackRate(fRate).
 * Modding hooks and codegen details:
 * Focus-mode slow-motion and attack-speed mods can hook SetAnimPlaybackRate to modify how time dilation affects slot 0xFF (body) and slot 0xFE (overlay/secondary) animation tracks. MSVC 7.1 preserves `this` in esi, delays pushing edi until m_pAnimController is known non-null, and caches fRate's raw 32-bit float bits in edi across both virtual calls.
 */

#include "je_common.h"

class CAnimTable {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual void SetPlaybackRate(float fRate);
};

class CAnimController {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual CAnimTable* GetAnimTable(int nSlot);
};

class CCreatureAnimProxy {
public:
    unsigned char m_pad00[0x520];
    CAnimController* m_pAnimController;

    void SetAnimPlaybackRate(float fRate);
};

void CCreatureAnimProxy::SetAnimPlaybackRate(float fRate) {
    if (m_pAnimController != 0) {
        if (m_pAnimController->GetAnimTable(0xff) != 0) {
            m_pAnimController->GetAnimTable(0xff)->SetPlaybackRate(fRate);
        }
        if (m_pAnimController->GetAnimTable(0xfe) != 0) {
            m_pAnimController->GetAnimTable(0xfe)->SetPlaybackRate(fRate);
        }
    }
}
