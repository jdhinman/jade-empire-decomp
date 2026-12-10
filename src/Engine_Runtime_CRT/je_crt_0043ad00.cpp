// Function: je_crt_0043ad00
// Address:  0x0043ad00 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:59:13.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043ad00
/*
 * Notes:
 * CAiResourceBehavior::EvaluateResourceHeal (0x0043ad00, 331 B, Engine_Runtime_CRT.cpp) evaluates whether an AI creature's current resource pool (such as health or chi at CGameCreature+0x470) has fallen below 80% of its maximum capacity and, if so, enqueues a type-3 recovery behavior command bounded by the creature's available reserve pool.
 * 
 * Class layout & fields:
 * - CAiResourceBehavior: CGameCreature* m_pCreature at +0x04; CExoArray<uint32_t> m_aTargets at +0x18 (m_nNum at +0x18, m_nSize at +0x1C, m_pElements at +0x20); CExoArray<SBehaviorCommand>* m_pCommands at +0x80.
 * - CGameCreature: virtual uint32_t GetMaxResource() at vtable +0xE0 (slot 56); float m_fCurrentResource at +0x470; float m_fAvailablePool at +0x478.
 * - SBehaviorCommand (0x18 bytes): m_nTargetId (+0x00), m_nCommandType (+0x04), m_fAmount (+0x08), SVector3 m_vOffset (+0x0C).
 * 
 * Algorithm & side effects:
 * 1. Computes the 80% threshold as (int)((float)m_pCreature->GetMaxResource() - (float)m_pCreature->GetMaxResource() * 0.2f) using unsigned-int-to-float conversion with the 2^32 adjustment constant (0x4f800000).
 * 2. If (int)m_pCreature->m_fCurrentResource is strictly less than that threshold, picks a random integer nAmount = (rand() % 15) + 5 (range 5..19) and clamps it to (int)m_pCreature->m_fAvailablePool.
 * 3. Fetches target ID m_aTargets[0] via bounds-checked CExoArray::operator[] (logging assertion 0x72B in exobase.h if m_aTargets.m_nNum <= 0), builds an SBehaviorCommand with m_nCommandType = 3, m_fAmount = (float)nAmount, and zero offset vector (0, 0, 0), and appends it to *m_pCommands.
 * 4. Always returns 0.
 * 
 * Compiler codegen details:
 * - Inlining both (int) casts directly in the threshold comparison and writing the duplicate clamp expression if (nAmount > (int)m_pCreature->m_fAvailablePool) nAmount = (int)m_pCreature->m_fAvailablePool; causes MSVC 7.1 /O2 /G7 to emit inline fnstcw/or ah,0xc/fldcw/fistp/fldcw for the two threshold casts while CSE-lowering the clamped float-to-int conversion to a single __ftol2 call.
 */

extern "C" int rand();

class CErrorLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, int nFlag);
};

class CAppGlobals {
public:
    uint32_t m_pad00[2];
    CErrorLogger* m_pLogger; // +0x08
};

extern CAppGlobals* g_pAppGlobals;

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SBehaviorCommand {
    uint32_t m_nTargetId; // +0x00
    int m_nCommandType;   // +0x04
    float m_fAmount;      // +0x08
    SVector3 m_vOffset;   // +0x0C
};

template <typename T>
class CExoArray {
public:
    int m_nNum;      // +0x00
    int m_nSize;     // +0x04
    T* m_pElements;  // +0x08

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pAppGlobals->m_pLogger->ReportAssertion(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Add(const T& item);
};

class CGameCreature {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual uint32_t GetMaxResource(); // +0xE0 (slot 56)

    uint32_t m_pad04[(0x470 - 0x04) / 4];
    float m_fCurrentResource; // +0x470
    uint32_t m_pad474;
    float m_fAvailablePool;   // +0x478
};

class CAiResourceBehavior {
public:
    uint32_t m_pad00;
    CGameCreature* m_pCreature;           // +0x04
    uint32_t m_pad08[(0x18 - 0x08) / 4];
    CExoArray<uint32_t> m_aTargets;       // +0x18 (m_nNum +0x18, m_nSize +0x1C, m_pElements +0x20)
    uint32_t m_pad24[(0x80 - 0x24) / 4];
    CExoArray<SBehaviorCommand>* m_pCommands; // +0x80

    int EvaluateResourceHeal();
};

int CAiResourceBehavior::EvaluateResourceHeal()
{
    if ((int)m_pCreature->m_fCurrentResource < (int)((float)m_pCreature->GetMaxResource() - (float)m_pCreature->GetMaxResource() * 0.2f)) {
        int nAmount = (rand() % 15) + 5;
        if (nAmount > (int)m_pCreature->m_fAvailablePool) {
            nAmount = (int)m_pCreature->m_fAvailablePool;
        }

        SVector3 vZero;
        vZero.x = 0.0f;
        vZero.y = 0.0f;
        vZero.z = 0.0f;

        SBehaviorCommand cmd;
        cmd.m_nTargetId = m_aTargets[0];
        cmd.m_nCommandType = 3;
        cmd.m_fAmount = (float)nAmount;
        cmd.m_vOffset = vZero;
        m_pCommands->Add(cmd);
    }
    return 0;
}
