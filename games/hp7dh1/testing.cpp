// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// Switches for tests, never a player's setting: each is an environment variable, and without them this file does nothing.
//   HP7DH1_TEST_CLOCK=1            logs every 5 s how far the game's clock and its steps went against the real time
//   HP7DH1_TEST_FINISH="90,150"    ends the running mission at these seconds of play, as the developers' ForceMissionComplete does
//   HP7DH1_TEST_GOD=1              the developers' DeGodMode: the player cannot die
// Seconds of play leave out every picture that took longer than a second: loading, or a program paused from outside.
#include "ppc_recomp_shared.h"
#include "x360.h"

#include <cstdlib>
#include <cstring>
#include <string>
#include <time.h>

PPC_FUNC_IMPL(__imp__sub_821504A8);
PPC_FUNC_IMPL(__imp__sub_8219B308);
PPC_EXTERN_FUNC(sub_82225780);

static bool on(const char *name) { const char *v = getenv(name); return v && !strcmp(v, "1"); }
static const bool test_clock = on("HP7DH1_TEST_CLOCK"), test_god = on("HP7DH1_TEST_GOD");
static std::string finish_at = getenv("HP7DH1_TEST_FINISH") ? getenv("HP7DH1_TEST_FINISH") : "";
static uint32_t player_switches;                // the object with the player's developer variables

PPC_FUNC(sub_8219B308)                          // registers the player's developer variables. r3: their object
{
    player_switches = ctx.r3.u32;
    __imp__sub_8219B308(ctx, base);
}

PPC_FUNC(sub_821504A8)                          // a clock goes on, once a picture. r3: the clock (+48 total ms, +72 seconds of this step)
{
    constexpr uint32_t GAME_CLOCK = 0x824A9A60, MISSIONS = 0x823E1180, GOD = 0x30;
    constexpr uint64_t SECOND = 1000000000;
    const uint32_t clock = ctx.r3.u32;
    __imp__sub_821504A8(ctx, base);
    if (clock != GAME_CLOCK || (!test_clock && !test_god && finish_at.empty())) return;

    static uint64_t last, played, said, total, pictures;
    static double steps;
    const uint64_t now = clock_gettime_nsec_np(CLOCK_UPTIME_RAW), passed = last ? now - last : 0;
    last = now;
    if (!said || passed > SECOND) said = now, total = PPC_LOAD_U64(clock + 48), steps = 0, pictures = 0;
    else
    {
        PPCRegister step;
        step.u32 = PPC_LOAD_U32(clock + 72);
        played += passed, steps += step.f32, pictures++;
    }
    if (test_clock && now - said >= 5 * SECOND)
    {
        const double real = double(now - said) / SECOND;
        x360_log("clock", "%6.1f s of play: total %+.2f %%, steps %+.2f %%, %.1f pictures a second", double(played) / SECOND,
                 (double(PPC_LOAD_U64(clock + 48) - total) / 1000 / real - 1) * 100, (steps / real - 1) * 100, double(pictures) / real);
        said = now, total = PPC_LOAD_U64(clock + 48), steps = 0, pictures = 0;
    }
    if (test_god && player_switches) PPC_STORE_U8(player_switches + GOD, 1);
    if (finish_at.empty() || double(played) / SECOND < atof(finish_at.c_str())) return;
    const size_t comma = finish_at.find(',');
    finish_at = comma == std::string::npos ? "" : finish_at.substr(comma + 1);
    if (const uint32_t missions = PPC_LOAD_U32(MISSIONS))
    {
        x360_log("test", "the running mission is ended");
        PPCContext call = ctx;
        call.r3.u64 = missions;
        sub_82225780(call, base);
    }
}
