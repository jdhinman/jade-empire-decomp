// Function: je_crt_005053c0
// Address:  0x005053c0 (1363 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:14:16.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005053c0
/*
 * Notes:
 * CGameEffectListHandler::InitializeHandlerTables (0x005053c0) allocates and populates the three 56-entry member-function dispatch tables that drive Jade Empire's Aurora Engine combat and gameplay effect system.
 * 
 * Object layout (CGameEffectListHandler):
 * - +0x00: vtable pointer
 * - +0x04: m_pOnApplyHandlers (EffectHandlerFn[56], 0xe0 bytes) — invoked when a CGameEffect is first applied to a CGameObject.
 * - +0x08: m_pOnRemoveHandlers (EffectHandlerFn[56], 0xe0 bytes) — invoked when an active effect expires or is dispelled.
 * - +0x0c: m_pOnPulseHandlers (EffectHandlerFn[56], 0xe0 bytes) — invoked periodically for duration/pulsing effects (slots 3, 6, 12, 23, 30, 34, 46, 54; e.g. OnPulseEffectTransformed).
 * 
 * Behavior & modding notes:
 * - Allocates all three 56-slot tables via operator new(0xe0), zero-initializes every slot in a single pass, then registers 52 active effect types (indices 1..55, leaving slots 0, 7, 9, and 10 null).
 * - Each effect type has its own distinct OnRemoveEffect* method in source; in the linked retail binary, MSVC linker Identical COMDAT Folding (/OPT:ICF) merges 26 empty no-op removal handlers onto 0x00505a70 (which returns the global success status dword at 0x006f4e74 via ret 8).
 * - Modders adding custom effect types can hook or extend the 4 unused table indices (0, 7, 9, 10) or expand EFFECT_TYPE_COUNT beyond 56 by patching the three 0xe0 allocations and the 0xe0 loop bound simultaneously.
 */

struct CGameObject;
struct CGameEffect;

enum GameEffectType {
    EFFECT_TYPE_STAT_MODIFY = 1,
    EFFECT_TYPE_HEALTH_MODIFY = 2,
    EFFECT_TYPE_DAMAGE_OVER_TIME = 3,
    EFFECT_TYPE_CHI_MODIFY = 4,
    EFFECT_TYPE_COMBAT_STATE = 5,
    EFFECT_TYPE_REGENERATION = 6,
    EFFECT_TYPE_DAMAGE_INSTANT = 8,
    EFFECT_TYPE_KNOCKBACK = 11,
    EFFECT_TYPE_TRANSFORMED = 12,
    EFFECT_TYPE_RESURRECT = 13,
    EFFECT_TYPE_HEAL_INSTANT = 14,
    EFFECT_TYPE_DISPEL = 15,
    EFFECT_TYPE_SHIELD_ABSORB = 16,
    EFFECT_TYPE_MOVEMENT_SPEED = 17,
    EFFECT_TYPE_STUN_INSTANT = 18,
    EFFECT_TYPE_VISUAL_CRUST = 19,
    EFFECT_TYPE_FORCE_ANIMATION = 20,
    EFFECT_TYPE_STANCE_LOCK = 21,
    EFFECT_TYPE_ARMOR_MODIFY = 22,
    EFFECT_TYPE_AREA_AURA = 23,
    EFFECT_TYPE_WEAPON_BONUS = 24,
    EFFECT_TYPE_BODY_STAT = 25,
    EFFECT_TYPE_MIND_STAT = 26,
    EFFECT_TYPE_SPIRIT_STAT = 27,
    EFFECT_TYPE_FOCUS_COST = 28,
    EFFECT_TYPE_FOCUS_MODIFY = 29,
    EFFECT_TYPE_POISON_PULSE = 30,
    EFFECT_TYPE_IMMUNITY = 31,
    EFFECT_TYPE_KNOCKDOWN = 32,
    EFFECT_TYPE_DAMAGE_RESISTANCE = 33,
    EFFECT_TYPE_BURN_PULSE = 34,
    EFFECT_TYPE_SCRIPT_EVENT = 35,
    EFFECT_TYPE_SLOW_MOTION = 36,
    EFFECT_TYPE_STAT_MODIFY_BASE = 37,
    EFFECT_TYPE_SOUND_TRIGGER = 38,
    EFFECT_TYPE_APPEARANCE_OVERRIDE = 39,
    EFFECT_TYPE_INVULNERABLE = 40,
    EFFECT_TYPE_SKILL_CHARM = 41,
    EFFECT_TYPE_SKILL_INTIMIDATE = 42,
    EFFECT_TYPE_SKILL_INTUITION = 43,
    EFFECT_TYPE_EXPERIENCE_GRANT = 44,
    EFFECT_TYPE_SILVER_GRANT = 45,
    EFFECT_TYPE_BLEED_PULSE = 46,
    EFFECT_TYPE_CAMERA_SHAKE = 47,
    EFFECT_TYPE_CONTROLLER_RUMBLE = 48,
    EFFECT_TYPE_DAMAGE_REDUCTION = 49,
    EFFECT_TYPE_STYLE_DESCRIPTOR_MOD = 50,
    EFFECT_TYPE_COMBAT_MODIFIER = 51,
    EFFECT_TYPE_DEATH_INSTANT = 52,
    EFFECT_TYPE_FACTION_OVERRIDE = 53,
    EFFECT_TYPE_HEARTBEAT_PULSE = 54,
    EFFECT_TYPE_STYLE_BONUS = 55,
    EFFECT_TYPE_COUNT = 56
};

