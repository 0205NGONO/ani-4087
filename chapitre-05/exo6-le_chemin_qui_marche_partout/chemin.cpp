#include "NKFileSystem/NkPath.h"
#include "NKRenderer/Materials/NkMaterial.h"
#include "NKRenderer/Materials/NkMaterialSystem.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

#include <iostream>

using namespace nkentseu;
using namespace nkentseu::renderer;

bool PoserTextureDepuisRessource(NkRenderer* renderer, NkRender3D* r3d,
                                 NkMeshSystem* meshes) {
    const NkString path = NkPath::LocateResource("murs/beton-personnel.jpg");
    if (path.Empty()) {
        std::cerr << "Ressource murs/beton-personnel.jpg introuvable\n";
        return false;
    }

    const NkTexHandle texture = renderer->GetTextures()->Load(path.CStr());
    NkMaterial* material = NkMaterial::Create(
        renderer->GetMaterials(), NkMaterialType::NK_PBR_METALLIC);
    if (material == nullptr)
        return false;
    material->SetAlbedoMap(texture);

    const NkVec3f center = {0.f, 1.25f, -1.95f};
    const NkVec3f size = {4.f, 2.5f, 0.1f};
    NkDrawCall3D dc;
    dc.mesh = meshes->GetCube();
    dc.transform = NkMat4f::Translate(center) * NkMat4f::Scale(size);
    dc.aabb = {{-2.f, 0.f, -2.f}, {2.f, 2.5f, -1.9f}};
    dc.material = material->GetInstHandle();
    r3d->Submit(dc);
    return true;
}
