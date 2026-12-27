// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Places where this game needs the port's help. Addresses: default.xex, USA (docs/PORTING-hp7dh1.md).
#include "ppc_recomp_shared.h"
#include "host/host.h"
#include "overlay.h"
#include "x360.h"

#include <atomic>
#include <cmath>
#include <time.h>

PPC_FUNC_IMPL(__imp__sub_820EE290);
PPC_FUNC_IMPL(__imp__sub_82116F20);
PPC_FUNC_IMPL(__imp__sub_82121D08);
PPC_FUNC_IMPL(__imp__sub_822853B0);
PPC_FUNC_IMPL(__imp__sub_8225D190);
PPC_FUNC_IMPL(__imp__sub_8226BBB0);
PPC_FUNC_IMPL(__imp__sub_82278998);
PPC_EXTERN_FUNC(sub_8225CEC8);

// ---- the frame rate ------------------------------------------------------------------------------------------------------------
// The game asks Direct3D once, when it makes the device, to show each picture for two refreshes: 30 a second. Its world follows the measured
// time, so one refresh gives 60 at the same speed. Its films do not: they go on by one picture each time the game draws, so they keep two.
static uint64_t now_ms() { return clock_gettime_nsec_np(CLOCK_UPTIME_RAW) / 1000000; }
extern std::atomic<int> play_vblanks;           // the Frame Rate row (game.cpp)
static std::atomic<uint64_t> film_at{0};        // when a film last went on; 0: never
static std::atomic<bool> world_drawn{false};    // since the last picture

PPC_FUNC(sub_8225D190)                          // the film player, once a picture. r3: +496 its open file, +644 pictures decoded
{
    constexpr uint32_t FILE = 496, DECODED = 644;
    const uint32_t player = ctx.r3.u32, before = PPC_LOAD_U32(player + DECODED);
    const bool open = PPC_LOAD_U32(player + FILE) != 0;
    __imp__sub_8225D190(ctx, base);
    if ((open || PPC_LOAD_U32(player + FILE)) && PPC_LOAD_U32(player + DECODED) != before) film_at = now_ms();
}

PPC_FUNC(sub_822853B0)                          // tells the GPU how long the next picture stays. r3: the device
{
    constexpr uint32_t INTERVAL = 13808, TWO = 2, ONE = 1;
    constexpr uint64_t FILM_ENDS = 250;         // milliseconds without a new picture of the film
    const uint32_t place = ctx.r3.u32 + INTERVAL;
    const uint64_t film = film_at;
    const bool plays = film && now_ms() - film <= FILM_ENDS;
    const bool fast = play_vblanks == 1 && PPC_LOAD_U32(place) == TWO && !plays;
    // Aspect Ratio: a film, and the main menu in front of one, keep 16:9 until the world is drawn again. There is nothing beyond their sides.
    if (const bool world = world_drawn.exchange(false); plays) host_settings.own_shape = true;
    else if (world) host_settings.own_shape = false;
    host_settings.picture_vblanks = fast ? 1 : 2;       // the window shows at the same pace
    if (fast) PPC_STORE_U32(place, ONE);
    __imp__sub_822853B0(ctx, base);
    if (fast && PPC_LOAD_U32(place) == ONE) PPC_STORE_U32(place, TWO);
}

// ---- skipping films ------------------------------------------------------------------------------------------------------------
// The game cannot skip a film of its story, though its own function for that is there: it stops the film and its sound, and the next film or the
// level follows. Start or Back calls it. Both together open the settings menu, so a press counts when it ends, and only if it was one of them alone.
static uint16_t held[4];                        // what the game reads from each pad; its main thread only

PPC_FUNC(sub_82278998)                          // reads a pad. r3: which, r4: XINPUT_STATE
{
    const uint32_t pad = ctx.r3.u32, state = ctx.r4.u32;
    __imp__sub_82278998(ctx, base);
    if (pad < 4 && state) held[pad] = ctx.r3.u32 ? 0 : PPC_LOAD_U16(state + 4);
}

