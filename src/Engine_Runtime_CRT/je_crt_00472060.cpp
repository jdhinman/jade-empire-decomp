// Function: je_crt_00472060
// Address:  0x00472060 (1136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:03:38.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472060
/*
 * Notes:
 * JournalHolder::AddJournalEntry (0x00472060) registers a dialogue-backed or direct journal/quest log entry, updates its reference count, optionally dispatches an audio/voice notification, and displays a localized HUD notification banner.
 * 
 * Parameters:
 * - this (JournalHolder*, ecx): Journal/entry container supporting Query(key, &outIdx), Insert(key, count), and OnChanged(key).
 * - arg1 (uint32_t): Category/bitfield mask combined with the resolved StrRef (arg1 |= strRef) to form the composite entry key.
 * - arg2 (uint32_t): Fallback StrRef used when arg3 is empty, the DLG resource fails to locate an entry, or ReadEntry returns 0.
 * - arg3 (const GameString*): Optional dialogue (.dlg, resource type 0x7ED, header tag "DLG ") resource name.
 * - arg4 (uint32_t): Object/speaker identifier resolved through g_pEngine->GetSubA0()->Find(arg4).
 * 
 * Algorithm & Side Effects:
 * 1. If arg3 is non-empty, allocates a 0xA0-byte ResObj (type 0x7ED, "DLG "), verifies m_loaded (+0x94), loads it into a stack Reader, and reads the entry via ReadEntry. If the resolved text string (str14) is empty, fetches localized text from LocString::GetString using the 16-bit language ID from GetLangObj()->GetLang() (vtable +0xC4).
 * 2. Computes key = arg1 | strRef and calls Query(key, &idx). Returns 0 on failure. If idx < 0, calls Insert(key, 1); otherwise increments (*g_table.GetSlot(idx))->m_refCount (+0x04), then calls OnChanged(key).
 * 3. If str14 is non-empty, runs g_pNotifyMgr->Prepare/Dispatch/Finish.
 * 4. Constructs two LocString instances (title StrRef 0x11A4D, body StrRef strRef) and a 16-byte SmallObj10, invokes g_pEngine->GetSubA0()->Notify(&loc50, loc64, &obj90), and returns 1.
 * 
 * Codegen Details:
 * Uses a 0x110-byte SEH + /GS stack frame. Using inline EngineApp::GetSubA0(), in-place arg1 |= strRef, and int16_t for the language ID produces the exact 271-instruction MSVC 7.1 layout including EH state register coloring (bl=4, bl=7) and pre-push lea ecx,[esp+0x24] scheduling.
 */

#include "je_common.h"

struct GameString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nField08;

    GameString();
    ~GameString();
    GameString &operator=(const GameString &rhs);
    GameString &operator=(const char *sz);
    int32_t IsEmpty();
};

struct LocString {
    GameString m_str;
    int32_t m_strRef;
    int32_t m_flag;

    LocString() { m_strRef = -1; m_flag = 1; }
    LocString(const LocString &rhs);
    GameString GetString(int16_t lang);
};

struct ResRef16 {
    uint32_t m_data[4];
    ResRef16(const GameString *name);
};

struct SmallObj10 {
    uint32_t m_data[4];
    SmallObj10();
};

struct ResObj {
    virtual ~ResObj();
    uint32_t m_pad[36];
    uint32_t m_loaded; // +0x94
    uint32_t m_pad2[2]; // total 0xa0

    ResObj(int32_t resType, const void *param, const ResRef16 &ref);
};

struct ReaderBase {
    virtual ~ReaderBase();
    char m_buf[0x78]; // total 0x7c
};

struct Reader : public ReaderBase {
    virtual ~Reader() {}
    Reader();
    int32_t Load(ResObj *res, int32_t flag);
    int32_t ReadEntry(void *obj, int32_t *out0, LocString *out1, GameString *out2, GameString *out3, GameString *out4, int32_t *out5, int32_t *out6);
};

struct LangObj {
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
    virtual void vc0();
    virtual int16_t GetLang(); // +0xc4
};

struct SubEngineA0 {
    void *Find(uint32_t arg4);
    LangObj *GetLangObj();
    void Notify(LocString *title, LocString body, SmallObj10 *opts);
};

struct EngineApp {
    uint32_t m_pad[0x28];
    SubEngineA0 *m_subA0;
    SubEngineA0 *GetSubA0() { return m_subA0; }
};

struct TableEntry {
    uint32_t m_field00;
    int32_t m_refCount; // +0x04
};

struct GlobalTable {
    TableEntry **GetSlot(int32_t idx);
};

struct NotifyMgr {
    void Prepare(const GameString *name, int32_t *outId);
    void Dispatch(int32_t id, void *owner, GameString *text);
    void Finish(int32_t *pId);
};

extern const char g_resParam[];
extern EngineApp *g_pEngine;
extern GlobalTable g_table;
extern NotifyMgr *g_pNotifyMgr;
extern const char g_szEmpty1[];
extern const char g_szEmpty2[];

struct JournalHolder {
    int32_t Query(uint32_t key, int32_t *outIdx);
    void Insert(uint32_t key, int32_t val);
    void OnChanged(uint32_t key);

    int32_t AddJournalEntry(uint32_t arg1, uint32_t arg2, const GameString *arg3, uint32_t arg4);
};

int32_t JournalHolder::AddJournalEntry(uint32_t arg1, uint32_t arg2, const GameString *arg3, uint32_t arg4) {
    GameString str14;
    uint32_t strRef;

    if (arg3->m_sString != 0 && arg3->m_sString[0] != '\0') {
        Reader reader;
        LocString loc24;
        GameString str38;
        GameString str44;

        ResObj *res = new ResObj(0x7ed, g_resParam, arg3);
        if (res->m_loaded == 0) {
            delete res;
            return 0;
        }
        if (!reader.Load(res, 0)) {
            delete res;
            return 0;
        }
        delete res;

        void *obj = g_pEngine->GetSubA0()->Find(arg4);
        int32_t var20;
        int32_t var8c;
        int32_t var88;
        if (obj != 0 && reader.ReadEntry(obj, &var20, &loc24, &str14, &str38, &str44, &var88, &var8c)) {
            strRef = loc24.m_strRef;
            if (str14.IsEmpty()) {
                int16_t lang = g_pEngine->GetSubA0()->GetLangObj()->GetLang();
                str14 = loc24.GetString(lang);
            }
        } else { strRef = arg2; }
    } else { strRef = arg2; }

    {
        int32_t idx;
        arg1 |= strRef;
        if (!Query(arg1, &idx)) {
            return 0;
        }
        if (idx < 0) {
            Insert(arg1, 1);
        } else {
            TableEntry *entry = *g_table.GetSlot(idx);
            entry->m_refCount += 1;
        }
        OnChanged(arg1);

        if (str14.m_sString != 0 && str14.m_sString[0] != '\0') {
            idx = 0;
            g_pNotifyMgr->Prepare(arg3, &idx);
            g_pNotifyMgr->Dispatch(idx, this, &str14);
            g_pNotifyMgr->Finish(&idx);
        }
    }

    LocString loc50;
    LocString loc64;
    SmallObj10 obj90;
    loc64.m_strRef = strRef;
    loc64.m_str = g_szEmpty1;
    loc50.m_strRef = 0x11a4d;
    loc50.m_str = g_szEmpty2;
    g_pEngine->GetSubA0()->Notify(&loc50, loc64, &obj90);
    return 1;
}
