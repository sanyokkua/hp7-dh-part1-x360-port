// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// What this game draws with, read from the player's own files for gpu/prepare.h: the effects of all levels (levels.h) and the shaders
// inside the program. The disc has some 400 different pairs. No file names the states of a pass: they follow from its technique and from what
// was drawn in play (docs/PORTING-hp7dh1.md, section 4). Colours are written with alpha, but for blended normals.
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <thread>
#include <tuple>

#include "gpu/prepare.h"
#include "levels.h"
#include "x360.h"

namespace
{
constexpr uint32_t OPAQUE = 0x00010001, OVER = 0x07060706, ADDED = 0x01060106, SUM = 0x01010101;
constexpr uint32_t FILM = 0x06010601, FILM_OVER = 0x07000601, OVER_KEEP = 0x07000706, SCREEN = 0x07080708;
constexpr uint32_t SUM_KEEP = 0x07000101, SCREEN_KEEP = 0x07000708;       // names of ours; KEEP: what the target has as alpha stays
constexpr uint32_t PROGRAM = 0x82000000, CLEAR_VERTEX = 0x8202AEB0, CLEAR_PIXEL = 0x8202AE88;      // Direct3D's own, inside the program
constexpr uint8_t BYTES = 1;                                    // DrawStates::formats: every colour target has 8 bits a channel

constexpr uint8_t DEPTH = 2, ANY_DEPTH = 1 | 2;                 // DrawStates::depth
struct Use { gpu::DrawStates states; std::vector<uint32_t> blends; };
Use use(uint8_t depth, bool alpha_test, std::vector<uint32_t> blends, bool depth_only = false)
{
    return {{.depth = depth, .masks = 2, .formats = BYTES, .alpha_test = alpha_test, .depth_only = depth_only}, std::move(blends)};
}
Use use(const std::string &technique)
{
    if (technique.find("Depth") != std::string::npos)           // shadow maps and the first pass for depth
    {
        Use depth = use(DEPTH, true, {OPAQUE}, true);
        depth.states.masks = 0;
        return depth;
    }
    if (technique.starts_with("LP_"))                           // normals and gloss; decals lie over them and leave the gloss as it is
    {
        Use normals = use(DEPTH, false, {OPAQUE, OVER});
        if (technique.ends_with("Blend")) normals.states.masks = 1 | 2;
        return normals;
    }
    if (technique.starts_with("Additive")) return use(ANY_DEPTH, true, {ADDED, OVER, OVER_KEEP});       // particles, also into a smaller picture
    if (technique.ends_with("Blend")) return use(DEPTH, true, {OVER, OVER_KEEP});
    return use(DEPTH, true, {OPAQUE, OVER});
}

// The program's 62 shaders stand in one table; each pass of the picture loads its own from it. QUAD, the whole screen, belongs to seven passes and
// to those that load a pixel shader only, so it is prepared with all.
constexpr uint32_t PROGRAM_SHADERS = 0x823C8950, PROGRAM_SHADER_COUNT = 62, QUAD = 0x820082A8;
struct Pictures { std::vector<uint32_t> vertices, pixels; Use how; };
Use without_alpha_too(Use how) { return how.states.masks = 1 | 2, how; }
// A flare (820C84C0) first draws a point with 820083C0 alone, to see whether its light is hidden, then the light itself with QUAD.
Use point()
{
    Use how = use(DEPTH, false, {}, true);
    how.states.masks = 0, how.states.points = true;
    return how;
}
const std::vector<Pictures> pictures = {
    {{0x820084B0, 0x82008140, 0x82007FF8, 0x820085F8}, {0x82007970, 0x820076B8, 0x82007758, 0x82007840, 0x82008740, 0x82007B08},
     use(DEPTH, true, {OPAQUE, OVER, ADDED})},                                                              // 820DDA28, menus and text
    {{0x820084B0, 0x820085F8}, {0x82007B08}, without_alpha_too(use(DEPTH, false, {OPAQUE}))},               // Forest of Dean, the locket's visions
    {{0x82007E28}, {0x820072F0, 0x820075C0, 0x82007188}, use(ANY_DEPTH, true, {OPAQUE, FILM, FILM_OVER})},     // 820E5DF0
    {{0x82001A30, 0x82001BC0}, {0x82001DE0, 0x82002190, 0x820025A0, 0x82002A00, 0x820037F8, 0x82001D08}, use(DEPTH, false, {SUM, OPAQUE}, true)},     // 820E7628, lights: first their shape alone
    {{0x82005CA8}, {0x82005B78}, use(DEPTH, true, {OVER})},                                                 // 82218220
};
// With QUAD: most replace the picture. These two leave marks in the depth surface; 82005A60 lies over the picture.
Use use_of_quad(uint32_t pixel)
{
    if (pixel == 0x82005E18 || pixel == 0x820076B8) return use(ANY_DEPTH, true, {OPAQUE}, true);
    if (pixel == 0x82005A60 || pixel == 0x82008990) return use(ANY_DEPTH, false, {SCREEN, SUM, SCREEN_KEEP, SUM_KEEP});
    return use(ANY_DEPTH, false, {OPAQUE});
}
}   // namespace

