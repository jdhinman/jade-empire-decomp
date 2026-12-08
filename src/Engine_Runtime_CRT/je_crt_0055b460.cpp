// Function: je_crt_0055b460
// Address:  0x0055b460 (1316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:58:55.979Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055b460
/*
 * Notes:
 * MovieScreen::sub_0055b460 (__thiscall, ret 4) is the movie-queue pump of the Jade Empire UI. Layout used: m_flags10C/338/528/718/908/AF8/CE8 are per-panel dirty flags (+0x2 each), m_field1098 is the failed-movie id, m_queue1/m_queue2 are ResRefArray {count, alloc, data} at 0x10ac/0x10b8, m_hEvent is a Win32 event handle at 0x10d8 and m_pPlayer a MoviePlayer* at 0x10dc. If the player is idle it opens queue1[0]; on error it shows UI panel 7, logs through the assert logger, and on a 'fallback' ref swaps in a 'default' resource and recurses. Otherwise it marks five panels dirty, SetEvent, and pops the queues. If the open succeeds it marks two more panels for 'special' refs and starts playback; if a movie is already playing it pushes the frame size into UpdateFrame and signals completion. The winning idiom: assign each flag through its own local uint32_t* before the OR. c2 keeps the shared constant in eax and the memory RMW (matching the target), but the pointer stores defeat the no-alias proof that previously let the scheduler move the m_hEvent load up; the load now stays adjacent to its push, exactly as in the original binary.
 */

#include <windows.h>
#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* msg);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger* logger;
};

struct ErrorDialog {
    void SetFlag(int32_t flag);
    void SetError(int32_t err);
    void Update();
};

struct UIManager {
    void ShowPanel(int32_t panelId, int32_t flag);
    ErrorDialog* GetPanel(int32_t panelId);
};

struct AppManager {
    uint8_t pad00[0xb4];
    UIManager* m_pUI;
};

struct MovieResRef {
    uint32_t m_resRef[4];
    MovieResRef(const char* name);
    const char* GetStr();
    int32_t Equals(const char* name);
};

extern uint32_t g_nMovieWidth;
extern uint32_t g_nMovieHeight;
extern AssertSystem* g_pAssertSystem;
extern AppManager* g_pAppManager;

struct ResRefArray {
    int32_t m_nCount;
    int32_t m_nAlloc;
    MovieResRef* m_pData;

    MovieResRef& operator[](int32_t index) {
        if (m_nCount <= index) {
            AssertLogger* pLog = g_pAssertSystem->logger;
            pLog->Report(0x72b, "array.h", 0);
        }
        return m_pData[index];
    }

    void RemoveAt(int32_t index);
    void Add(const MovieResRef& ref);
};

struct MoviePlayer {
    uint32_t m_field00;
    uint32_t m_field04;
    uint8_t pad08[0x38];
    uint32_t m_field40;

    void SetField40(uint32_t v) { m_field40 = v; }
    int32_t IsPlaying();
    int32_t OpenMovie(MovieResRef* ref);
    void StartPlayback();
    void UpdateFrame(int32_t a, int32_t b, int32_t c, uint32_t width, uint32_t height);

    int32_t HasValidData() {
        return (m_field00 != 0 && m_field04 != 0) ? 1 : 0;
    }
    int32_t HasValidDataOut();
};

struct LogString {
    uint32_t m_data[3];
    LogString();
    ~LogString();
    void Format(const char* fmt, ...);
    const char* CStr();
};

struct MovieScreen {
    uint8_t pad0000[0x10c];
    uint32_t m_flags10C;
    uint8_t pad0110[0x228];
    uint32_t m_flags338;
    uint8_t pad033C[0x1ec];
    uint32_t m_flags528;
    uint8_t pad052C[0x1ec];
    uint32_t m_flags718;
    uint8_t pad071C[0x1ec];
    uint32_t m_flags908;
    uint8_t pad090C[0x1ec];
    uint32_t m_flagsAF8;
    uint8_t pad0AFC[0x1ec];
    uint32_t m_flagsCE8;
    uint8_t pad0CEC[0x3ac];
    uint32_t m_field1098;
    uint32_t m_field109C;
    ResRefArray m_queue1;
    ResRefArray m_queue2;
    uint8_t pad10B8[0x20];
    volatile HANDLE m_hEvent;
    MoviePlayer* m_pPlayer;

    MovieResRef* GetQueueItem(int32_t index) {
        return &m_queue1[index];
    }
    MovieResRef* GetQueueItemOut(int32_t index);

    void OnMovieFailed(uint32_t val);
    void sub_0055b460(uint32_t arg);

