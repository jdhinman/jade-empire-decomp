// Function: je_game_0050c260
// Address:  0x0050c260 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:40.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050c260
/*
 * Notes:
 * ApplyTimedEffect is a stdcall helper taking two game objects and returning a status global. A null first object or a null inner pointer from vtable +0x18 returns the first failure global. A null second object, a missing effect list at inner vtable +0xcc, or a missing effect id 0xff returns the second failure global. On success it samples a clock from the second object, subtracts a global epoch float, and passes the raw 32-bit payload of that delta to the effect's virtual Apply at +0x148 together with flag 1. It then writes the same payload back through the second object and returns the success global. Modders changing timed effects must keep effect id 0xff and the +0x148 apply slot; the float delta is forwarded as an integer bit pattern rather than converted with fistp.
 */

struct CEffectList;
struct CEffect;

struct CGameObj {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CGameObj* GetInner();
    virtual void V1C(); virtual void V20(); virtual void V24(); virtual void V28();
    virtual void V2C(); virtual void V30(); virtual void V34(); virtual void V38();
    virtual void V3C(); virtual void V40(); virtual void V44(); virtual void V48();
    virtual void V4C(); virtual void V50(); virtual void V54(); virtual void V58();
    virtual void V5C(); virtual void V60(); virtual void V64(); virtual void V68();
    virtual void V6C(); virtual void V70(); virtual void V74(); virtual void V78();
    virtual void V7C(); virtual void V80(); virtual void V84(); virtual void V88();
    virtual void V8C(); virtual void V90(); virtual void V94(); virtual void V98();
    virtual void V9C(); virtual void VA0(); virtual void VA4(); virtual void VA8();
    virtual void VAC(); virtual void VB0(); virtual void VB4(); virtual void VB8();
    virtual void VBC(); virtual void VC0(); virtual void VC4(); virtual void VC8();
    virtual CEffectList* GetEffects();
    float ReadClock(int nFlag);
    void WriteClock(int nFlag, int nTime);
};

struct CEffectList {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CEffect* GetEffect(int nId);
};

struct CEffect {
    virtual void S00(); virtual void S04(); virtual void S08(); virtual void S0C();
    virtual void S10(); virtual void S14(); virtual void S18(); virtual void S1C();
    virtual void S20(); virtual void S24(); virtual void S28(); virtual void S2C();
    virtual void S30(); virtual void S34(); virtual void S38(); virtual void S3C();
    virtual void S40(); virtual void S44(); virtual void S48(); virtual void S4C();
    virtual void S50(); virtual void S54(); virtual void S58(); virtual void S5C();
    virtual void S60(); virtual void S64(); virtual void S68(); virtual void S6C();
    virtual void S70(); virtual void S74(); virtual void S78(); virtual void S7C();
    virtual void S80(); virtual void S84(); virtual void S88(); virtual void S8C();
    virtual void S90(); virtual void S94(); virtual void S98(); virtual void S9C();
    virtual void SA0(); virtual void SA4(); virtual void SA8(); virtual void SAC();
    virtual void SB0(); virtual void SB4(); virtual void SB8(); virtual void SBC();
    virtual void SC0(); virtual void SC4(); virtual void SC8(); virtual void SCC();
    virtual void SD0(); virtual void SD4(); virtual void SD8(); virtual void SDC();
    virtual void SE0(); virtual void SE4(); virtual void SE8(); virtual void SEC();
    virtual void SF0(); virtual void SF4(); virtual void SF8(); virtual void SFC();
    virtual void T00(); virtual void T04(); virtual void T08(); virtual void T0C();
    virtual void T10(); virtual void T14(); virtual void T18(); virtual void T1C();
    virtual void T20(); virtual void T24(); virtual void T28(); virtual void T2C();
    virtual void T30(); virtual void T34(); virtual void T38(); virtual void T3C();
    virtual void T40(); virtual void T44();
    virtual void Apply(int nTime, int nFlag);
};

extern float g_fEpoch;
extern int g_nOk;
extern int g_nFailA;
extern int g_nFailB;

int __stdcall ApplyTimedEffect(CGameObj* pA, CGameObj* pB) {
    if (pA != 0) {
        if (pA->GetInner() != 0) {
            if (pB != 0) {
                CGameObj* pInner = pA->GetInner();
                if (pInner->GetEffects() != 0) {
                    if (pInner->GetEffects()->GetEffect(0xff) != 0) {
                        CEffect* pEff = pInner->GetEffects()->GetEffect(0xff);
                        float fDelta = pB->ReadClock(0) - g_fEpoch;
                        int nTime = *(int*)&fDelta;
                        pEff->Apply(nTime, 1);
                        pB->WriteClock(0, nTime);
                        return g_nOk;
                    }
                }
                return g_nFailA;
            }
            return g_nFailA;
        }
    }
    return g_nFailB;
}
