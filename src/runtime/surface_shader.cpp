#include <kinetra/runtime/detail/surface_shader.h>

#include <kinetra/runtime/surface.h>

namespace kinetra::detail {

static_assert(static_cast<int>(Material::concrete) == 1 && static_cast<int>(Material::asphalt) == 2 &&
              static_cast<int>(Material::metal) == 3 && static_cast<int>(Material::wood) == 4 &&
              static_cast<int>(Material::grass) == 5 && static_cast<int>(Material::sand) == 6);

const char *const surface_shader = R"(precision highp int;
const int concrete = 1, asphalt = 2, metal = 3, wood = 4, grass = 5, sand = 6;
uniform highp sampler2D mural_image;

float chance(ivec3 cell) {
    uvec3 mixed = uvec3(cell) * uvec3(0x9E3779B1u, 0x85EBCA77u, 0xC2B2AE3Du);
    uint bits = mixed.x ^ mixed.y ^ mixed.z;
    bits = (bits ^ (bits >> 15)) * 0x2C1B3C6Du;
    bits = (bits ^ (bits >> 12)) * 0x297A2D39u;
    bits ^= bits >> 15;
    return float(bits >> 8) / 8388607.5 - 1.0;
}

float drawn_share(float pixel) { return 1.0 - smoothstep(0.35, 0.9, pixel); }

float noise(vec3 at, float pixel) {
    float share = drawn_share(pixel);
    if (share <= 0.0)
        return 0.0;
    vec3 low = floor(at), along = at - low;
    ivec3 cell = ivec3(low);
    along = along * along * (3.0 - 2.0 * along);
    vec4 bottom = vec4(chance(cell), chance(cell + ivec3(1, 0, 0)), chance(cell + ivec3(0, 1, 0)),
                       chance(cell + ivec3(1, 1, 0)));
    vec4 top = vec4(chance(cell + ivec3(0, 0, 1)), chance(cell + ivec3(1, 0, 1)),
                    chance(cell + ivec3(0, 1, 1)), chance(cell + ivec3(1, 1, 1)));
    vec4 level = mix(bottom, top, along.z);
    vec2 row = mix(level.xz, level.yw, along.x);
    return share * mix(row.x, row.y, along.y);
}

float wave(float turns, float pixel) {
    return drawn_share(2.0 * pixel) * sin(6.2831853 * fract(turns));
}

float joints(vec3 at, vec3 outward, float pixel) {
    const float apart = 3.0, width = 0.012;
    vec2 off = abs(fract(at.xy / apart) - 0.5) * apart;
    float drawn = max(width, pixel);
    vec2 lines = clamp(1.0 - off / drawn, 0.0, 1.0) * (width / drawn);
    lines *= 1.0 - smoothstep(0.7, 0.95, abs(outward.xy));
    return max(lines.x, lines.y);
}

vec3 pattern(int material, vec3 at, vec3 outward, float pixel, bool fine) {
    const mat3 askew = mat3(0.36, 0.48, -0.8, -0.8, 0.6, 0.0, 0.48, 0.64, 0.6);
    vec3 turned = askew * at;
    if (material == concrete) {
        float tone = 0.16 * noise(turned * 0.7, pixel * 0.7) + 0.12 * noise(turned * 4.0, pixel * 4.0);
        if (fine)
            tone += 0.16 * noise(turned * 45.0, pixel * 45.0) + 0.16 * noise(turned * 190.0, pixel * 190.0);
        return vec3((1.0 + tone) * (1.0 - 0.55 * joints(at, outward, pixel)));
    }
    if (material == asphalt) {
        float tone = 0.16 * noise(turned * 0.5, pixel * 0.5) + 0.1 * noise(turned * 3.0, pixel * 3.0);
        if (fine) {
            float stones = noise(turned * 110.0, pixel * 110.0);
            tone += 1.5 * stones * abs(stones) + 0.35 * noise(turned * 40.0, pixel * 40.0);
        }
        return vec3(max(1.0 + tone, 0.0));
    }
    if (material == metal) {
        float tone = 0.08 * noise(at * vec3(1.5, 30.0, 30.0), pixel * 30.0);
        if (fine)
            tone += 0.16 * noise(at * vec3(5.0, 170.0, 170.0), pixel * 170.0);
        return vec3(1.0 + tone);
    }
    if (material == wood) {
        float bent = noise(at * vec3(1.2, 7.0, 7.0), pixel * 7.0);
        float ring = wave(dot(at.yz, vec2(21.0, 9.0)) + 1.6 * bent, pixel * 50.0);
        float tone = 0.2 * ring + 0.12 * bent;
        if (fine)
            tone += 0.3 * noise(at * vec3(7.0, 130.0, 130.0), pixel * 130.0);
        return 1.0 + tone * vec3(0.8, 1.0, 1.2);
    }
    if (material == grass) {
        float patches = noise(turned * 0.6, pixel * 0.6) + 0.6 * noise(turned * 3.5, pixel * 3.5);
        float tone = 0.12 * noise(turned * 12.0, pixel * 12.0);
        if (fine)
            tone += 0.6 * noise(at * vec3(120.0, 120.0, 25.0), pixel * 120.0) +
                    0.3 * noise(turned * 40.0, pixel * 40.0);
        return max(1.0 + tone + patches * vec3(0.3, 0.12, 0.1), 0.0);
    }
    float bent = noise(turned * 1.7, pixel * 1.7);
    float tone = 0.08 * noise(turned * 0.5, pixel * 0.5) +
                 0.07 * wave(dot(at, vec3(5.0, 2.0, 3.0)) + 1.5 * bent, pixel * 10.0);
    if (fine)
        tone += 0.2 * noise(turned * 130.0, pixel * 130.0) + 0.3 * noise(turned * 420.0, pixel * 420.0);
    return vec3(1.0 + tone);
}

vec4 painted(vec4 on, vec4 part, float depth, vec2 aside, vec2 below) {
    vec2 texels = vec2(textureSize(mural_image, 0));
    float widest = max(length(aside * part.zw * texels), length(below * part.zw * texels));
    float narrowest = min(part.z * texels.x, part.w * texels.y);
    float coarsest = max(floor(log2(max(narrowest, 1.0))) - 1.0, 0.0);
    float level = clamp(log2(max(widest, 1.0)), 0.0, coarsest);
    const float turned_away = 0.2;
    if (depth <= 0.0 || abs(on.z) > depth || on.w < turned_away)
        return vec4(0);
    vec2 pixel = max(abs(aside) + abs(below), vec2(1e-6));
    vec2 inside = clamp((0.5 - abs(on.xy)) / pixel + 0.5, 0.0, 1.0) * min(vec2(1.0), 1.0 / pixel);
    if (inside.x * inside.y <= 0.0)
        return vec4(0);
    const float rounding = 0.001;
    vec2 cells = vec2(textureSize(mural_image, int(ceil(level))));
    vec2 first = ceil(part.xy * cells - rounding) + 0.5;
    vec2 last = floor((part.xy + part.zw) * cells + rounding) - 0.5;
    vec2 middle = (first + last) * 0.5;
    vec2 spot = (part.xy + (on.xy * vec2(1.0, -1.0) + 0.5) * part.zw) * cells;
    spot = clamp(spot, min(first, middle), max(last, middle)) / cells;
    return textureLod(mural_image, spot, level) * inside.x * inside.y;
}

vec3 metal_light(vec3 ray, vec3 outward, vec3 light, float open, float straight, float reached) {
    const float mirrored = 0.55, glint_width = 90.0, glint = 2.5;
    const float grazing = 0.1;
    float sun_seen = reached * smoothstep(0.0, grazing, straight);
    vec3 seen = reflect(ray, outward);
    vec3 around = mix(ground.rgb, sky_toward(seen, sun_seen), smoothstep(-0.2, 0.2, seen.z)) * open;
    vec3 shine = sun.rgb * sun_seen * glint * pow(max(dot(seen, toward_sun.xyz), 0.0), glint_width);
    return mix(light, around, mirrored) + shine;
}
)";

}
