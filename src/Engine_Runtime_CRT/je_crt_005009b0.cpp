// Function: je_crt_005009b0
// Address:  0x005009b0 (265 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:46:57.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005009b0
/*
 * Notes:
 * CSoundController::PlayTrack handles special streaming-channel playback (`nChannel == 0xfe`) for paired primary/secondary audio resource references and falls back to the base controller implementation for all other channels.
 * 
 * Parameters and struct layout:
 * - `this` (`CSoundController*`, derived from `CSoundControllerBase`):
 *   - `+0x6c` (`CResRefEx m_resQueuedTrack`, 16 bytes): saved copy of the secondary/transition track reference when `bQueueSecondary` is nonzero.
 *   - `+0x90` (`CAudioStreamPlayer* m_pStreamPlayer`): audio stream player interface with `virtual void PlayStreamPair(const char* szPrimary, const char* szSecondary)` at vtable `+0x74`.
 * - `resPrimary` (`CResRefEx`, 16 bytes by value, `[esp+0x44]`): primary music/audio resource reference.
 * - `resSecondary` (`CResRefEx`, 16 bytes by value, `[esp+0x54]`): secondary/crossfade resource reference.
 * - `bQueueSecondary` (`int32_t`, `[esp+0x64]`): boolean flag indicating whether `resSecondary` should be stored into `m_resQueuedTrack`.
 * - `nChannel` (`uint8_t`, `[esp+0x68]`): target audio channel selector (`0xfe` triggers stream-player dispatch).
 * 
 * Algorithm and side effects:
 * When `nChannel == 0xfe`, verifies `m_pStreamPlayer` is non-null (returning `0` if absent), extracts both 16-character `CResRef` arguments into two null-terminated stack buffers `char szPrimary[17]` and `char szSecondary[17]` via `CResRef::GetResRefStr` (`0x654e70`), lowercases both strings in place with `_strlwr` (`0x6b5213`), and invokes `m_pStreamPlayer->PlayStreamPair(szPrimary, szSecondary)`. If `bQueueSecondary` is nonzero, assigns `resSecondary` into `m_resQueuedTrack` via `CResRef::operator=` (`0x655020`), then returns `1`. For any channel other than `0xfe`, forwards all four arguments by value to `CSoundControllerBase::PlayTrack` (`0x4fffb0`).
 * 
 * Compiler codegen notes:
 * The two `char[17]` stack buffers round up to 20 bytes each (`0x14`) and trigger MSVC 7.1 `/GS` stack cookie protection (`__security_check_cookie` `0x6b2a40`), which combined with the 16-byte hidden sret temporary for `Assign` (`0x655020`) produces the exact `0x3c`-byte stack frame across all 82 instructions.
 */

#include "je_common.h"

struct CResRefEx {
    char m_resRef[16];

    void GetResRefStr(char* szOut);
    CResRefEx Assign(const CResRefEx& other);
};

extern "C" char* _strlwr(char* szStr);

struct CAudioStreamPlayer {
    virtual void Method00();
    virtual void Method04();
    virtual void Method08();
    virtual void Method0c();
    virtual void Method10();
    virtual void Method14();
    virtual void Method18();
    virtual void Method1c();
    virtual void Method20();
    virtual void Method24();
    virtual void Method28();
    virtual void Method2c();
    virtual void Method30();
    virtual void Method34();
    virtual void Method38();
    virtual void Method3c();
    virtual void Method40();
    virtual void Method44();
    virtual void Method48();
    virtual void Method4c();
    virtual void Method50();
    virtual void Method54();
    virtual void Method58();
    virtual void Method5c();
    virtual void Method60();
    virtual void Method64();
    virtual void Method68();
    virtual void Method6c();
    virtual void Method70();
    virtual void PlayStreamPair(const char* szPrimary, const char* szSecondary);
};

struct CSoundControllerBase {
    uint8_t m_pad00[0x6c];
    CResRefEx m_resQueuedTrack;
    uint8_t m_pad7c[0x14];
    CAudioStreamPlayer* m_pStreamPlayer;

    int32_t PlayTrack(CResRefEx resPrimary, CResRefEx resSecondary, int32_t bQueueSecondary, uint8_t nChannel);
};

struct CSoundController : public CSoundControllerBase {
    int32_t PlayTrack(CResRefEx resPrimary, CResRefEx resSecondary, int32_t bQueueSecondary, uint8_t nChannel);
};

int32_t CSoundController::PlayTrack(CResRefEx resPrimary, CResRefEx resSecondary, int32_t bQueueSecondary, uint8_t nChannel) {
    if (nChannel == 0xfe) {
        if (!m_pStreamPlayer) {
            return 0;
        }
        char szPrimary[17];
        char szSecondary[17];
        resPrimary.GetResRefStr(szPrimary);
        resSecondary.GetResRefStr(szSecondary);
        _strlwr(szPrimary);
        _strlwr(szSecondary);
        m_pStreamPlayer->PlayStreamPair(szPrimary, szSecondary);
        if (bQueueSecondary) {
            m_resQueuedTrack.Assign(resSecondary);
        }
        return 1;
    }
    return CSoundControllerBase::PlayTrack(resPrimary, resSecondary, bQueueSecondary, nChannel);
}
