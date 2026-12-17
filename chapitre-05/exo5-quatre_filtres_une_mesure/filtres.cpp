#include "NKImage/Core/NkImage.h"
#include "NKTime/NkChrono.h"

#include <array>
#include <fstream>
#include <iostream>

using namespace nkentseu;

bool MesurerFiltres() {
    NkImage photo;
    if (!photo.Load("photo-personnelle.jpg")) {
        std::cerr << "Impossible de charger photo-personnelle.jpg\n";
        return false;
    }
    const NkImage source = photo.Resize(2048, 2048);
    if (!source.IsValid()) {
        std::cerr << "Echec du redimensionnement de la source\n";
        return false;
    }

    const std::array<NkResizeFilter, 4> filters = {
        NkResizeFilter::NK_NEAREST, NkResizeFilter::NK_BILINEAR,
        NkResizeFilter::NK_BICUBIC, NkResizeFilter::NK_LANCZOS3
    };
    const std::array<const char*, 4> names = {
        "NK_NEAREST", "NK_BILINEAR", "NK_BICUBIC", "NK_LANCZOS3"
    };
    const std::array<const char*, 4> paths = {
        "nearest.png", "bilinear.png", "bicubic.png", "lanczos3.png"
    };
    std::array<NkImage, 4> results;
    std::array<double, 4> meanMicroseconds{};
    std::ofstream report("mesures.txt");
    if (!report) {
        std::cerr << "Impossible d'ecrire mesures.txt\n";
        return false;
    }

    for (size_t i = 0; i < filters.size(); ++i) {
        NkChrono timer;
        for (int repeat = 0; repeat < 20; ++repeat) {
            (void)timer.Reset();
            results[i] = source.Resize(256, 256, filters[i]);
            meanMicroseconds[i] += timer.Elapsed().ToMicroseconds();
        }
        meanMicroseconds[i] /= 20.0;
        if (!results[i].IsValid() || !results[i].SavePNG(paths[i])) {
            std::cerr << "Echec du filtre " << names[i] << '\n';
            return false;
        }
    }

    for (size_t i = 0; i < filters.size(); ++i) {
        int32 differences = 0;
        if (i != 1) {
            for (int32 y = 0; y < results[i].Height(); ++y) {
                for (int32 x = 0; x < results[i].Width(); ++x) {
                    const math::NkColor p = results[i].GetPixel(x, y);
                    const math::NkColor q = results[1].GetPixel(x, y);
                    differences += (p.r != q.r || p.g != q.g ||
                                    p.b != q.b || p.a != q.a);
                }
            }
        }
        report << names[i] << " : " << meanMicroseconds[i]
               << " us, differences : " << differences << '\n';
    }
    return static_cast<bool>(report);
}
