#include "NKFont/Embedded/NkFontEmbedded.h"
#include "NKFont/NkFont.h"
#include "NKImage/Core/NkImage.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include "NKRenderer/Materials/NkMaterialSystem.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <string>

using namespace nkentseu;
using namespace nkentseu::renderer;

bool GenererPanneauSortie() {
    NkFontAtlas atlas;
    NkFont* font = NkFontEmbedded::AddToAtlas(
        atlas, NkEmbeddedFontId::Inter, 32.f);
    if (font == nullptr || !atlas.Build())
        return false;

    uint8* pixels = nullptr;
    int32 atlasWidth = 0, atlasHeight = 0;
    atlas.GetTexDataAsAlpha8(&pixels, &atlasWidth, &atlasHeight);
    if (pixels == nullptr || atlasWidth <= 0 || atlasHeight <= 0)
        return false;

    const std::string text = "Sortie";
    float cursor = 0.f;
    for (unsigned char character : text) {
        const NkFontGlyph* glyph = font->FindGlyph(character);
        if (glyph == nullptr)
            return false;
        cursor += glyph->advanceX;
    }

    const int32 imageWidth = std::max(1, static_cast<int32>(std::ceil(cursor)));
    const int32 imageHeight = std::max(
        1, static_cast<int32>(std::ceil(font->ascent - font->descent)));
    NkImage image = NkImage::Create(
        static_cast<uint32>(imageWidth), static_cast<uint32>(imageHeight),
        static_cast<int32>(4), static_cast<uint32>(0));
    if (!image.IsValid())
        return false;

    cursor = 0.f;
    const int32 baseline = static_cast<int32>(std::ceil(font->ascent));
    for (unsigned char character : text) {
        const NkFontGlyph* glyph = font->FindGlyph(character);
        if (glyph == nullptr)
            return false;
        if (glyph->visible) {
            const int32 x0 = static_cast<int32>(std::floor(cursor + glyph->x0));
            const int32 x1 = static_cast<int32>(std::ceil(cursor + glyph->x1));
            const int32 y0 = static_cast<int32>(std::floor(baseline + glyph->y0));
            const int32 y1 = static_cast<int32>(std::ceil(baseline + glyph->y1));
            for (int32 y = y0; y < y1; ++y) {
                for (int32 x = x0; x < x1; ++x) {
                    const float fx = (x + 0.5f - (cursor + glyph->x0)) /
                                     (glyph->x1 - glyph->x0);
                    const float fy = (y + 0.5f - (baseline + glyph->y0)) /
                                     (glyph->y1 - glyph->y0);
                    const float u = glyph->u0 + fx * (glyph->u1 - glyph->u0);
                    const float v = glyph->v0 + fy * (glyph->v1 - glyph->v0);
                    const int32 ax = std::clamp(
                        static_cast<int32>(u * atlasWidth), 0, atlasWidth - 1);
                    const int32 ay = std::clamp(
                        static_cast<int32>(v * atlasHeight), 0, atlasHeight - 1);
                    const uint8 alpha = pixels[ay * atlasWidth + ax];
                    image.SetPixel(x, y, math::NkColor(255, 255, 255, alpha));
                }
            }
        }
        cursor += glyph->advanceX;
    }
    if (!image.SavePNG("panneau.png"))
        return false;
    std::ofstream report("panneau.txt");
    if (!report)
        return false;
    report << "atlas : " << atlasWidth << " x " << atlasHeight << '\n'
           << "image : " << imageWidth << " x " << imageHeight << "\n\n"
           << "Ma police et sa taille : Inter intégrée au moteur, 32 pixels.\n\n"
           << "A trois metres : À compléter après capture dans la salle.\n\n"
           << "A cinquante centimetres : À compléter après capture dans la salle.\n";
    return static_cast<bool>(report);
}

bool PoserPanneauSortie(NkRenderer* renderer, NkRender3D* r3d,
                        NkMeshSystem* meshes) {
    NkImage panel;
    if (!panel.Load("panneau.png") || !panel.IsValid())
        return false;
    const NkTexHandle texture = renderer->GetTextures()->Load("panneau.png");
    NkMaterial* material = NkMaterial::Create(
        renderer->GetMaterials(), NkMaterialType::NK_PBR_METALLIC);
    if (material == nullptr)
        return false;
    material->SetAlbedoMap(texture);

    const float32 height = 0.2f;
    const float32 width = height * panel.Width() / panel.Height();
    const NkVec3f center = {-0.70f, 2.10f, -1.95f};
    const NkVec3f size = {width, height, 0.02f};
    NkDrawCall3D dc;
    dc.mesh = meshes->GetCube();
    dc.transform = NkMat4f::Translate(center) * NkMat4f::Scale(size);
    dc.aabb = {{center.x - width * 0.5f, 2.f, center.z - 0.01f},
               {center.x + width * 0.5f, 2.2f, center.z + 0.01f}};
    dc.material = material->GetInstHandle();
    r3d->Submit(dc);
    return true;
}
