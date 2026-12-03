// Function: je_crt_00500cd0
// Address:  0x00500cd0 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:37:18.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500cd0
/*
 * Notes:
 * Entity visual effect controller at 0x00500cd0 (Engine_Runtime_CRT.cpp) taking six 32-bit parameters and always returning 1. It constructs a local 12-byte engine string with a default effect slot name and overwrites it with an alternate slot name when the sixth parameter (bFlag) is non-zero. If both the first and second parameters are non-zero, it applies the effect on both sub-render objects at this+0x40 and this+0x90 (when non-null) by calling vtable+0x1a4 with the C string, parameters 1 through 5, and constant mode 6. Otherwise, if either of the first two parameters is zero, it clears the named effect on both sub-render objects by calling vtable+0x1a0 with the C string. Modders adjusting creature or weapon shader/material overlays can use this pair of vtable slots (0x1a0 clear, 0x1a4 set) to track dual-model visual state synchronization across body and attachment meshes.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C(const char* psz);
    ~CString0C();
    CString0C& operator=(const char* psz);
    const char* CStr();
};

struct CRenderObj {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();

    virtual void ClearEffect(const char* pszName);
    virtual void SetEffect(const char* pszName, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t nMode);
};

struct CEntity {
    int32_t m_pad00[16];
    CRenderObj* m_p40;
    int32_t m_pad44[19];
    CRenderObj* m_p90;
    int32_t ApplyVisualEffect(int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t bFlag);
};

int32_t CEntity::ApplyVisualEffect(int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t bFlag) {
    CString0C sName("default");
    if (bFlag) {
        sName = "alt";
    }
    if (a1 && a2) {
        if (m_p40) {
            m_p40->SetEffect(sName.CStr(), a1, a2, a3, a4, a5, 6);
        }
        if (m_p90) {
            m_p90->SetEffect(sName.CStr(), a1, a2, a3, a4, a5, 6);
        }
    } else {
        if (m_p40) {
            m_p40->ClearEffect(sName.CStr());
        }
        if (m_p90) {
            m_p90->ClearEffect(sName.CStr());
        }
    }
    return 1;
}
