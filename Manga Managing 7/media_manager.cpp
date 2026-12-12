#include "media_manager.h"
#include <iostream>

#include <QApplication>
#include <QLabel>
#include <QPixmap>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>

using namespace std;

static bool estLienWeb(const string& chemin) {
    return chemin.rfind("http://", 0) == 0 || chemin.rfind("https://", 0) == 0;
}

bool MediaManager::fichierExiste(const string& chemin) {
    if (chemin.empty()) return false;
    if (estLienWeb(chemin)) return true;
    
    QFileInfo info(QString::fromStdString(chemin));
    return info.exists() && info.isFile();
}

void MediaManager::afficherCouverture(const string& cheminImage, const string& titreManga) {
    QFileInfo info(QString::fromStdString(cheminImage));
    if (!fichierExiste(cheminImage)) {
        cout << "Erreur : le fichier image est introuvable.\n";
        cout << "Chemin recherche : " << info.absoluteFilePath().toStdString() << "\n";
        return;
    }


    QPixmap pixmap(QString::fromStdString(cheminImage));
    if (pixmap.isNull()) {
        cout << "Erreur : impossible de lire le fichier image.\n";
        return;
    }

    QLabel fenetreWindows;
    fenetreWindows.setWindowTitle(QString::fromStdString("Couverture - " + titreManga));
    fenetreWindows.setPixmap(pixmap.scaled(420, 620, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    fenetreWindows.resize(420, 620);
    fenetreWindows.show();

    cout << "Fenetre Windows ouverte. Fermez la fenetre de l'image pour revenir a Manga Manager...\n";
    qApp->exec();
}

void MediaManager::lireBandeAnnonce(const string& cheminOuLienVideo) {
    if (!fichierExiste(cheminOuLienVideo)) {
        cout << "Erreur : aucun lien YouTube ou fichier video valide (" << cheminOuLienVideo << ").\n";
        return;
    }

    if (estLienWeb(cheminOuLienVideo)) {
        cout << "Ouverture de la bande-annonce YouTube dans votre navigateur...\n";
        QDesktopServices::openUrl(QUrl(QString::fromStdString(cheminOuLienVideo)));
    } else {
        QString cheminAbsolu = QFileInfo(QString::fromStdString(cheminOuLienVideo)).absoluteFilePath();
        cout << "Ouverture de la video locale dans le lecteur Windows...\n";
        QDesktopServices::openUrl(QUrl::fromLocalFile(cheminAbsolu));
    }
}
