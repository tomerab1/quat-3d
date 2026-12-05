// Layered terrain material: presets and the CPU reference of the blend maths
// (see engine/terrain/material.hpp; mirrored by lib/terrain_material.slang).

#include "engine/terrain/material.hpp"
#include "engine/terrain/texture_set.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <utility>
#include <string>

namespace engine::terrain {

namespace {

// Band edges at or past these are open (no fade on that side).
constexpr float k_open_low_altitude = -99999.0F;
constexpr float k_open_high_altitude = 99999.0F;

// The CC0 grass sets are photographed soil-and-grass (olive-brown on
// average); a meadow seen from afar is the green of its blades, so the
// grass layers are tinted toward it (the grass pass covers the near field).
constexpr glm::vec3 k_meadow_tint{0.45F, 0.88F, 0.27F};
constexpr glm::vec3 k_alpine_tint{0.52F, 0.86F, 0.36F};

[[nodiscard]] float smoothstep(float e0, float e1, float x) {
    const float t = std::clamp((x - e0) / (e1 - e0), 0.0F, 1.0F);
    return t * t * (3.0F - 2.0F * t);
}

// 1 inside [lo, hi], fading over +-soft at each edge; open edges do not fade.
[[nodiscard]] float band(float x, float lo, float hi, float soft, bool open_lo, bool open_hi) {
    const float s = std::max(soft, 1e-3F);
    const float rise = open_lo ? 1.0F : smoothstep(lo - s, lo + s, x);
    const float fall = open_hi ? 1.0F : 1.0F - smoothstep(hi - s, hi + s, x);
    return rise * fall;
}

// Affinity -1..1 toward a condition of strength `s` (0..1): 1 ignores it,
// +1 keeps the layer only where the condition holds, -1 only where it does not.
[[nodiscard]] float affinity(float k, float s) {
    k = std::clamp(k, -1.0F, 1.0F);
    const float target = k >= 0.0F ? s : 1.0F - s;
    return 1.0F + (target - 1.0F) * std::abs(k);
}

[[nodiscard]] std::string canonical(std::string_view name) {
    std::string out;
    out.reserve(name.size());
    for (const char c : name) {
        out.push_back(c == ' ' || c == '-' ? '_'
                                           : static_cast<char>(std::tolower(
                                                 static_cast<unsigned char>(c))));
    }
    return out;
}

[[nodiscard]] MaterialLayer layer(std::string name, std::string set, glm::vec3 tint, float uv_m,
                                  LayerRule rule = {}) {
    MaterialLayer l;
    l.name = std::move(name);
    l.texture_set = std::move(set);
    l.tint = tint;
    l.uv_scale_m = uv_m;
    l.rule = rule;
    return l;
}

[[nodiscard]] LayerRule slope_rule(float lo, float hi, float soft, float noise) {
    LayerRule r;
    r.slope_deg = {lo, hi};
    r.slope_softness_deg = soft;
    r.noise = noise;
    return r;
}

// Gullies and hollows where water runs: bare, wet soil.
[[nodiscard]] LayerRule gully_rule(float max_slope, float strength) {
    LayerRule r = slope_rule(0.0F, max_slope, 5.0F, 0.5F);
    r.flow = 1.0F;
    r.concavity = 0.5F;
    r.noise = 0.8F;
    r.strength = strength;
    return r;
}

// Snow above the snowline, holding on slopes up to `max_slope` there and
// `max_slope + rise` 200 m higher (issue #59's altitude-aware limit).
[[nodiscard]] LayerRule snow_rule(float max_slope, float rise) {
    LayerRule r = slope_rule(0.0F, max_slope, 4.0F, 0.6F);
    r.altitude_m = {0.0F, 100000.0F};
    r.altitude_softness_m = 12.0F;
    r.altitude_ref = AltitudeRef::snowline;
    r.slope_rise_deg = rise;
    r.slope_rise_m = 200.0F;
    return r;
}

// A layer that only the terrain edit paint places (G19.1 channels: r dirt,
// g gravel, b garden soil; docs/terrain-edits.md).
[[nodiscard]] LayerRule painted_rule(LayerPaint channel) {
    LayerRule r = slope_rule(0.0F, 90.0F, 5.0F, 0.0F);
    r.strength = 0.0F;
    r.paint = channel;
    return r;
}

// Gravel: the rock set at pebble scale, lighter (crushed stone, albedo
// about 0.35), and slightly smoother than the bedrock it came from.
[[nodiscard]] MaterialLayer gravel_layer() {
    MaterialLayer l = layer("gravel", "rock", {1.6F, 1.58F, 1.52F}, 0.8F,
                            painted_rule(LayerPaint::g));
    l.roughness = 0.9F;
    return l;
}

// Garden soil: dark, loose loam.
[[nodiscard]] MaterialLayer soil_layer() {
    return layer("soil", "dirt", {0.6F, 0.55F, 0.5F}, 3.0F, painted_rule(LayerPaint::b));
}

[[nodiscard]] TerrainMaterial temperate_meadow() {
    TerrainMaterial m;
    m.preset = "temperate_meadow";
    LayerRule dirt = gully_rule(32.0F, 0.7F);
    dirt.paint = LayerPaint::r;
    m.layers = {
        layer("meadow", "grass", k_meadow_tint, 2.5F),
        layer("dirt", "dirt", {1.0F, 1.0F, 1.0F}, 2.5F, dirt),
        layer("rock", "rock", {1.0F, 1.0F, 1.0F}, 3.0F, slope_rule(33.0F, 90.0F, 5.0F, 0.5F)),
        gravel_layer(),
        soil_layer(),
        layer("snow", "snow", {1.0F, 1.0F, 1.0F}, 3.0F, snow_rule(50.0F, 10.0F)),
    };
    m.layers[2].height_offset = 0.1F; // rock pokes through the grass edge
    return m;
}

[[nodiscard]] TerrainMaterial alpine() {
    TerrainMaterial m;
    m.preset = "alpine";
    m.blend_depth = 0.12F;
    m.triplanar_slope_deg = 34.0F;
    LayerRule dirt = gully_rule(30.0F, 0.85F);
    dirt.paint = LayerPaint::r;
    m.layers = {
        layer("alpine grass", "grass", k_alpine_tint, 2.5F),
        layer("dirt", "dirt", {1.0F, 1.0F, 1.0F}, 2.5F, dirt),
        layer("scree", "rock", {1.0F, 1.0F, 1.0F}, 3.0F, slope_rule(26.0F, 90.0F, 5.0F, 0.6F)),
        layer("cliff", "cliff", {1.0F, 1.0F, 1.0F}, 6.0F, slope_rule(44.0F, 90.0F, 5.0F, 0.4F)),
        gravel_layer(),
        soil_layer(),
        layer("snow", "snow", {1.0F, 1.0F, 1.0F}, 3.0F, snow_rule(54.0F, 8.0F)),
    };
    m.layers[3].height_offset = 0.15F;
    return m;
}

[[nodiscard]] TerrainMaterial desert() {
    TerrainMaterial m;
    m.preset = "desert";
    m.blend_depth = 0.2F;
    m.macro_strength = 0.3F;
    LayerRule hardpan = gully_rule(25.0F, 0.75F);
    hardpan.paint = LayerPaint::r;
    m.layers = {
        layer("sand", "sand", {1.0F, 1.0F, 1.0F}, 2.0F),
        layer("hardpan", "dirt", {1.05F, 0.95F, 0.85F}, 2.5F, hardpan),
        layer("rock", "rock", {1.1F, 0.95F, 0.82F}, 3.0F, slope_rule(24.0F, 90.0F, 5.0F, 0.5F)),
        layer("cliff", "cliff", {1.1F, 0.93F, 0.8F}, 6.0F, slope_rule(42.0F, 90.0F, 5.0F, 0.4F)),
        gravel_layer(),
        soil_layer(),
    };
    return m;
}

[[nodiscard]] TerrainMaterial forest_floor() {
    TerrainMaterial m;
    m.preset = "forest_floor";
    m.macro_strength = 0.3F;
    LayerRule clearing = slope_rule(0.0F, 24.0F, 5.0F, 1.0F);
    clearing.concavity = -0.5F; // grass on the drier crests
    clearing.flow = -0.4F;
    clearing.strength = 0.65F;
    LayerRule dirt = gully_rule(32.0F, 0.85F);
    dirt.paint = LayerPaint::r;
    m.layers = {
        layer("forest floor", "forest_floor", {1.0F, 1.0F, 1.0F}, 2.5F),
        layer("clearing", "grass", k_meadow_tint, 2.5F, clearing),
        layer("dirt", "dirt", {0.85F, 0.85F, 0.85F}, 2.5F, dirt),
        layer("rock", "rock", {1.0F, 1.0F, 1.0F}, 3.0F, slope_rule(36.0F, 90.0F, 5.0F, 0.5F)),
        gravel_layer(),
        soil_layer(),
    };
    return m;
}

} // namespace

std::optional<TerrainMaterial> material_preset(std::string_view name) {
    const std::string key = canonical(name);
    if (key == "temperate_meadow" || key == "meadow") return temperate_meadow();
    if (key == "alpine") return alpine();
    if (key == "desert") return desert();
    if (key == "forest_floor" || key == "forest") return forest_floor();
    return std::nullopt;
}

TerrainMaterial default_terrain_material() { return temperate_meadow(); }

bool is_texture_set(std::string_view name) {
    return !name.empty() && validate_texture_set_name(name).has_value();
}

bool add_material_layer(TerrainMaterial& material, std::string_view texture_set) {
    if (material.layers.size() >= max_material_layers || !is_texture_set(texture_set)) {
        return false;
    }
    MaterialLayer l;
    l.name = std::string(texture_set);
    l.texture_set = std::string(texture_set);
    l.rule = slope_rule(30.0F, 90.0F, 5.0F, 0.4F);
    material.layers.push_back(std::move(l));
    return true;
}

bool remove_material_layer(TerrainMaterial& material, std::size_t index) {
    if (index >= material.layers.size() || material.layers.size() <= 1) return false;
    material.layers.erase(material.layers.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

bool move_material_layer(TerrainMaterial& material, std::size_t index, int step) {
    if (index >= material.layers.size() || (step != 1 && step != -1)) return false;
    if (step < 0 && index == 0) return false;
    const std::size_t to = step > 0 ? index + 1 : index - 1;
    if (to >= material.layers.size()) return false;
    std::swap(material.layers[index], material.layers[to]);
    return true;
}

float rule_coverage(const LayerRule& rule, const SurfacePoint& p) {
    const float jitter = (p.noise * 2.0F - 1.0F) * std::clamp(rule.noise, 0.0F, 1.0F);
    const float slope = p.slope_deg + jitter * 2.0F * rule.slope_softness_deg;
    const float height_ref = rule.altitude_ref == AltitudeRef::snowline ? p.snowline_m : 0.0F;
    const float altitude =
        p.height_m - height_ref + jitter * 2.0F * rule.altitude_softness_m;

    // Altitude-aware upper slope limit (see LayerRule::slope_rise_deg).
    float slope_hi = rule.slope_deg.y;
    if (rule.slope_rise_deg > 0.0F && rule.altitude_m.x > k_open_low_altitude) {
        const float above = (altitude - rule.altitude_m.x) / std::max(rule.slope_rise_m, 1.0F);
        slope_hi += rule.slope_rise_deg * std::clamp(above, 0.0F, 1.0F);
    }
    float c = band(slope, rule.slope_deg.x, slope_hi, rule.slope_softness_deg,
                   rule.slope_deg.x <= 0.0F, slope_hi >= 90.0F);
    c *= band(altitude, rule.altitude_m.x, rule.altitude_m.y, rule.altitude_softness_m,
              rule.altitude_m.x <= k_open_low_altitude, rule.altitude_m.y >= k_open_high_altitude);
    // Concavity: strength of the hollow (k > 0) or of the crest (k < 0).
    const float shape =
        smoothstep(0.0F, 0.5F, rule.concavity >= 0.0F ? p.concavity : -p.concavity);
    c *= affinity(std::abs(rule.concavity), shape);
    c *= affinity(rule.flow, smoothstep(0.35F, 0.75F, p.flow));
    return std::clamp(c * std::clamp(rule.strength, 0.0F, 1.0F), 0.0F, 1.0F);
}

LayerWeights layer_weights(const TerrainMaterial& material, const SurfacePoint& p) {
    LayerWeights w{};
    const std::size_t n = std::min(material.layers.size(), max_material_layers);
    if (n == 0) return w;
    // Composite top down: each layer takes its coverage of what is left.
    float remaining = 1.0F;
    for (std::size_t i = n; i-- > 1;) {
        const float c = rule_coverage(material.layers[i].rule, p);
        w[i] = c * remaining;
        remaining -= w[i];
    }
    w[0] = remaining;

    // Painted weights replace the stack up to the topmost painted layer; the
    // layers above it (snow) still cover painted ground.
    LayerWeights painted{};
    float paint_sum = 0.0F;
    std::size_t end = 0; // one past the topmost painted layer
    for (std::size_t i = 0; i < n; ++i) {
        switch (material.layers[i].rule.paint) {
            case LayerPaint::r: painted[i] = p.paint.r; break;
            case LayerPaint::g: painted[i] = p.paint.g; break;
            case LayerPaint::b: painted[i] = p.paint.b; break;
            case LayerPaint::none: continue;
        }
        painted[i] = std::clamp(painted[i], 0.0F, 1.0F);
        paint_sum += painted[i];
        end = i + 1;
    }
    float below = 0.0F;
    for (std::size_t i = 0; i < end; ++i) below += w[i];
    if (paint_sum > 0.0F) {
        const float cover = std::min(paint_sum, 1.0F);
        const float norm = below / std::max(paint_sum, 1.0F);
        for (std::size_t i = 0; i < end; ++i) w[i] = w[i] * (1.0F - cover) + painted[i] * norm;
    }
    cap_layer_weights(w, std::clamp<std::size_t>(material.sampled_layers, 1, max_sampled_layers));
    return w;
}

void cap_layer_weights(LayerWeights& w, std::size_t keep) {
    bool dropped = false;
    for (;;) {
        std::size_t count = 0;
        std::size_t weakest = w.size();
        for (std::size_t i = 0; i < w.size(); ++i) {
            if (w[i] <= 0.0F) continue;
            ++count;
            if (weakest == w.size() || w[i] < w[weakest]) weakest = i;
        }
        if (count <= keep) break;
        w[weakest] = 0.0F;
        dropped = true;
    }
    if (!dropped) return;
    float sum = 0.0F;
    for (const float v : w) sum += v;
    if (sum > 0.0F) {
        for (float& v : w) v /= sum;
    }
}

LayerWeights height_blend(const LayerWeights& weights, std::span<const float> heights,
                          float depth) {
    const float d = std::max(depth, 1e-3F);
    float top = -1e30F;
    for (std::size_t i = 0; i < weights.size() && i < heights.size(); ++i) {
        if (weights[i] > 0.0F) top = std::max(top, heights[i] + weights[i]);
    }
    LayerWeights out{};
    float sum = 0.0F;
    for (std::size_t i = 0; i < weights.size() && i < heights.size(); ++i) {
        if (weights[i] <= 0.0F) continue;
        out[i] = std::max(heights[i] + weights[i] - (top - d), 0.0F);
        sum += out[i];
    }
    if (sum > 0.0F) {
        for (float& v : out) v /= sum;
    }
    return out;
}

} // namespace engine::terrain
