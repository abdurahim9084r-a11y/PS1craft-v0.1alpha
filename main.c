#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <psxgte.h>
#include <psxgpu.h>
#include <psxpad.h>
#include <psxapi.h>
#include <psxcd.h>
#include "ps1craft_survival.h"
#include "data_loader.h"

#define SCREEN_XRES 320
#define SCREEN_YRES 240
#define OT_LEN      16
#define PACKET_LEN  4096

static DISPENV disp[2];
static DRAWENV draw[2];
static int db = 0;

static u_long ot[2][OT_LEN];
static char pribuff[2][PACKET_LEN];
static char *nextpri;

static char padbuff[2][34];

void ps1craft_draw_rect(int x, int y, int w, int h, unsigned int rgba) {
    TILE *tile = (TILE *)nextpri;
    setTile(tile);
    setXY0(tile, x, y);
    setWH(tile, w, h);
    setRGB0(tile, (rgba >> 0) & 0xFF, (rgba >> 8) & 0xFF, (rgba >> 16) & 0xFF);
    addPrim(ot[db], tile);
    nextpri += sizeof(TILE);
}

void ps1craft_draw_text(int x, int y, const char *text, unsigned int rgba) {
    (void)rgba;
    FntPrint(-1, "%s\n", text);
}

void ps1craft_teleport_player(float x, float y, float z) {
    (void)x; (void)y; (void)z;
}

static void init_display(void) {
    ResetGraph(0);

    SetDefDispEnv(&disp[0], 0, 0, SCREEN_XRES, SCREEN_YRES);
    SetDefDispEnv(&disp[1], 0, SCREEN_YRES, SCREEN_XRES, SCREEN_YRES);

    SetDefDrawEnv(&draw[0], 0, SCREEN_YRES, SCREEN_XRES, SCREEN_YRES);
    SetDefDrawEnv(&draw[1], 0, 0, SCREEN_XRES, SCREEN_YRES);

    setRGB0(&draw[0], 63, 0, 127);
    setRGB0(&draw[1], 63, 0, 127);
    draw[0].isbg = 1;
    draw[1].isbg = 1;

    PutDispEnv(&disp[0]);
    PutDrawEnv(&draw[0]);

    FntLoad(960, 0);
    FntOpen(16, 16, 288, 160, 0, 512);
}

static void display_frame(void) {
    DrawSync(0);
    VSync(0);

    PutDispEnv(&disp[db]);
    PutDrawEnv(&draw[db]);
    SetDispMask(1);

    DrawOTag(ot[db] + OT_LEN - 1);

    db = !db;
    nextpri = pribuff[db];
    ClearOTagR(ot[db], OT_LEN);
}

int main(void) {
    init_display();
    CdInit();

    InitPAD(padbuff[0], 34, padbuff[1], 34);
    StartPAD();
    ChangeClearPAD(0);

    Ps1SurvivalConfig surv_cfg = g_ps1_cfg;
    Ps1ArmorConfig armor_cfg = { 20.0f, 0.04f, 0.8f };
    Ps1ItemDef items[ITEM_COUNT];
    memcpy(items, g_ps1_items, sizeof(items));

    float max_hp = 20.0f, max_air = 10.0f, max_hunger = 20.0f;
    float start_sat = 5.0f, sprint_min = 6.0f, regen_min = 18.0f, ex_cap = 4.0f;

    bool loaded = ps1_load_all_data(
        "cdrom:\\DATA",
        &surv_cfg, &armor_cfg, items,
        &max_hp, &max_air, &max_hunger, &start_sat, &sprint_min, &regen_min, &ex_cap
    );

    if (!loaded) {
        loaded = ps1_load_all_data(
            "data",
            &surv_cfg, &armor_cfg, items,
            &max_hp, &max_air, &max_hunger, &start_sat, &sprint_min, &regen_min, &ex_cap
        );
    }

    Ps1CraftPlayer player;
    ps1_player_init(&player, PS1_MODE_SURVIVAL, 0.0f, 64.0f, 0.0f);
    ps1_give_item(&player, ITEM_WOOD_PICKAXE, 1);
    ps1_give_item(&player, ITEM_APPLE, 8);

    float px = 0.0f, py = 64.0f, pz = 0.0f;
    nextpri = pribuff[db];
    ClearOTagR(ot[db], OT_LEN);

    while (1) {
        PADTYPE *pad = (PADTYPE *)padbuff[0];
        u_short btn = (pad->stat == 0) ? ~pad->btn : 0;

        bool sprint_input    = (btn & PAD_R1) != 0;
        bool eat_held        = (btn & PAD_CIRCLE) != 0;
        bool respawn_pressed = (btn & PAD_CROSS) != 0;

        ps1_update(&player, 1.0f / 60.0f, &px, &py, &pz, sprint_input, true, false, eat_held, respawn_pressed);
        ps1_draw_hud(&player);

        FntPrint(-1, "PS1craft v0.1 alpha\n");
        FntPrint(-1, "Data: %s\n", loaded ? "OK" : "FALLBACK");
        FntPrint(-1, "HP: %d/%d  Hunger: %d/%d\n", (int)player.hp, (int)max_hp, (int)player.hunger, (int)max_hunger);
        FntFlush(-1);

        display_frame();
    }

    return 0;
}
