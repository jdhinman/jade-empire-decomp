// Function: je_crt_00442370
// Address:  0x00442370 (344 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:52:37.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00442370
/*
 * Notes:
 * CAnimController::OnAnimationFinished (344 B, __thiscall, 2 stack args, ret 0x8) handles completion of a queued animation handle in the Jade Empire animation controller, removing the entry from the embedded animation queue and firing a "done<anim>[tran]" completion event when appropriate.
 * 
 * Parameters & Layout:
 * - `this` (CAnimController*, ECX -> EBP): +0x14 embedded `CAnimQueue m_cAnimQueue` (ESI).
 * - `CAnimQueue`: array of 0x40-byte `CAnimEntry` records at +0x00 (`+0x00` `m_nAnimId`, `+0x08` `m_nSubId`, `+0x20` `m_nHandle`, `+0x28` `m_bIsTransition`) and `int m_nCurrentIndex` at +0x2c4.
 * - `nAnimHandle` (int, [esp+0x12c]): handle of the completed animation.
 * - `bSuppressEvent` (int, [esp+0x130]): if non-zero, advances the queue instead of firing the completion event.
 * - `g_pClientExoApp` (+0xac -> `CAnimTable* m_pAnimTable`): resolves `(m_nAnimId, m_nSubId)` to the base animation name string.
 * 
 * Behavior:
 * If `m_cAnimQueue.HasActiveEntry()` is non-zero, records `bWasCurrent = (GetCurrentHandle() == nAnimHandle)` and calls `RemoveByHandle(nAnimHandle)`. When `bWasCurrent` is set: if `!bSuppressEvent`, fetches the animation name, optionally appends `"tran"` via `CExoString::Format("%s%s", sAnimName, "tran")` when `IsCurrentTransition()` is set, formats `"done%s"` into a 256-byte stack buffer with `sprintf`, and calls `FireAnimEvent(szEventName, 0)`; otherwise calls `m_cAnimQueue.AdvanceCurrent()`. Returns `bWasCurrent`.
 * 
 * Codegen: MSVC 7.1 emits SEH (`fs:[0]`) + `/GS` stack cookie over a 0x110-byte local frame (12-byte `CExoString` + 256-byte `char` buffer + 4-byte cookie). Inline `CAnimQueue` getters and `CClientExoApp::GetAnimTable()` match the `ebp`/`esi` allocation, double `m_nCurrentIndex` load, and scratch register phase.
 */

extern "C" int sprintf(char* sDest, const char* sFormat, ...);

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nMemoryPool;

    CExoString();
    ~CExoString();

    void Format(const char* sFormat, ...);
    const char* CStr() const;
};

class CAnimTable {
public:
    const char* GetAnimName(int nAnimId, int nSubId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xac];
    CAnimTable* m_pAnimTable;

    CAnimTable* GetAnimTable() { return m_pAnimTable; }
};

extern CClientExoApp* g_pClientExoApp;

struct CAnimEntry {
    int m_nAnimId;
    int m_nPad04;
    int m_nSubId;
    unsigned char m_pad0C[0x14];
    int m_nHandle;
    int m_nPad24;
    int m_bIsTransition;
    unsigned char m_pad2C[0x14];
};

class CAnimQueue {
public:
    CAnimEntry m_aEntries[11];
    int m_nPad2C0;
    int m_nCurrentIndex;

    int HasActiveEntry();
    void RemoveByHandle(int nHandle);
    void AdvanceCurrent();

    int GetCurrentHandle() { return m_aEntries[m_nCurrentIndex].m_nHandle; }
    int GetCurrentAnimId() { return m_aEntries[m_nCurrentIndex].m_nAnimId; }
    int GetCurrentSubId() { return m_aEntries[m_nCurrentIndex].m_nSubId; }
    int IsCurrentTransition() { return m_aEntries[m_nCurrentIndex].m_bIsTransition; }
};

class CAnimController {
public:
    unsigned char m_pad00[0x14];
    CAnimQueue m_cAnimQueue;

    void FireAnimEvent(const char* sEventName, int nParam);
    int OnAnimationFinished(int nAnimHandle, int bSuppressEvent);
};

int CAnimController::OnAnimationFinished(int nAnimHandle, int bSuppressEvent) {
    int bWasCurrent = 0;
    if (m_cAnimQueue.HasActiveEntry()) {
        if (m_cAnimQueue.GetCurrentHandle() == nAnimHandle) {
            bWasCurrent = 1;
        }
        m_cAnimQueue.RemoveByHandle(nAnimHandle);
        if (bWasCurrent) {
            if (!bSuppressEvent) {
                const char* sAnimName = g_pClientExoApp->GetAnimTable()->GetAnimName(
                    m_cAnimQueue.GetCurrentAnimId(),
                    m_cAnimQueue.GetCurrentSubId());
                CExoString sFormatted;
                if (m_cAnimQueue.IsCurrentTransition()) {
                    sFormatted.Format("%s%s", sAnimName, "tran");
                    sAnimName = sFormatted.CStr();
                }
                char szEventName[256];
                sprintf(szEventName, "done%s", sAnimName);
                FireAnimEvent(szEventName, 0);
            } else {
                m_cAnimQueue.AdvanceCurrent();
            }
        }
    }
    return bWasCurrent;
}
