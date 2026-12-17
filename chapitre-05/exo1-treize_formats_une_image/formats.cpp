#include "NKImage/Core/NkImage.h"

#include <cstdint>
#include <fstream>
#include <iostream>

using namespace nkentseu;

namespace {

std::uintmax_t TailleOctets(const char* path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file)
        return 0;
    const std::streampos size = file.tellg();
    return size < 0 ? 0 : static_cast<std::uintmax_t>(size);
}

}

bool ComparerFormats() {
    NkImage photo;
    if (!photo.Load("photo-personnelle.jpg")) {
        std::cerr << "Impossible de charger photo-personnelle.jpg\n";
        return false;
    }

    struct Format {
        const char* nom;
        const char* chemin;
        bool (*sauver)(const NkImage&, const char*);
    };
    const Format formats[] = {
        {"PNG", "photo.png", [](const NkImage& image, const char* path) {
             return image.SavePNG(path);
         }},
        {"JPEG", "photo.jpg", [](const NkImage& image, const char* path) {
             return image.SaveJPEG(path, 90);
         }},
        {"BMP", "photo.bmp", [](const NkImage& image, const char* path) {
             return image.SaveBMP(path);
         }},
        {"TGA", "photo.tga", [](const NkImage& image, const char* path) {
             return image.SaveTGA(path);
         }},
        {"QOI", "photo.qoi", [](const NkImage& image, const char* path) {
             return image.SaveQOI(path);
         }},
    };

    std::ofstream report("formats.txt");
    if (!report) {
        std::cerr << "Impossible d'ecrire formats.txt\n";
        return false;
    }
    for (const Format& format : formats) {
        const bool saved = format.sauver(photo, format.chemin);
        NkImage relue;
        const bool readable = saved && relue.Load(format.chemin) && relue.IsValid();
        report << format.nom << " : " << TailleOctets(format.chemin) << " octets, ";
        if (readable)
            report << relue.Width() << " x " << relue.Height() << '\n';
        else
            report << "illisible\n";
    }
    return static_cast<bool>(report);
}