static bool skip_pressed()
{
    constexpr uint16_t START = 0x10, BACK = 0x20;
    constexpr uint64_t LONGEST = 1000;          // milliseconds; longer: the settings menu was open meanwhile
    static uint16_t before;
    static uint64_t since;                      // when one of them went down alone; 0: not
    const uint16_t now = (held[0] | held[1] | held[2] | held[3]) & (START | BACK);
    if (now && !before) since = now_ms();
    if (now == (START | BACK) || overlay_input_blocked()) since = 0;
    const bool pressed = !now && before && since && now_ms() - since <= LONGEST;
    if (!now) since = 0;
    before = now;
    return pressed;
}

PPC_FUNC(sub_8226BBB0)                          // the films of the story. r4: 0 begins, 1 each picture, 2 ends
{
    constexpr uint32_t PLAYER = 0x823E7FCC, FILM = 496, DECODED = 644, NUMBER = 4, BEGINS = 0, PLAYS = 1;
    constexpr uint32_t FIRST = 30;              // pictures: a press for what came before the film does not count
    const uint32_t part = ctx.r4.u32, player = PPC_LOAD_U32(PLAYER);
    if (part == PLAYS && player && skip_pressed())
    {
        const uint32_t film = PPC_LOAD_U32(player + FILM), pictures = PPC_LOAD_U32(player + DECODED);
        if (film && pictures >= FIRST)
        {
            x360_log("film", "skipped after %u pictures", pictures);
            PPCContext call = ctx;
            call.r3.u64 = player, call.r4.u64 = PPC_LOAD_U32(film + NUMBER);      // this film only, not those that wait
            sub_8225CEC8(call, base);
        }
    }
    __imp__sub_8226BBB0(ctx, base);
    if (part == PLAYS) return;
    x360_log("film", part == BEGINS ? "the story's film begins" : "the story's film ends");
    overlay_note(part == BEGINS ? "Press Start or Back to skip the cutscene" : nullptr, 5000);
}

// ---- the picture's shape -------------------------------------------------------------------------------------------------------
// Aspect Ratio (engine/x360/host/picture_look.h): the finished picture is stretched to its shape, so what is drawn gets narrower or lower first.
// The world then shows more; the status display, which has a camera of its own, stays in the middle. Films and the main menu: sub_822853B0.
// A projection is made from f1, the angle from side to side (1 / tan of its half scales x), and f2, the shape (f2 / tan scales y).
static void fit_view(PPCRegister &angle, PPCRegister &aspect)
{
    const PictureShape s = host_picture_shape();
    if (s.original()) return;
    angle.f64 = (float)(2 * std::atan(std::tan(angle.f64 / 2) / s.x));
    aspect.f64 = (float)(aspect.f64 * s.y / s.x);
}

PPC_FUNC(sub_82116F20)                          // a camera of the world gets its projection; it keeps both numbers, also for what lies in view
{
    world_drawn = true;
    fit_view(ctx.f1, ctx.f2);
    __imp__sub_82116F20(ctx, base);
}

PPC_FUNC(sub_82121D08)                          // what the shadows must cover. r4: gets nearest, farthest, the camera's angle and the renderer's own shape
{
    const uint32_t shape = ctx.r4.u32 + 12;
    __imp__sub_82121D08(ctx, base);
    PPCRegister angle{}, aspect{};              // the angle is the camera's and fits already
    aspect.f64 = *guest<bef32>(shape);
    fit_view(angle, aspect);
    *guest<bef32>(shape) = (float)aspect.f64;
}

PPC_FUNC(sub_820EE290)                          // makes a projection
{
    if (ctx.lr == 0x8221B0BC) fit_view(ctx.f1, ctx.f2);     // for the status display and menus
    __imp__sub_820EE290(ctx, base);
}

// While the settings menu is open the game pauses, as it does when the console shows a menu of its own.
void overlay_host_pause(int paused) { kernel_notify(9, (uint32_t)paused); }      // XN_SYS_UI