bool gpu::port_draw_recipe(const std::string &game_dir, const std::string &image_dir, DrawRecipe &recipe, std::string &error)
{
    namespace fs = std::filesystem;
    std::vector<std::string> files;
    std::error_code failed;
    for (fs::directory_iterator at(game_dir, failed), end; !failed && at != end; at.increment(failed))
        if (at->path().extension() == ".gz") files.push_back(at->path());
    std::sort(files.begin(), files.end());
    if (failed || files.empty()) return error = "the game's levels cannot be read", false;

    // A level is up to 250 MB unpacked: few at a time. The order of the pairs must not depend on which is read first.
    std::vector<std::vector<LevelPass>> found(files.size());
    std::atomic<size_t> next{0};
    std::atomic<bool> damaged{false};
    std::vector<std::thread> workers;
    for (int i = 0; i < 4; i++)
        workers.emplace_back([&] {
            for (size_t f; !damaged && (f = next++) < files.size();)
                if (!read_level_passes(unpack_level(files[f]), found[f]))
                {
                    x360_log("game", "%s is damaged", files[f].c_str());
                    damaged = true;
                }
        });
    for (std::thread &t : workers) t.join();
    if (damaged) return error = "a level file of the game is damaged", false;

    using Code = std::vector<uint32_t>;
    std::map<std::tuple<Code, Code, int>, size_t> known;         // vertex, pixel, generated: what a pipeline is known by
    std::map<Code, Code> opened;
    const auto open = [&](const DiscShader &vertex) -> const Code & {
        const auto [at, fresh] = opened.try_emplace(vertex.code);
        if (fresh) recipe.originals.push_back(vertex), at->second = vertex.inputs.empty() ? normal_form(vertex.code) : open_form(vertex);
        if (fresh && at->second.empty()) x360_log("game", "a vertex shader without an open form: compiled when it comes");
        return at->second;
    };
    const uint8_t samples = uint8_t(1 | gpu_options.least_samples);     // the game has one a pixel, the Anti-Aliasing row more
    const auto add = [&](const DiscShader &vertex, const DiscShader &pixel, const Use &how) {
        const DiscShader drawn = pixel.code.empty() ? vertex : linked(vertex, pixel);
        if (drawn.code.empty()) return false;                   // the pixel shader reads what this one does not give
        const Code &code = open(drawn);
        if (code.empty()) return false;
        const auto [at, fresh] = known.try_emplace({code, pixel.code, pixel.generated}, recipe.pairs.size());
        if (fresh)
        {
            recipe.pairs.push_back({code, pixel.code});
            recipe.pairs.back().generated = pixel.generated, recipe.pairs.back().states = how.states;
            recipe.pairs.back().states.samples = samples;
        }
        DrawPair &pair = recipe.pairs[at->second];              // one pair may serve several techniques
        pair.states.masks |= how.states.masks, pair.states.depth |= how.states.depth, pair.states.alpha_test |= how.states.alpha_test, pair.states.depth_only |= how.states.depth_only || pixel.code.empty();
        pair.states.points |= how.states.points;
        for (const uint32_t blend : how.blends)
            if (std::find(pair.blends.begin(), pair.blends.end(), blend) == pair.blends.end()) pair.blends.push_back(blend);
        return true;
    };
    size_t passes = 0, unfit = 0;
    for (size_t f = 0; f < files.size(); f++)
    {
        const bool menus = fs::path(files[f]).filename().string().starts_with("frontend");      // the clouds behind the title: also without a depth surface
        for (const LevelPass &p : found[f])
        {
            if (++passes; p.technique == "HAL9000") continue;
            Use how = use(p.technique);
            if (menus) how.states.depth = ANY_DEPTH;
            unfit += !add(p.vertex, p.pixel, how);
        }
    }
    if (unfit) x360_log("game", "%zu passes of the levels cannot be prepared: compiled when they come", unfit);

    std::ifstream program(image_dir + "/image.bin", std::ios::binary);
    const std::vector<uint8_t> image{std::istreambuf_iterator<char>(program), {}};
    if (image.size() < PROGRAM_SHADERS - PROGRAM + PROGRAM_SHADER_COUNT * 4) return error = "the unpacked program cannot be read", false;
    const auto word = [&](uint32_t address) {
        uint32_t w;
        std::memcpy(&w, &image[address - PROGRAM], 4);
        return __builtin_bswap32(w);
    };
    const auto shader = [&](uint32_t address) {
        DiscShader s;
        if (address < PROGRAM || address - PROGRAM >= image.size() || !read_container(&image[address - PROGRAM], image.size() - (address - PROGRAM), s)) s.code.clear();
        return s;
    };
    size_t pictures_added = 0;
    const DiscShader quad = shader(QUAD);
    for (uint32_t i = 0; i < PROGRAM_SHADER_COUNT; i++)
    {
        const uint32_t address = word(PROGRAM_SHADERS + i * 4);
        const DiscShader s = shader(address);
        if (s.code.empty() || quad.code.empty()) return error = "the unpacked program is another one", false;
        pictures_added += s.pixel ? add(quad, s, use_of_quad(address)) : add(s, {}, point());
    }
    for (const Pictures &p : pictures)
        for (const uint32_t vertex : p.vertices)
            for (const uint32_t pixel : p.pixels) pictures_added += add(shader(vertex), shader(pixel), p.how);

    const auto code = [&](uint32_t address, size_t dwords) {
        Code words(dwords);
        for (size_t i = 0; i < dwords; i++) words[i] = word(address + (uint32_t)i * 4);
        return without_rest(words);
    };
    recipe.pairs.push_back({.vertex = without_rest(normal_form(code(CLEAR_VERTEX, 27))), .pixel = code(CLEAR_PIXEL, 9), .rectangle = true, .states = {.samples = uint8_t(samples | 4), .formats = BYTES, .alpha_test = false}});

    recipe.blends = {OPAQUE};
    x360_log("game", "%zu level files, %zu passes, %zu pairs of the program, %zu vertex shaders, %zu pairs of shaders", files.size(), passes, pictures_added, recipe.originals.size(), recipe.pairs.size());
    return true;
}
