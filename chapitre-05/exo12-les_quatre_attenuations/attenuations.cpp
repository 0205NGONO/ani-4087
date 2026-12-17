#include "NKAudio/NkAudio.h"
#include "NKFont/Embedded/NkFontEmbedded.h"
#include "NKFont/NkFont.h"
#include "NKImage/Core/NkImage.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>

using namespace nkentseu;
using namespace nkentseu::audio;

namespace {

bool RendreRms(AudioEngine& engine, const AudioSample& sample,
               AttenuationModel model, float distance, float rolloff,
               double& result) {
    VoiceParams params;
    params.looping = true;
    params.source3d.positional = true;
    params.source3d.position[0] = 0.f;
    params.source3d.position[1] = 0.f;
    params.source3d.position[2] = -distance;
    params.source3d.minDistance = 1.f;
    params.source3d.maxDistance = 100.f;
    params.source3d.rolloffFactor = rolloff;
    params.source3d.attenuationModel = model;
    const AudioHandle voice = engine.Play(sample, params);
    if (!voice.IsValid())
        return false;

    double squares = 0.0;
    int32 rendered = 0;
    std::array<float32, 512> buffer{};
    while (rendered < 48000) {
        const int32 frames = std::min(256, 48000 - rendered);
        engine.RenderToBuffer(buffer.data(), frames, 2);
        for (int32 i = 0; i < frames * 2; ++i)
            squares += buffer[i] * buffer[i];
        rendered += frames;
    }
    engine.Stop(voice);
    result = std::sqrt(squares / (rendered * 2));
    return true;
}

void TracerLigne(NkImage& image, int x0, int y0, int x1, int y1,
                 const math::NkColor& color) {
    const int dx = std::abs(x1 - x0);
    const int sx = x0 < x1 ? 1 : -1;
    const int dy = -std::abs(y1 - y0);
    const int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;
    while (true) {
        image.SetPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1)
            break;
        const int twiceError = 2 * error;
        if (twiceError >= dy) {
            error += dy;
            x0 += sx;
        }
        if (twiceError <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

void EcrireTexte(NkImage& image, const NkFont& font, const uint8* atlasPixels,
                 int32 atlasWidth, int32 atlasHeight, const char* text,
                 int32 x, int32 baseline, const math::NkColor& color) {
    float cursor = static_cast<float>(x);
    for (const unsigned char character : std::string(text)) {
        const NkFontGlyph* glyph = font.FindGlyph(character);
        if (glyph == nullptr)
            continue;
        if (glyph->visible) {
            const int32 x0 = static_cast<int32>(std::floor(cursor + glyph->x0));
            const int32 x1 = static_cast<int32>(std::ceil(cursor + glyph->x1));
            const int32 y0 = static_cast<int32>(std::floor(baseline + glyph->y0));
            const int32 y1 = static_cast<int32>(std::ceil(baseline + glyph->y1));
            for (int32 py = y0; py < y1; ++py) {
                for (int32 px = x0; px < x1; ++px) {
                    const float fx = (px + 0.5f - (cursor + glyph->x0)) /
                                     (glyph->x1 - glyph->x0);
                    const float fy = (py + 0.5f - (baseline + glyph->y0)) /
                                     (glyph->y1 - glyph->y0);
                    const float u = glyph->u0 + fx * (glyph->u1 - glyph->u0);
                    const float v = glyph->v0 + fy * (glyph->v1 - glyph->v0);
                    const int32 ax = std::clamp(
                        static_cast<int32>(u * atlasWidth), 0, atlasWidth - 1);
                    const int32 ay = std::clamp(
                        static_cast<int32>(v * atlasHeight), 0, atlasHeight - 1);
                    const uint32 coverage = atlasPixels[ay * atlasWidth + ax];
                    const math::NkColor background = image.GetPixel(px, py);
                    const auto blend = [coverage](uint8 foreground, uint8 behind) {
                        return static_cast<uint8>(
                            (foreground * coverage + behind * (255u - coverage)) / 255u);
                    };
                    image.SetPixel(px, py, math::NkColor(
                        blend(color.r, background.r), blend(color.g, background.g),
                        blend(color.b, background.b), 255));
                }
            }
        }
        cursor += glyph->advanceX;
    }
}

bool EcrireCourbe(const std::array<std::array<std::array<double, 5>, 4>, 2>& levels,
                  const std::array<std::array<double, 5>, 2>& none,
                  const std::array<float, 5>& distances) {
    constexpr int32 width = 900, height = 560;
    constexpr int32 left = 90, right = 35, top = 90, bottom = 80;
    constexpr double maxGain = 1.2;
    NkFontAtlas atlas;
    NkFont* font = NkFontEmbedded::AddToAtlas(
        atlas, NkEmbeddedFontId::Inter, 18.f);
    if (font == nullptr || !atlas.Build())
        return false;
    uint8* atlasPixels = nullptr;
    int32 atlasWidth = 0, atlasHeight = 0;
    atlas.GetTexDataAsAlpha8(&atlasPixels, &atlasWidth, &atlasHeight);
    if (atlasPixels == nullptr)
        return false;

    NkImage image = NkImage::Create(
        static_cast<uint32>(width), static_cast<uint32>(height),
        static_cast<int32>(4), static_cast<uint32>(0xFFFFFFFFu));
    if (!image.IsValid())
        return false;

    const math::NkColor grid(215, 215, 215, 255);
    const math::NkColor axis(20, 20, 20, 255);
    const math::NkColor colors[] = {
        math::NkColor(80, 80, 80, 255), math::NkColor(210, 45, 45, 255),
        math::NkColor(35, 100, 210, 255), math::NkColor(35, 155, 65, 255)
    };
    const int32 plotBottom = height - bottom;
    const int32 plotRight = width - right;
    for (int tick = 0; tick <= 5; ++tick) {
        const double gain = tick * 0.2;
        const int32 y = top + static_cast<int32>(
            (1.0 - gain / maxGain) * (plotBottom - top));
        TracerLigne(image, left, y, plotRight, y, grid);
        const std::string label = std::to_string(tick / 5) + "." +
                                  std::to_string((tick % 5) * 2);
        EcrireTexte(image, *font, atlasPixels, atlasWidth, atlasHeight,
                    label.c_str(), 45, y + 6, axis);
    }
    TracerLigne(image, left, top, left, plotBottom, axis);
    TracerLigne(image, left, plotBottom, plotRight, plotBottom, axis);
    EcrireTexte(image, *font, atlasPixels, atlasWidth, atlasHeight,
                "Gain", 35, 35, axis);
    EcrireTexte(image, *font, atlasPixels, atlasWidth, atlasHeight,
                "Distance (m)", 380, height - 20, axis);

    const char* names[] = {"NONE", "INVERSE", "LINEAR", "EXPONENTIAL"};
    const int32 legendX[] = {left, left + 100, left + 240, left + 355};
    for (int model = 0; model < 4; ++model)
        EcrireTexte(image, *font, atlasPixels, atlasWidth, atlasHeight,
                    names[model], legendX[model], 65, colors[model]);

    const float tickDistances[] = {0.f, 1.f, 2.f, 4.f, 8.f};
    for (float distance : tickDistances) {
        const int32 x = left + static_cast<int32>(
            distance / 8.0f * (plotRight - left));
        TracerLigne(image, x, plotBottom, x, plotBottom + 5, axis);
        const std::string label = std::to_string(static_cast<int>(distance));
        EcrireTexte(image, *font, atlasPixels, atlasWidth, atlasHeight,
                    label.c_str(), x - 4, plotBottom + 25, axis);
    }

    for (int model = 0; model < 4; ++model) {
        int32 previousX = 0, previousY = 0;
        for (size_t d = 0; d < distances.size(); ++d) {
            const int32 x = left + static_cast<int32>(
                distances[d] / 8.0 * (plotRight - left));
            const double gain = none[0][d] > 0.0
                ? levels[0][model][d] / none[0][d]
                : 0.0;
            const int32 y = top + static_cast<int32>(
                (1.0 - gain / maxGain) * (plotBottom - top));
            if (d != 0)
                TracerLigne(image, previousX, previousY, x, y, colors[model]);
            previousX = x;
            previousY = y;
        }
    }
    return image.SavePNG("courbe.png");
}

}

bool MesurerAttenuations() {
    AudioEngineConfig config;
    config.backend = AudioBackendType::NULL_OUTPUT;
    config.sampleRate = 48000;
    config.bufferSize = 256;
    AudioEngine& engine = AudioEngine::Instance();
    if (!engine.Initialize(config))
        return false;
    engine.SetListenerPosition(0.f, 0.f, 0.f);
    engine.SetListenerOrientation(0.f, 0.f, -1.f, 0.f, 1.f, 0.f);

    AudioSample tone = AudioGenerator::GenerateTone(
        440.f, 2.f, WaveformType::SINE, 48000, 0.1f);
    if (!tone.IsValid()) {
        engine.Shutdown();
        return false;
    }

    const std::array<AttenuationModel, 4> models = {
        AttenuationModel::NONE, AttenuationModel::INVERSE,
        AttenuationModel::LINEAR, AttenuationModel::EXPONENTIAL
    };
    const std::array<const char*, 4> names = {
        "NONE", "INVERSE", "LINEAR", "EXPONENTIAL"
    };
    const std::array<float, 5> distances = {0.5f, 1.f, 2.f, 4.f, 8.f};
    std::array<std::array<double, 5>, 2> none{};
    std::array<std::array<std::array<double, 5>, 4>, 2> levels{};

    for (int rolloffIndex = 0; rolloffIndex < 2; ++rolloffIndex) {
        const float rolloff = static_cast<float>(rolloffIndex + 1);
        for (size_t d = 0; d < distances.size(); ++d) {
            if (!RendreRms(engine, tone, AttenuationModel::NONE,
                           distances[d], rolloff, none[rolloffIndex][d])) {
                engine.Shutdown();
                AudioLoader::Free(tone);
                return false;
            }
            for (size_t model = 0; model < models.size(); ++model)
                if (!RendreRms(engine, tone, models[model], distances[d],
                               rolloff, levels[rolloffIndex][model][d])) {
                    engine.Shutdown();
                    AudioLoader::Free(tone);
                    return false;
                }
        }
    }

    std::ofstream report("mesures.txt");
    if (!report) {
        engine.Shutdown();
        AudioLoader::Free(tone);
        return false;
    }
    report << std::fixed << std::setprecision(3);
    for (int rolloffIndex = 0; rolloffIndex < 2; ++rolloffIndex) {
        for (size_t model = 0; model < models.size(); ++model) {
            for (size_t d = 0; d < distances.size(); ++d) {
                const double base = none[rolloffIndex][d];
                const double gain = base > 0.0
                    ? levels[rolloffIndex][model][d] / base
                    : 0.0;
                report << names[model] << ", rolloff "
                       << rolloffIndex + 1 << ", " << distances[d]
                       << " m : " << gain << '\n';
            }
        }
    }
    report.close();

    engine.Shutdown();
    AudioLoader::Free(tone);
    return EcrireCourbe(levels, none, distances);
}
