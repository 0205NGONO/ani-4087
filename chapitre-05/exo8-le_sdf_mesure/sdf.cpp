#include "NKFont/Embedded/NkFontEmbedded.h"
#include "NKFont/NkFont.h"
#include "NKImage/Core/NkImage.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <string>

using namespace nkentseu;

float smoothstep(float a, float b, float x) {
    const float t = std::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

namespace {

float LireBilineaire(const uint8* pixels, int32 width, int32 height,
                     float u, float v) {
    const float x = u * width - 0.5f;
    const float y = v * height - 0.5f;
    const int32 x0 = std::clamp(static_cast<int32>(std::floor(x)), 0, width - 1);
    const int32 y0 = std::clamp(static_cast<int32>(std::floor(y)), 0, height - 1);
    const int32 x1 = std::min(x0 + 1, width - 1);
    const int32 y1 = std::min(y0 + 1, height - 1);
    const float tx = std::clamp(x - std::floor(x), 0.f, 1.f);
    const float ty = std::clamp(y - std::floor(y), 0.f, 1.f);
    const float p00 = pixels[y0 * width + x0];
    const float p10 = pixels[y0 * width + x1];
    const float p01 = pixels[y1 * width + x0];
    const float p11 = pixels[y1 * width + x1];
    const float top = p00 + (p10 - p00) * tx;
    const float bottom = p01 + (p11 - p01) * tx;
    return top + (bottom - top) * ty;
}

bool ConstruireAtlas(float size, bool sdf, NkFontAtlas& atlas,
                     NkFont*& font, int32& width, int32& height) {
    atlas.sdfMode = sdf;
    atlas.sdfSpread = 6;
    font = NkFontEmbedded::AddToAtlas(
        atlas, NkEmbeddedFontId::Inter, size);
    if (font == nullptr || !atlas.Build())
        return false;
    uint8* pixels = nullptr;
    atlas.GetTexDataAsAlpha8(&pixels, &width, &height);
    return pixels != nullptr && width > 0 && height > 0;
}

bool GenererPanneau(NkFontAtlas& atlas, NkFont& font, bool sdf,
                    const char* path) {
    uint8* pixels = nullptr;
    int32 atlasWidth = 0, atlasHeight = 0;
    atlas.GetTexDataAsAlpha8(&pixels, &atlasWidth, &atlasHeight);
    if (pixels == nullptr || atlasWidth <= 0 || atlasHeight <= 0)
        return false;

    constexpr int scale = 8;
    constexpr float smoothing = 0.01f;
    const std::string text = "Sortie";
    float advances = 0.f;
    for (unsigned char character : text) {
        const NkFontGlyph* glyph = font.FindGlyph(character);
        if (glyph == nullptr)
            return false;
        advances += glyph->advanceX;
    }

    const int32 width = std::max(1, static_cast<int32>(std::ceil(advances * scale)));
    const int32 height = std::max(
        1, static_cast<int32>(std::ceil((font.ascent - font.descent) * scale)));
    NkImage image = NkImage::Create(
        static_cast<uint32>(width), static_cast<uint32>(height),
        static_cast<int32>(4), static_cast<uint32>(0));
    if (!image.IsValid())
        return false;

    float cursor = 0.f;
    const float baseline = font.ascent * scale;
    for (unsigned char character : text) {
        const NkFontGlyph* glyph = font.FindGlyph(character);
        if (glyph == nullptr)
            return false;
        if (glyph->visible) {
            const int32 x0 = static_cast<int32>(
                std::floor((cursor + glyph->x0) * scale));
            const int32 x1 = static_cast<int32>(
                std::ceil((cursor + glyph->x1) * scale));
            const int32 y0 = static_cast<int32>(
                std::floor((baseline + glyph->y0 * scale)));
            const int32 y1 = static_cast<int32>(
                std::ceil((baseline + glyph->y1 * scale)));
            for (int32 y = y0; y < y1; ++y) {
                for (int32 x = x0; x < x1; ++x) {
                    const float fx = (x + 0.5f - (cursor + glyph->x0) * scale) /
                                     ((glyph->x1 - glyph->x0) * scale);
                    const float fy = (y + 0.5f - (baseline + glyph->y0 * scale)) /
                                     ((glyph->y1 - glyph->y0) * scale);
                    const float u = glyph->u0 + fx * (glyph->u1 - glyph->u0);
                    const float v = glyph->v0 + fy * (glyph->v1 - glyph->v0);
                    const float value =
                        LireBilineaire(pixels, atlasWidth, atlasHeight, u, v) / 255.f;
                    const float alpha = sdf
                        ? smoothstep(0.5f - smoothing, 0.5f + smoothing, value)
                        : value;
                    const uint8 coverage = static_cast<uint8>(
                        std::lround(std::clamp(alpha, 0.f, 1.f) * 255.f));
                    image.SetPixel(x, y,
                                   math::NkColor(255, 255, 255, coverage));
                }
            }
        }
        cursor += glyph->advanceX;
    }
    return image.SavePNG(path);
}

}

bool GenererPanneauxSdf() {
    NkFontAtlas regular32, sdf32, regular128;
    NkFont *fontRegular32 = nullptr, *fontSdf32 = nullptr, *fontRegular128 = nullptr;
    int32 rw = 0, rh = 0, sw = 0, sh = 0, bigW = 0, bigH = 0;
    if (!ConstruireAtlas(32.f, false, regular32, fontRegular32, rw, rh) ||
        !ConstruireAtlas(32.f, true, sdf32, fontSdf32, sw, sh) ||
        !ConstruireAtlas(128.f, false, regular128, fontRegular128, bigW, bigH))
        return false;

    std::ofstream report("atlas.txt");
    if (!report)
        return false;
    report << "ordinaire 32 : " << rw << " x " << rh << '\n'
           << "sdf 32 : " << sw << " x " << sh << '\n'
           << "ordinaire 128 : " << bigW << " x " << bigH << '\n';
    return GenererPanneau(regular32, *fontRegular32, false, "ordinaire.png") &&
           GenererPanneau(sdf32, *fontSdf32, true, "sdf.png");
}