class CGameEffectListHandler {
public:
    typedef int (CGameEffectListHandler::*EffectHandlerFn)(CGameObject*, CGameEffect*);

    void* m_pVTable;
    EffectHandlerFn* m_pOnApplyHandlers;
    EffectHandlerFn* m_pOnRemoveHandlers;
    EffectHandlerFn* m_pOnPulseHandlers;

    void InitializeHandlerTables();

    int OnApplyEffectStatModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStatModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectHealthModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectHealthModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectFocusModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectFocusModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectMovementSpeed(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectMovementSpeed(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSoundTrigger(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSoundTrigger(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStyleBonus(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStyleBonus(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDamageOverTime(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectChiModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectChiModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectHeartbeatPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectHeartbeatPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectHeartbeatPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectCombatState(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectCombatState(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectForceAnimation(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectForceAnimation(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStatModifyBase(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStanceLock(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStanceLock(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectRegeneration(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectRegeneration(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectRegeneration(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectArmorModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectArmorModify(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStunInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStunInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDeathInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDeathInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDamageInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectBodyStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectBodyStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectMindStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectMindStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSpiritStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSpiritStat(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectPoisonPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectPoisonPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectPoisonPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectCameraShake(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectCameraShake(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageResistance(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDamageResistance(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectKnockdown(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectKnockdown(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectFactionOverride(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectFactionOverride(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectBurnPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectBurnPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectBurnPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectKnockback(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectKnockback(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectFocusCost(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectFocusCost(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectBleedPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectBleedPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectBleedPulse(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectControllerRumble(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectControllerRumble(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectTransformed(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectTransformed(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectTransformed(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAppearanceOverride(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectAppearanceOverride(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectResurrect(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectResurrect(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectVisualCrust(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectVisualCrust(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectStyleDescriptorMod(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectHealInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectHealInstant(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSlowMotion(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSlowMotion(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectImmunity(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectImmunity(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectInvulnerable(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectInvulnerable(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectCombatModifier(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectCombatModifier(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDispel(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDispel(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectShieldAbsorb(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectShieldAbsorb(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectAreaAura(CGameObject* pObject, CGameEffect* pEffect);
    int OnPulseEffectAreaAura(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectAreaAura(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectDamageReduction(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectDamageReduction(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectWeaponBonus(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectWeaponBonus(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectScriptEvent(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectScriptEvent(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSkillCharm(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSkillCharm(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSkillIntimidate(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSkillIntimidate(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSkillIntuition(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSkillIntuition(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectExperienceGrant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectExperienceGrant(CGameObject* pObject, CGameEffect* pEffect);
    int OnApplyEffectSilverGrant(CGameObject* pObject, CGameEffect* pEffect);
    int OnRemoveEffectSilverGrant(CGameObject* pObject, CGameEffect* pEffect);
};

void CGameEffectListHandler::InitializeHandlerTables() {
    m_pOnApplyHandlers = new EffectHandlerFn[EFFECT_TYPE_COUNT];
    m_pOnRemoveHandlers = new EffectHandlerFn[EFFECT_TYPE_COUNT];
    m_pOnPulseHandlers = new EffectHandlerFn[EFFECT_TYPE_COUNT];

    for (int i = 0; i < EFFECT_TYPE_COUNT; i++) {
        m_pOnApplyHandlers[i] = 0;
        m_pOnRemoveHandlers[i] = 0;
        m_pOnPulseHandlers[i] = 0;
    }

    m_pOnApplyHandlers[EFFECT_TYPE_STAT_MODIFY] = &CGameEffectListHandler::OnApplyEffectStatModify;
    m_pOnRemoveHandlers[EFFECT_TYPE_STAT_MODIFY] = &CGameEffectListHandler::OnRemoveEffectStatModify;
    m_pOnApplyHandlers[EFFECT_TYPE_HEALTH_MODIFY] = &CGameEffectListHandler::OnApplyEffectHealthModify;
    m_pOnRemoveHandlers[EFFECT_TYPE_HEALTH_MODIFY] = &CGameEffectListHandler::OnRemoveEffectHealthModify;
    m_pOnApplyHandlers[EFFECT_TYPE_FOCUS_MODIFY] = &CGameEffectListHandler::OnApplyEffectFocusModify;
    m_pOnRemoveHandlers[EFFECT_TYPE_FOCUS_MODIFY] = &CGameEffectListHandler::OnRemoveEffectFocusModify;
    m_pOnApplyHandlers[EFFECT_TYPE_MOVEMENT_SPEED] = &CGameEffectListHandler::OnApplyEffectMovementSpeed;
    m_pOnRemoveHandlers[EFFECT_TYPE_MOVEMENT_SPEED] = &CGameEffectListHandler::OnRemoveEffectMovementSpeed;
    m_pOnApplyHandlers[EFFECT_TYPE_SOUND_TRIGGER] = &CGameEffectListHandler::OnApplyEffectSoundTrigger;
    m_pOnRemoveHandlers[EFFECT_TYPE_SOUND_TRIGGER] = &CGameEffectListHandler::OnRemoveEffectSoundTrigger;
    m_pOnApplyHandlers[EFFECT_TYPE_STYLE_BONUS] = &CGameEffectListHandler::OnApplyEffectStyleBonus;
    m_pOnRemoveHandlers[EFFECT_TYPE_STYLE_BONUS] = &CGameEffectListHandler::OnRemoveEffectStyleBonus;
    m_pOnApplyHandlers[EFFECT_TYPE_DAMAGE_OVER_TIME] = &CGameEffectListHandler::OnApplyEffectDamageOverTime;
    m_pOnPulseHandlers[EFFECT_TYPE_DAMAGE_OVER_TIME] = &CGameEffectListHandler::OnPulseEffectDamageOverTime;
    m_pOnRemoveHandlers[EFFECT_TYPE_DAMAGE_OVER_TIME] = &CGameEffectListHandler::OnRemoveEffectDamageOverTime;
    m_pOnApplyHandlers[EFFECT_TYPE_CHI_MODIFY] = &CGameEffectListHandler::OnApplyEffectChiModify;
    m_pOnRemoveHandlers[EFFECT_TYPE_CHI_MODIFY] = &CGameEffectListHandler::OnRemoveEffectChiModify;
    m_pOnApplyHandlers[EFFECT_TYPE_HEARTBEAT_PULSE] = &CGameEffectListHandler::OnApplyEffectHeartbeatPulse;
    m_pOnPulseHandlers[EFFECT_TYPE_HEARTBEAT_PULSE] = &CGameEffectListHandler::OnPulseEffectHeartbeatPulse;
    m_pOnRemoveHandlers[EFFECT_TYPE_HEARTBEAT_PULSE] = &CGameEffectListHandler::OnRemoveEffectHeartbeatPulse;
    m_pOnApplyHandlers[EFFECT_TYPE_COMBAT_STATE] = &CGameEffectListHandler::OnApplyEffectCombatState;
    m_pOnRemoveHandlers[EFFECT_TYPE_COMBAT_STATE] = &CGameEffectListHandler::OnRemoveEffectCombatState;
    m_pOnApplyHandlers[EFFECT_TYPE_FORCE_ANIMATION] = &CGameEffectListHandler::OnApplyEffectForceAnimation;
    m_pOnRemoveHandlers[EFFECT_TYPE_FORCE_ANIMATION] = &CGameEffectListHandler::OnRemoveEffectForceAnimation;
    m_pOnApplyHandlers[EFFECT_TYPE_STAT_MODIFY_BASE] = &CGameEffectListHandler::OnApplyEffectStatModifyBase;
    m_pOnRemoveHandlers[EFFECT_TYPE_STAT_MODIFY_BASE] = &CGameEffectListHandler::OnRemoveEffectStatModifyBase;
    m_pOnApplyHandlers[EFFECT_TYPE_STANCE_LOCK] = &CGameEffectListHandler::OnApplyEffectStanceLock;
    m_pOnRemoveHandlers[EFFECT_TYPE_STANCE_LOCK] = &CGameEffectListHandler::OnRemoveEffectStanceLock;
    m_pOnApplyHandlers[EFFECT_TYPE_REGENERATION] = &CGameEffectListHandler::OnApplyEffectRegeneration;
    m_pOnPulseHandlers[EFFECT_TYPE_REGENERATION] = &CGameEffectListHandler::OnPulseEffectRegeneration;
    m_pOnRemoveHandlers[EFFECT_TYPE_REGENERATION] = &CGameEffectListHandler::OnRemoveEffectRegeneration;
    m_pOnApplyHandlers[EFFECT_TYPE_ARMOR_MODIFY] = &CGameEffectListHandler::OnApplyEffectArmorModify;
    m_pOnRemoveHandlers[EFFECT_TYPE_ARMOR_MODIFY] = &CGameEffectListHandler::OnRemoveEffectArmorModify;
    m_pOnApplyHandlers[EFFECT_TYPE_STUN_INSTANT] = &CGameEffectListHandler::OnApplyEffectStunInstant;
    m_pOnRemoveHandlers[EFFECT_TYPE_STUN_INSTANT] = &CGameEffectListHandler::OnRemoveEffectStunInstant;
    m_pOnApplyHandlers[EFFECT_TYPE_DEATH_INSTANT] = &CGameEffectListHandler::OnApplyEffectDeathInstant;
    m_pOnRemoveHandlers[EFFECT_TYPE_DEATH_INSTANT] = &CGameEffectListHandler::OnRemoveEffectDeathInstant;
    m_pOnApplyHandlers[EFFECT_TYPE_DAMAGE_INSTANT] = &CGameEffectListHandler::OnApplyEffectDamageInstant;
    m_pOnRemoveHandlers[EFFECT_TYPE_DAMAGE_INSTANT] = &CGameEffectListHandler::OnRemoveEffectDamageInstant;
    m_pOnApplyHandlers[EFFECT_TYPE_BODY_STAT] = &CGameEffectListHandler::OnApplyEffectBodyStat;
    m_pOnRemoveHandlers[EFFECT_TYPE_BODY_STAT] = &CGameEffectListHandler::OnRemoveEffectBodyStat;
    m_pOnApplyHandlers[EFFECT_TYPE_MIND_STAT] = &CGameEffectListHandler::OnApplyEffectMindStat;
    m_pOnRemoveHandlers[EFFECT_TYPE_MIND_STAT] = &CGameEffectListHandler::OnRemoveEffectMindStat;
    m_pOnApplyHandlers[EFFECT_TYPE_SPIRIT_STAT] = &CGameEffectListHandler::OnApplyEffectSpiritStat;
    m_pOnRemoveHandlers[EFFECT_TYPE_SPIRIT_STAT] = &CGameEffectListHandler::OnRemoveEffectSpiritStat;
    m_pOnApplyHandlers[EFFECT_TYPE_POISON_PULSE] = &CGameEffectListHandler::OnApplyEffectPoisonPulse;
    m_pOnPulseHandlers[EFFECT_TYPE_POISON_PULSE] = &CGameEffectListHandler::OnPulseEffectPoisonPulse;
    m_pOnRemoveHandlers[EFFECT_TYPE_POISON_PULSE] = &CGameEffectListHandler::OnRemoveEffectPoisonPulse;
    m_pOnApplyHandlers[EFFECT_TYPE_CAMERA_SHAKE] = &CGameEffectListHandler::OnApplyEffectCameraShake;
    m_pOnRemoveHandlers[EFFECT_TYPE_CAMERA_SHAKE] = &CGameEffectListHandler::OnRemoveEffectCameraShake;
    m_pOnApplyHandlers[EFFECT_TYPE_DAMAGE_RESISTANCE] = &CGameEffectListHandler::OnApplyEffectDamageResistance;
    m_pOnRemoveHandlers[EFFECT_TYPE_DAMAGE_RESISTANCE] = &CGameEffectListHandler::OnRemoveEffectDamageResistance;
    m_pOnApplyHandlers[EFFECT_TYPE_KNOCKDOWN] = &CGameEffectListHandler::OnApplyEffectKnockdown;
    m_pOnRemoveHandlers[EFFECT_TYPE_KNOCKDOWN] = &CGameEffectListHandler::OnRemoveEffectKnockdown;
    m_pOnApplyHandlers[EFFECT_TYPE_FACTION_OVERRIDE] = &CGameEffectListHandler::OnApplyEffectFactionOverride;
    m_pOnRemoveHandlers[EFFECT_TYPE_FACTION_OVERRIDE] = &CGameEffectListHandler::OnRemoveEffectFactionOverride;
    m_pOnApplyHandlers[EFFECT_TYPE_BURN_PULSE] = &CGameEffectListHandler::OnApplyEffectBurnPulse;
    m_pOnPulseHandlers[EFFECT_TYPE_BURN_PULSE] = &CGameEffectListHandler::OnPulseEffectBurnPulse;
    m_pOnRemoveHandlers[EFFECT_TYPE_BURN_PULSE] = &CGameEffectListHandler::OnRemoveEffectBurnPulse;
    m_pOnApplyHandlers[EFFECT_TYPE_KNOCKBACK] = &CGameEffectListHandler::OnApplyEffectKnockback;
    m_pOnRemoveHandlers[EFFECT_TYPE_KNOCKBACK] = &CGameEffectListHandler::OnRemoveEffectKnockback;
    m_pOnApplyHandlers[EFFECT_TYPE_FOCUS_COST] = &CGameEffectListHandler::OnApplyEffectFocusCost;
    m_pOnRemoveHandlers[EFFECT_TYPE_FOCUS_COST] = &CGameEffectListHandler::OnRemoveEffectFocusCost;
    m_pOnApplyHandlers[EFFECT_TYPE_BLEED_PULSE] = &CGameEffectListHandler::OnApplyEffectBleedPulse;
    m_pOnRemoveHandlers[EFFECT_TYPE_BLEED_PULSE] = &CGameEffectListHandler::OnRemoveEffectBleedPulse;
    m_pOnPulseHandlers[EFFECT_TYPE_BLEED_PULSE] = &CGameEffectListHandler::OnPulseEffectBleedPulse;
    m_pOnApplyHandlers[EFFECT_TYPE_CONTROLLER_RUMBLE] = &CGameEffectListHandler::OnApplyEffectControllerRumble;
    m_pOnRemoveHandlers[EFFECT_TYPE_CONTROLLER_RUMBLE] = &CGameEffectListHandler::OnRemoveEffectControllerRumble;
    m_pOnApplyHandlers[EFFECT_TYPE_TRANSFORMED] = &CGameEffectListHandler::OnApplyEffectTransformed;
    m_pOnPulseHandlers[EFFECT_TYPE_TRANSFORMED] = &CGameEffectListHandler::OnPulseEffectTransformed;
    m_pOnRemoveHandlers[EFFECT_TYPE_TRANSFORMED] = &CGameEffectListHandler::OnRemoveEffectTransformed;
    m_pOnApplyHandlers[EFFECT_TYPE_APPEARANCE_OVERRIDE] = &CGameEffectListHandler::OnApplyEffectAppearanceOverride;
    m_pOnRemoveHandlers[EFFECT_TYPE_APPEARANCE_OVERRIDE] = &CGameEffectListHandler::OnRemoveEffectAppearanceOverride;
    m_pOnApplyHandlers[EFFECT_TYPE_RESURRECT] = &CGameEffectListHandler::OnApplyEffectResurrect;
    m_pOnRemoveHandlers[EFFECT_TYPE_RESURRECT] = &CGameEffectListHandler::OnRemoveEffectResurrect;
    m_pOnApplyHandlers[EFFECT_TYPE_VISUAL_CRUST] = &CGameEffectListHandler::OnApplyEffectVisualCrust;
    m_pOnRemoveHandlers[EFFECT_TYPE_VISUAL_CRUST] = &CGameEffectListHandler::OnRemoveEffectVisualCrust;
    m_pOnApplyHandlers[EFFECT_TYPE_STYLE_DESCRIPTOR_MOD] = &CGameEffectListHandler::OnApplyEffectStyleDescriptorMod;
    m_pOnRemoveHandlers[EFFECT_TYPE_STYLE_DESCRIPTOR_MOD] = &CGameEffectListHandler::OnRemoveEffectStyleDescriptorMod;
    m_pOnApplyHandlers[EFFECT_TYPE_HEAL_INSTANT] = &CGameEffectListHandler::OnApplyEffectHealInstant;
    m_pOnRemoveHandlers[EFFECT_TYPE_HEAL_INSTANT] = &CGameEffectListHandler::OnRemoveEffectHealInstant;
    m_pOnApplyHandlers[EFFECT_TYPE_SLOW_MOTION] = &CGameEffectListHandler::OnApplyEffectSlowMotion;
    m_pOnRemoveHandlers[EFFECT_TYPE_SLOW_MOTION] = &CGameEffectListHandler::OnRemoveEffectSlowMotion;
    m_pOnApplyHandlers[EFFECT_TYPE_IMMUNITY] = &CGameEffectListHandler::OnApplyEffectImmunity;
    m_pOnRemoveHandlers[EFFECT_TYPE_IMMUNITY] = &CGameEffectListHandler::OnRemoveEffectImmunity;
    m_pOnApplyHandlers[EFFECT_TYPE_INVULNERABLE] = &CGameEffectListHandler::OnApplyEffectInvulnerable;
    m_pOnRemoveHandlers[EFFECT_TYPE_INVULNERABLE] = &CGameEffectListHandler::OnRemoveEffectInvulnerable;
    m_pOnApplyHandlers[EFFECT_TYPE_COMBAT_MODIFIER] = &CGameEffectListHandler::OnApplyEffectCombatModifier;
    m_pOnRemoveHandlers[EFFECT_TYPE_COMBAT_MODIFIER] = &CGameEffectListHandler::OnRemoveEffectCombatModifier;
    m_pOnApplyHandlers[EFFECT_TYPE_DISPEL] = &CGameEffectListHandler::OnApplyEffectDispel;
    m_pOnRemoveHandlers[EFFECT_TYPE_DISPEL] = &CGameEffectListHandler::OnRemoveEffectDispel;
    m_pOnApplyHandlers[EFFECT_TYPE_SHIELD_ABSORB] = &CGameEffectListHandler::OnApplyEffectShieldAbsorb;
    m_pOnRemoveHandlers[EFFECT_TYPE_SHIELD_ABSORB] = &CGameEffectListHandler::OnRemoveEffectShieldAbsorb;
    m_pOnApplyHandlers[EFFECT_TYPE_AREA_AURA] = &CGameEffectListHandler::OnApplyEffectAreaAura;
    m_pOnPulseHandlers[EFFECT_TYPE_AREA_AURA] = &CGameEffectListHandler::OnPulseEffectAreaAura;
    m_pOnRemoveHandlers[EFFECT_TYPE_AREA_AURA] = &CGameEffectListHandler::OnRemoveEffectAreaAura;
    m_pOnApplyHandlers[EFFECT_TYPE_DAMAGE_REDUCTION] = &CGameEffectListHandler::OnApplyEffectDamageReduction;
    m_pOnRemoveHandlers[EFFECT_TYPE_DAMAGE_REDUCTION] = &CGameEffectListHandler::OnRemoveEffectDamageReduction;
    m_pOnApplyHandlers[EFFECT_TYPE_WEAPON_BONUS] = &CGameEffectListHandler::OnApplyEffectWeaponBonus;
    m_pOnRemoveHandlers[EFFECT_TYPE_WEAPON_BONUS] = &CGameEffectListHandler::OnRemoveEffectWeaponBonus;
    m_pOnApplyHandlers[EFFECT_TYPE_SCRIPT_EVENT] = &CGameEffectListHandler::OnApplyEffectScriptEvent;
    m_pOnRemoveHandlers[EFFECT_TYPE_SCRIPT_EVENT] = &CGameEffectListHandler::OnRemoveEffectScriptEvent;
    m_pOnApplyHandlers[EFFECT_TYPE_SKILL_CHARM] = &CGameEffectListHandler::OnApplyEffectSkillCharm;
    m_pOnRemoveHandlers[EFFECT_TYPE_SKILL_CHARM] = &CGameEffectListHandler::OnRemoveEffectSkillCharm;
    m_pOnApplyHandlers[EFFECT_TYPE_SKILL_INTIMIDATE] = &CGameEffectListHandler::OnApplyEffectSkillIntimidate;
    m_pOnRemoveHandlers[EFFECT_TYPE_SKILL_INTIMIDATE] = &CGameEffectListHandler::OnRemoveEffectSkillIntimidate;
    m_pOnApplyHandlers[EFFECT_TYPE_SKILL_INTUITION] = &CGameEffectListHandler::OnApplyEffectSkillIntuition;
    m_pOnRemoveHandlers[EFFECT_TYPE_SKILL_INTUITION] = &CGameEffectListHandler::OnRemoveEffectSkillIntuition;
    m_pOnApplyHandlers[EFFECT_TYPE_EXPERIENCE_GRANT] = &CGameEffectListHandler::OnApplyEffectExperienceGrant;
    m_pOnRemoveHandlers[EFFECT_TYPE_EXPERIENCE_GRANT] = &CGameEffectListHandler::OnRemoveEffectExperienceGrant;
    m_pOnApplyHandlers[EFFECT_TYPE_SILVER_GRANT] = &CGameEffectListHandler::OnApplyEffectSilverGrant;
    m_pOnRemoveHandlers[EFFECT_TYPE_SILVER_GRANT] = &CGameEffectListHandler::OnRemoveEffectSilverGrant;
}
