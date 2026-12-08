// Function: je_ai_005616e0
// Address:  0x005616e0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:56:25.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_005616e0
/*
 * Notes:
 * CWalker::Update is a __thiscall member with two stack arguments (ret 0x8) and no frame at all, so the guard reads the second argument straight out of the incoming argument slot - that is why the source tests a plain int by value and the compiler never materialises a local copy on the good pass. When the count is positive it drives an AI-pathing debug path: it configures the sub-object embedded at g_pApp+0xdc using that application's own dword at +0xd640 plus a zero flag, sets mode 0x15 through the sub-object pointer stored at g_pApp+0xb4, forwards the walker's own dword at +0x2c4 into CApp::Process with a second zero argument, and finally reports a failed 'm_pPath != NULL' expression through the engine reporter with line 0xd2 and the AI_Pathing_WalkMesh.cpp file name. The report call is a plain cdecl helper whose first argument comes from the pointer at g_pApp+0x08, which is why the caller cleans sixteen bytes with 'add esp,0x10'; getting that calling convention wrong is what turns this tail into a callee-cleanup mismatch. Struct offsets are the semantic core: one sub-object is reached through a pointer member at +0xb4, another is embedded at +0xdc, the tested flag lives at +0xd640 of the same singleton, and the walker field is at +0x2c4, so all inter-member padding has to be preserved exactly even though the verifier masks the literal addresses.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CReport {
    int32_t m_nFlags;
};

struct CSubB4 {
    void SetMode(int32_t nMode);
};

struct CSubDC {
    void Setup(int32_t nValue, int32_t nFlag);
};

struct CApp {
    char m_pad00[0x8];
    CReport* m_pReport;          /* +0x08 */
    char m_pad0C[0xb4 - 0x0c];
    CSubB4* m_pSubB4;            /* +0xb4 */
    char m_padB8[0xdc - 0xb8];
    CSubDC m_subDC;              /* +0xdc */
    char m_padDD[0xd640 - 0xdd];
    int32_t m_nFieldD640;        /* +0xd640 */

    void Process(int32_t nValue, int32_t nFlag);
};

extern CApp* g_pApp;

extern void ReportError(CReport* pReport, const char* szExpr, const char* szFile, int32_t nLine);

class CWalker {
public:
    char m_pad00[0x2c4];
    int32_t m_nField2C4;         /* +0x2c4 */

    void Update(int32_t nArg, int32_t nCount);
};

void CWalker::Update(int32_t nArg, int32_t nCount) {
    if (nCount > 0) {
        g_pApp->m_subDC.Setup(g_pApp->m_nFieldD640, 0);
        g_pApp->m_pSubB4->SetMode(0x15);
        g_pApp->Process(m_nField2C4, 0);
        ReportError(g_pApp->m_pReport, "m_pPath != NULL", "AI_Pathing_WalkMesh.cpp", 0xd2);
    }
}