    __forceinline void PlayNext(uint32_t arg) {
    if (!m_pPlayer->IsPlaying()) {
        int32_t err = m_pPlayer->OpenMovie(GetQueueItemOut(0));
        if (err != -1) {
            if (err != 0) {
                g_pAppManager->m_pUI->ShowPanel(7, 0);
                ErrorDialog* dlg = g_pAppManager->m_pUI->GetPanel(7);
                dlg->SetFlag(1);
                dlg->SetError(err);
                dlg->Update();
            }
            LogString msg;
            msg.Format("Failed to play movie %s", GetQueueItemOut(0)->GetStr());
            AssertLogger* pLog = g_pAssertSystem->logger;
            pLog->Report(0x2c4, "moviescreen.cpp", msg.CStr());
            if (GetQueueItemOut(0)->Equals("fallback")) {
                m_queue1.RemoveAt(0);
                {
                    MovieResRef fallback("default");
                    m_queue1.Add(fallback);
                }
                sub_0055b460(arg);
                return;
            }
            OnMovieFailed(m_field1098);
            uint32_t* pf1 = &m_flags10C; *pf1 |= 2;
            uint32_t* pf2 = &m_flags338; *pf2 |= 2;
            uint32_t* pf3 = &m_flags528; *pf3 |= 2;
            uint32_t* pf4 = &m_flags718; *pf4 |= 2;
            uint32_t* pf5 = &m_flagsCE8; *pf5 |= 2;
            SetEvent((HANDLE)m_hEvent);
            if (m_queue1.m_nCount > 0) {
                m_queue1.RemoveAt(0);
            }
            if (m_queue2.m_nCount > 0) {
                m_queue2.RemoveAt(0);
            }
        } else {
            if (GetQueueItemOut(0)->Equals("special") && m_pPlayer->HasValidDataOut()) {
                m_flags908 |= 2;
                m_flagsAF8 |= 2;
            }
            m_pPlayer->StartPlayback();
        }
    } else {
        m_pPlayer->SetField40(arg);
        m_pPlayer->UpdateFrame(0, 0, 0, g_nMovieWidth, g_nMovieHeight);
        if (!m_pPlayer->IsPlaying()) {
            SetEvent((HANDLE)m_hEvent);
            if (m_queue1.m_nCount > 0) {
                m_queue1.RemoveAt(0);
            }
        }
    }
    }
};

void MovieScreen::sub_0055b460(uint32_t arg) {
    if (!m_pPlayer->IsPlaying()) {
        int32_t err = m_pPlayer->OpenMovie(GetQueueItem(0));
        if (err != -1) {
            if (err != 0) {
                g_pAppManager->m_pUI->ShowPanel(7, 0);
                ErrorDialog* dlg = g_pAppManager->m_pUI->GetPanel(7);
                dlg->SetFlag(1);
                dlg->SetError(err);
                dlg->Update();
            }
            LogString msg;
            msg.Format("Failed to play movie %s", GetQueueItem(0)->GetStr());
            AssertLogger* pLog = g_pAssertSystem->logger;
            pLog->Report(0x2c4, "moviescreen.cpp", msg.CStr());
            if (GetQueueItem(0)->Equals("fallback")) {
                m_queue1.RemoveAt(0);
                {
                    MovieResRef fallback("default");
                    m_queue1.Add(fallback);
                }
                PlayNext(arg);
                return;
            }
            OnMovieFailed(m_field1098);
            uint32_t* pf1 = &m_flags10C; *pf1 |= 2;
            uint32_t* pf2 = &m_flags338; *pf2 |= 2;
            uint32_t* pf3 = &m_flags528; *pf3 |= 2;
            uint32_t* pf4 = &m_flags718; *pf4 |= 2;
            uint32_t* pf5 = &m_flagsCE8; *pf5 |= 2;
            SetEvent((HANDLE)m_hEvent);
            if (m_queue1.m_nCount > 0) {
                m_queue1.RemoveAt(0);
            }
            if (m_queue2.m_nCount > 0) {
                m_queue2.RemoveAt(0);
            }
        } else {
            if (GetQueueItem(0)->Equals("special") && m_pPlayer->HasValidData()) {
                m_flags908 |= 2;
                m_flagsAF8 |= 2;
            }
            m_pPlayer->StartPlayback();
        }
    } else {
        m_pPlayer->SetField40(arg);
        m_pPlayer->UpdateFrame(0, 0, 0, g_nMovieWidth, g_nMovieHeight);
        if (!m_pPlayer->IsPlaying()) {
            SetEvent((HANDLE)m_hEvent);
            if (m_queue1.m_nCount > 0) {
                m_queue1.RemoveAt(0);
            }
        }
    }
}
