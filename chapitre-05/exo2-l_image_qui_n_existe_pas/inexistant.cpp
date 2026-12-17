#include "NKImage/Core/NkImage.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include "NKRenderer/Materials/NkMaterialSystem.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

#include <iostream>

using namespace nkentseu;
using namespace nkentseu::renderer;

void TesterImageAbsente(NkRenderer* renderer, NkRender3D* r3d,
                        NkMeshSystem* meshes) {
    NkImage image;
    const bool charge = image.Load("murs/nexistepas.png");
    std::cout << "charge : " << charge << ", valide : " << image.IsValid()
              << ", largeur : " << image.Width() << ", hauteur : "
              << image.Height() << '\n';

    const NkTexHandle texture = renderer->GetTextures()->Load("murs/nexistepas.png");
    NkMaterial* material = NkMaterial::Create(
        renderer->GetMaterials(), NkMaterialType::NK_PBR_METALLIC);
    if (material == nullptr)
        return;
    material->SetAlbedoMap(texture);

    const NkVec3f center = {0.f, 1.25f, -1.95f};
    const NkVec3f size = {4.f, 2.5f, 0.1f};
    NkDrawCall3D dc;
    dc.mesh = meshes->GetCube();
    dc.transform = NkMat4f::Translate(center) * NkMat4f::Scale(size);
    dc.aabb = {{-2.f, 0.f, -2.f}, {2.f, 2.5f, -1.9f}};
    dc.material = material->GetInstHandle();
    r3d->Submit(dc);
}
