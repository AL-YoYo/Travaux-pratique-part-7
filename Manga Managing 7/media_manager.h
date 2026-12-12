#ifndef MEDIA_MANAGER_H
#define MEDIA_MANAGER_H

#include <string>

class MediaManager {
public:
    static bool fichierExiste(const std::string& chemin);
    static void afficherCouverture(const std::string& cheminImage, const std::string& titreManga);
    static void lireBandeAnnonce(const std::string& cheminOuLienVideo);
};

#endif

