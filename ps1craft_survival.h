#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PS1_HOTBAR_SIZE         9
#define PS1_INV_COLS            9
#define PS1_INV_ROWS            3
#define PS1_INV_SIZE            (PS1_INV_COLS * PS1_INV_ROWS)
#define PS1_TOTAL_SLOTS         (PS1_HOTBAR_SIZE + PS1_INV_SIZE)
#define PS1_MAX_DROPS           128

#define PS1_HUNGER_MAX          20.0f
#define PS1_EXHAUSTION_CAP      4.0f
#define PS1_SPRINT_MIN_HUNGER   6.0f
#define PS1_REGEN_MIN_HUNGER    18.0f

typedef enum {
    PS1_MODE_CREATIVE = 0,
    PS1_MODE_SURVIVAL = 1
} Ps1GameMode;

typedef enum {
    ITEM_NONE = 0,
    ITEM_DIRT,
    ITEM_STONE,
    ITEM_COBBLESTONE,
    ITEM_WOOD_PLANKS,
    ITEM_STICK,
    ITEM_WOOD_PICKAXE,
    ITEM_STONE_PICKAXE,
    ITEM_IRON_PICKAXE,
    ITEM_WOOD_SWORD,
    ITEM_STONE_SWORD,
    ITEM_APPLE,
    ITEM_BREAD,
    ITEM_RAW_MEAT,
    ITEM_COOKED_MEAT,
    ITEM_ROTTEN_FLESH,
    ITEM_LEATHER_HELMET,
    ITEM_LEATHER_CHEST,
    ITEM_LEATHER_LEGS,
    ITEM_LEATHER_BOOTS,
    ITEM_COUNT
} Ps1ItemId;

typedef enum {
    CAT_BLOCK = 0,
    CAT_MATERIAL,
    CAT_TOOL,
    CAT_WEAPON,
    CAT_FOOD,
    CAT_ARMOR
} Ps1ItemCategory;

typedef struct {
    Ps1ItemId id;
    const char* name;
    Ps1ItemCategory category;
    uint8_t max_stack;
    uint16_t max_durability;
    float food_points;
    float saturation_gain;
    float eat_duration_sec;
    bool hunger_effect;
    float effect_chance;
    float armor_points;
    float attack_damage;
    float mining_speed;
} Ps1ItemDef;

typedef struct {
    Ps1ItemId id;
    uint8_t count;
    uint16_t durability;
} Ps1ItemStack;

typedef struct {
    float x, y, z;
    Ps1ItemStack stack;
    float age;
    bool active;
} Ps1DroppedItem;

typedef struct {
    Ps1GameMode mode;

    float hp;
    float max_hp;
    float hunger;
    float max_hunger;
    float saturation;
    float exhaustion;
    float air;
    float max_air;

    float regen_timer;
    float starve_timer;
    float effect_timer;
    float invuln_timer;

    bool is_eating;
    Ps1ItemId eating_item;
    float eat_timer;

    bool is_falling;
    float fall_start_y;

    float spawn_x;
    float spawn_y;
    float spawn_z;
    bool has_custom_spawn;

    bool is_dead;
    float death_timer;

    int selected_slot;
    Ps1ItemStack slots[PS1_TOTAL_SLOTS];
    Ps1DroppedItem drops[PS1_MAX_DROPS];
} Ps1CraftPlayer;

typedef struct {
    float sprint_exhaustion_per_sec;
    float swim_exhaustion_per_sec;
    float jump_exhaustion;
    float jump_water_exhaustion;
    float mine_exhaustion;
    float attack_exhaustion;
    float hunger_effect_exhaustion_per_sec;
    float regen_interval_sec;
    float regen_exhaustion_cost;
    float starve_interval_sec;
    float starve_damage;
    float fall_safe_height;
    float fall_damage_per_block;
    float air_drain_per_sec;
    float air_regen_per_sec;
    float drown_damage_per_sec;
    float invuln_duration;
    float pickup_radius;
    float drop_lifetime_sec;
    bool drop_inventory_on_death;
    bool allow_respawn;
} Ps1SurvivalConfig;

extern const Ps1ItemDef g_ps1_items[ITEM_COUNT];
extern const Ps1SurvivalConfig g_ps1_cfg;

const Ps1ItemDef* ps1_item_def(Ps1ItemId id);

void ps1_player_init(Ps1CraftPlayer* p, Ps1GameMode mode, float sx, float sy, float sz);
void ps1_set_mode(Ps1CraftPlayer* p, Ps1GameMode mode);
void ps1_set_spawn(Ps1CraftPlayer* p, float x, float y, float z);

bool ps1_can_sprint(const Ps1CraftPlayer* p);
bool ps1_can_jump(const Ps1CraftPlayer* p);
bool ps1_hunger_shaking(const Ps1CraftPlayer* p);

bool ps1_give_item(Ps1CraftPlayer* p, Ps1ItemId id, uint8_t count);
bool ps1_consume_selected(Ps1CraftPlayer* p, uint8_t count);
bool ps1_damage_selected_tool(Ps1CraftPlayer* p, uint16_t amount);
Ps1ItemStack* ps1_selected_stack(Ps1CraftPlayer* p);

bool ps1_start_eating(Ps1CraftPlayer* p);
void ps1_cancel_eating(Ps1CraftPlayer* p);
void ps1_add_exhaustion(Ps1CraftPlayer* p, float amount);
void ps1_on_jump(Ps1CraftPlayer* p, bool in_water);
void ps1_on_block_mined(Ps1CraftPlayer* p, bool effective_tool);
void ps1_on_attack(Ps1CraftPlayer* p, float* out_damage);

float ps1_armor_points(const Ps1CraftPlayer* p);
void ps1_apply_damage(Ps1CraftPlayer* p, float raw_amount, bool bypass_armor);
void ps1_apply_fall_damage(Ps1CraftPlayer* p, float y, bool on_ground, bool in_water);

void ps1_spawn_drop(Ps1CraftPlayer* p, float x, float y, float z, Ps1ItemStack stack);
void ps1_drop_inventory(Ps1CraftPlayer* p, float x, float y, float z);
void ps1_update_drops(Ps1CraftPlayer* p, float dt, float px, float py, float pz);

void ps1_kill(Ps1CraftPlayer* p, float x, float y, float z);
void ps1_respawn(Ps1CraftPlayer* p, float* out_x, float* out_y, float* out_z);

void ps1_update(
    Ps1CraftPlayer* p,
    float dt,
    float* px, float* py, float* pz,
    bool sprint_input,
    bool on_ground,
    bool in_water,
    bool eat_held,
    bool respawn_pressed
);

void ps1_draw_hud(const Ps1CraftPlayer* p);

#ifdef __cplusplus
}
#endif
