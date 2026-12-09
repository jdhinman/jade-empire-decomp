// Function: je_anim_004a8be0
// Address:  0x004a8be0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:25.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8be0
/*
 * Notes:
 * Exact clean-room match for je_anim_004a8be0.
 */

#include "je_common.h"


struct BioAnimResult {
    void FinalizeEvent(
        int a0, int a1, int a2, void* dataPtr,
        int z0, int z1, int z2, int z3, int z4, int z5, int z6, int z7,
        int z8, int z9, int z10, int z11, int z12, int z13, int z14, int z15,
        int z16, int z17, int z18, int z19, int z20, int z21);
};

struct BioAnimSubObject {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30();
    virtual BioAnimResult* CreateAnimEvent();
};

struct BioAnimEntity {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual BioAnimSubObject* GetSubObject();
};

struct BioEntityRegistry {
    BioAnimEntity* FindEntity(void* keyPtr);
};

struct BioAnimAppGlobals {
    uint8_t pad00[0xa0];
    BioEntityRegistry* registry;
};

extern BioAnimAppGlobals* g_animApp;

struct BioAnimTrigger {
    uint8_t pad00[0x08];
    uint32_t payloadData;
    uint8_t pad0c[0x3b8];
    uint32_t entityKey;

    void sub_004a8be0();
};

void BioAnimTrigger::sub_004a8be0() {
    
    BioEntityRegistry* reg = g_animApp->registry;
    BioAnimEntity* entity = reg->FindEntity(&entityKey);
    if (entity != 0) {
        if (entity->GetSubObject() != 0) {
            BioAnimSubObject* sub = entity->GetSubObject();
            if (sub != 0) {
                sub->CreateAnimEvent()->FinalizeEvent(
                    0x17, 0xffff, 3, &payloadData,
                    0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0);
            }
        }
    }
    
}
