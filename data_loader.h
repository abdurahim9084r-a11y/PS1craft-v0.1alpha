#pragma once
#include <stdbool.h>
#include "ps1craft_survival.h"

typedef struct {
    float max_armor_points;
    float reduction_per_point;
    float max_reduction;
} Ps1ArmorConfig;

bool ps1_load_all_data(
    const char* data_dir,
    Ps1SurvivalConfig* surv_cfg,
    Ps1ArmorConfig* armor_cfg,
    Ps1ItemDef* items,
    float* out_max_hp,
    float* out_max_air,
    float* out_max_hunger,
    float* out_start_saturation,
    float* out_sprint_min_hunger,
    float* out_regen_min_hunger,
    float* out_exhaustion_cap
);
