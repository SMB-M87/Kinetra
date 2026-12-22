#include <kinetra/runtime/detail/shadow_map.h>

#include <glad/glad.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

namespace kinetra::detail {
namespace {
constexpr int empty_border = 1, spare_border = 3;

Vec4 row(Vec3 direction, float middle, float half) {
    return {direction.x / half, direction.y / half, direction.z / half, -middle / half};
}
}

CastersFromSun::CastersFromSun(Vec3 toward_sun) : toward_sun_(normalized(toward_sun)) {
    constexpr float nearly_overhead = 0.99f;
    const Vec3 aside = toward_sun_.z < nearly_overhead ? Vec3{0, 0, 1} : Vec3{0, 1, 0};
    across_ = normalized(cross(aside, toward_sun_));
    above_ = cross(toward_sun_, across_);
}

void CastersFromSun::add(Vec3 center, float radius) {
    const Vec3 middle{dot(center, across_), dot(center, above_), dot(center, toward_sun_)};
    const Vec3 around{radius, radius, radius};
    const Vec3 low = middle - around, high = middle + around;
    low_ = empty_ ? low : Vec3{std::min(low_.x, low.x), std::min(low_.y, low.y), std::min(low_.z, low.z)};
    high_ =
        empty_ ? high : Vec3{std::max(high_.x, high.x), std::max(high_.y, high.y), std::max(high_.z, high.z)};
    empty_ = false;
}

float CastersFromSun::side() const {
    constexpr float smallest = 0.01f;
    return std::max({high_.x - low_.x, high_.y - low_.y, smallest});
}

ShadowView CastersFromSun::view(int pixels) const {
    return view(pixels, side());
}

ShadowView CastersFromSun::steady_view(int pixels) const {
    return view(pixels, std::exp2(std::ceil(std::log2(side()))));
}

ShadowView CastersFromSun::view(int pixels, float side) const {
    const float texel = side / static_cast<float>(std::max(pixels - 2 * spare_border, 1));
    const float half = texel * static_cast<float>(pixels) / 2;
    const auto middle = [&](float low, float high) { return std::round((low + high) / 2 / texel) * texel; };
    constexpr float slack_texels = 4, slack_share = 0.01f;
    const float deep = high_.z - low_.z;
    const float half_deep = deep / 2 + texel * slack_texels + deep * slack_share;
    return ShadowView{Mat4::from_rows(row(across_, middle(low_.x, high_.x), half),
                                      row(above_, middle(low_.y, high_.y), half),
                                      row(toward_sun_, (low_.z + high_.z) / 2, -half_deep), {0, 0, 0, 1}),
                      texel};
}

ShadowMap::ShadowMap(int pixels) : pixels_(pixels) {
    while (glGetError() != GL_NO_ERROR) {
    }
    glGenTextures(1, &texture_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT16, pixels, pixels, 0, GL_DEPTH_COMPONENT,
                 GL_UNSIGNED_SHORT, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);
    glGenFramebuffers(1, &framebuffer_);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, texture_, 0);
    constexpr GLenum no_color = GL_NONE;
    glDrawBuffers(1, &no_color);
    glReadBuffer(GL_NONE);
    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    const GLenum error = glGetError();
    if (error == GL_NO_ERROR && status == GL_FRAMEBUFFER_COMPLETE)
        return;
    free();
    while (glGetError() != GL_NO_ERROR) {
    }
    throw std::runtime_error(error != GL_NO_ERROR ? "OpenGL error " + std::to_string(error)
                                                  : "Framebuffer status " + std::to_string(status));
}

ShadowMap::~ShadowMap() {
    free();
}

void ShadowMap::free() {
    glDeleteFramebuffers(1, &framebuffer_);
    glDeleteTextures(1, &texture_);
}

void ShadowMap::open(const ShadowView &view) {
    view_ = view;
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, pixels_, pixels_);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST);
    glScissor(empty_border, empty_border, pixels_ - 2 * empty_border, pixels_ - 2 * empty_border);
}

}
