// The cooked terrain layer texture sets are calibrated albedo (issue #156):
// the manifest's targets are physically plausible, and each cooked set that
// declares a target meets it. The sets are fetched (scripts/fetch-polyhaven.py
// assets/terrain/layers.json), not committed: without them the cooked-set
// check skips, unless QUAT_REQUIRE_TERRAIN_SETS=1 (CI, after its fetch step).

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include "engine/asset/ktx2_texture.hpp"
#include "engine/cook/terrain_layer.hpp"

namespace {

namespace fs = std::filesystem;
using json = nlohmann::json;

const fs::path k_root = QUAT_PROJECT_ROOT;

json manifest() {
    std::ifstream in(k_root / "assets/terrain/layers.json");
    json j = json::parse(in, nullptr, false);
    EXPECT_FALSE(j.is_discarded()) << "assets/terrain/layers.json";
    return j;
}

// The terrain_layer spec of the asset cooked into `set`.
json spec_of(const json& m, std::string_view set) {
    for (const json& a : m["assets"]) {
        // Compared as std::string: json == string_view is ambiguous on MSVC.
        if (a.contains("terrain_layer") && a["terrain_layer"]["set"] == std::string(set)) {
            return a["terrain_layer"];
        }
    }
    ADD_FAILURE() << "no terrain_layer set " << set;
    return json::object();
}

bool require_sets() {
    const char* v = std::getenv("QUAT_REQUIRE_TERRAIN_SETS");
    return v != nullptr && std::string_view(v) == "1";
}

} // namespace

// Measured reflectance (DONTNOD PBR chart, Lagarde 2014, and the albedo
// tables it collects): fresh snow 0.80-0.90; weathered rock darker than
// fresh granite (0.30-0.35), neutral grey rather than tinted by the light
// the scan was shot in.
TEST(TerrainLayerSets, ManifestTargetsArePlausible) {
    const json m = manifest();
    for (const char* rock : {"rock", "cliff"}) {
        const json s = spec_of(m, rock);
        ASSERT_TRUE(s.contains("albedo_luminance")) << rock;
        EXPECT_GE(s["albedo_luminance"].get<double>(), 0.15) << rock;
        EXPECT_LE(s["albedo_luminance"].get<double>(), 0.25) << rock;
        ASSERT_TRUE(s.contains("max_saturation")) << rock;
        EXPECT_LE(s["max_saturation"].get<double>(), 0.2) << rock;
    }
    const json snow = spec_of(m, "snow");
    ASSERT_TRUE(snow.contains("albedo_luminance"));
    EXPECT_GE(snow["albedo_luminance"].get<double>(), 0.75);
    EXPECT_LE(snow["albedo_luminance"].get<double>(), 0.9);
}

// The soft sets (#192), against the same chart: green grass 0.25, bare soil
// 0.17, desert sand 0.40; leaf litter has no chart value and is darker than
// the grass it lies under. Each caps the photograph's colour cast too: the
// untouched sets average a saturation of 0.57-0.67, a cast the meadow tint
// then amplified into yellow-olive.
TEST(TerrainLayerSets, SoftSetsAreCalibratedToTheChart) {
    const json m = manifest();
    const auto luminance = [&](const char* set) {
        const json s = spec_of(m, set);
        EXPECT_TRUE(s.contains("albedo_luminance")) << set;
        EXPECT_TRUE(s.contains("max_saturation")) << set;
        if (s.contains("max_saturation")) EXPECT_LE(s["max_saturation"].get<double>(), 0.5) << set;
        return s.contains("albedo_luminance") ? s["albedo_luminance"].get<double>() : 0.0;
    };
    EXPECT_NEAR(luminance("grass"), 0.25, 0.03);
    EXPECT_NEAR(luminance("dirt"), 0.17, 0.03);
    EXPECT_NEAR(luminance("sand"), 0.40, 0.03);
    const double litter = luminance("forest_floor");
    EXPECT_GT(litter, 0.0);
    EXPECT_LT(litter, luminance("grass")) << "leaf litter is darker than green grass";
}

TEST(TerrainLayerSets, CookedSetsMeetTheirCalibration) {
    const json m = manifest();
    int checked = 0;
    for (const json& a : m["assets"]) {
        if (!a.contains("terrain_layer") || !a["terrain_layer"].contains("albedo_luminance")) continue;
        const json& spec = a["terrain_layer"];
        const std::string set = spec["set"].get<std::string>();
        const fs::path file = k_root / "assets/terrain/sets" / set / "albedo.ktx2";
        if (!fs::exists(file)) {
            if (require_sets()) ADD_FAILURE() << "missing cooked set " << file;
            continue;
        }
        engine::asset::Ktx2DecodeOptions o; // no BC / ASTC caps: RGBA8
        o.role = engine::asset::TextureRole::color;
        o.color_space = engine::asset::TextureColorSpace::srgb;
        auto tex = engine::asset::load_ktx2_file(file, o);
        ASSERT_TRUE(tex.has_value()) << set << ": " << tex.error().message;
        ASSERT_FALSE(tex->levels.empty()) << set;
        const std::span<const std::byte> top(tex->pixels.data() + tex->levels[0].offset,
                                             static_cast<std::size_t>(tex->width) * tex->height * 4);
        const auto stats = engine::cook::albedo_stats(top);
        EXPECT_NEAR(stats.luminance, spec["albedo_luminance"].get<float>(), 0.02F) << set;
        if (spec.contains("max_saturation")) {
            EXPECT_LE(stats.saturation, spec["max_saturation"].get<float>() + 0.02F) << set;
        }
        if (set == "rock" || set == "cliff") {
            EXPECT_GE(stats.luminance, 0.15F) << set;
            EXPECT_LE(stats.luminance, 0.25F) << set;
        }
        ++checked;
    }
    if (checked == 0 && !require_sets()) {
        GTEST_SKIP() << "terrain sets not fetched (scripts/fetch-polyhaven.py assets/terrain/layers.json)";
    }
}
