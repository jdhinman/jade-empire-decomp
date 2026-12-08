// Function: je_game_00493a90
// Address:  0x00493a90 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:18:43.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493a90
/*
 * Notes:
 * This 144-byte BioWare_GameLogic handler is registered in a vtable and invoked as __thiscall with two integer stack arguments that are not read; it cleans 8 bytes on return and returns int. It returns -100 when the integer-pop helper called through global +0x9c returns false. Otherwise it always returns 0. The integer output from that helper is converted to a bool by a nonzero test. A key copy of this+0x8 is passed to the lookup helper called through global +0xa0. If lookup returns non-null, virtual slot 0x7c (byte offset 124, slot 31) is called on the result; if its first return value is non-null, virtual slot 0x7c is called a second time. On that second result, a non-null pointer at result+0x74 selects result+0x74->+0x60 for the bool store; if result+0x74 is null, result+0x94 receives the bool. Missing lookup result, missing first slot result, or missing second-stage pointer simply leads to return 0. The source reconstruction uses structural names and padding only; recovered semantic names are not asserted.
 */

struct CIdSource {
    int Get(int* out);
};

struct CSub60 {
    char pad000[0x60];
    int m_flag60;                       // +0x60
};

struct CReturned {
    char pad000[0x74];
    CSub60* m_pSub60;                   // +0x74
    char pad078[0x94 - 0x78];
    int m_flag94;                       // +0x94
};

struct CFound {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual CReturned* Slot31();
};

struct CFind {
    CFound* Find(int* key);
};

struct CLogicMgr {
    char pad000[0x9c];
    CIdSource* m_pIdSource;             // +0x9c
    CFind* m_pFind;                     // +0xa0
};

extern CLogicMgr* g_pLogicMgr;

struct CSource {
    void* m_pVtbl;
    int m_pad4;
    int m_id;                           // +0x8

    int M(int a, int b);
};

int CSource::M(int a, int b)
{
    int pop_value;

    CIdSource* pIdSource = g_pLogicMgr->m_pIdSource;
    if (!pIdSource->Get(&pop_value))
        return -100;

    int key = m_id;
    CFind* pFind = g_pLogicMgr->m_pFind;
    CFound* pFound = pFind->Find(&key);
    if (pFound != 0) {
        int flag = pop_value != 0;
        if (pFound->Slot31()) {
            CReturned* pRet = pFound->Slot31();
            CSub60* pSub60 = pRet->m_pSub60;
            if (pSub60 != 0)
                pSub60->m_flag60 = flag;
            else
                pRet->m_flag94 = flag;
        }
    }

    return 0;
}
