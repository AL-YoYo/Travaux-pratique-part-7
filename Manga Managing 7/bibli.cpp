#include "bibli.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <vector>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

string bibli::enMinuscules(const string& str) {
    string res = str;
    for (char& c : res) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return res;
}

bool bibli::chargerJSON(const string& nomFichier) {
    ifstream fichier(nomFichier);
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir " << nomFichier << "\n";
        return false;
    }

    json j;
    try {
        j = json::parse(fichier);
    } catch (const json::parse_error& e) {
        cerr << "Erreur JSON : " << e.what() << "\n";
        return false;
    }

    if (!j.contains("data") || !j["data"].is_array()) {
        return false;
    }

    mangas.clear();
    for (const auto& item : j["data"]) {
        // Champ obligatoire : mal_id
        if (!item.is_object() || !item.contains("mal_id") || !item["mal_id"].is_number_integer()) {
            continue;
        }

        int id = item["mal_id"].get<int>();
        string titre = (item.contains("title") && item["title"].is_string())
                       ? item["title"].get<string>() : "Titre inconnu";

        // Gestion de genres (nouveau tableau) OU genre (ancienne chaine)
        vector<string> listeGenres;
        if (item.contains("genres") && item["genres"].is_array()) {
            for (const auto& g : item["genres"]) {
                if (g.is_string()) listeGenres.push_back(g.get<string>());
            }
        } else if (item.contains("genre") && item["genre"].is_string()) {
            listeGenres.push_back(item["genre"].get<string>());
        }
        if (listeGenres.empty()) {
            listeGenres.push_back("Inconnu");
        }

        optional<int> chapitres = nullopt;
        if (item.contains("chapters") && item["chapters"].is_number_integer()) {
            chapitres = item["chapters"].get<int>();
        }

        double score = (item.contains("score") && item["score"].is_number())
                       ? item["score"].get<double>() : 0.0;

        manga m(id, titre, listeGenres, chapitres, score);

        // Nouveaux champs facultatifs
        if (item.contains("original_title") && item["original_title"].is_string()) {
            m.setTitreOriginal(item["original_title"].get<string>());
        }
        if (item.contains("alternative_titles") && item["alternative_titles"].is_array()) {
            vector<string> alt;
            for (const auto& t : item["alternative_titles"]) {
                if (t.is_string()) alt.push_back(t.get<string>());
            }
            m.setTitresAlternatifs(alt);
        }
        if (item.contains("author") && item["author"].is_string()) {
            m.setAuteur(item["author"].get<string>());
        }
        if (item.contains("release_date") && item["release_date"].is_string()) {
            m.setDateSortie(item["release_date"].get<string>());
        }
        if (item.contains("status") && item["status"].is_string()) {
            m.setStatut(item["status"].get<string>());
        }
        if (item.contains("synopsis") && item["synopsis"].is_string()) {
            m.setSynopsis(item["synopsis"].get<string>());
        }

        // Objet media
        if (item.contains("media") && item["media"].is_object()) {
            Media med;
            const auto& mObj = item["media"];
            if (mObj.contains("cover") && mObj["cover"].is_string())     med.cover = mObj["cover"].get<string>();
            if (mObj.contains("trailer") && mObj["trailer"].is_string()) med.trailer = mObj["trailer"].get<string>();
            if (mObj.contains("audio") && mObj["audio"].is_string())     med.audio = mObj["audio"].get<string>();
            m.setMedia(med);
        }

        // Tableau characters
        if (item.contains("characters") && item["characters"].is_array()) {
            vector<Character> persos;
            for (const auto& cObj : item["characters"]) {
                if (cObj.is_object() && cObj.contains("name") && cObj["name"].is_string()) {
                    Character c;
                    c.name = cObj["name"].get<string>();
                    if (cObj.contains("role") && cObj["role"].is_string()) {
                        c.role = cObj["role"].get<string>();
                    }
                    persos.push_back(c);
                }
            }
            m.setPersonnages(persos);
        }
        // Dans la boucle for de bibli::chargerJSON() :
if (item.contains("media") && item["media"].is_object()) {
    Media med;
    const auto& mObj = item["media"];
    if (mObj.contains("cover") && mObj["cover"].is_string()) {
        med.cover = mObj["cover"].get<string>();
    }
    if (mObj.contains("trailer") && mObj["trailer"].is_string()) {
        med.trailer = mObj["trailer"].get<string>();
    }
    if (mObj.contains("audio") && mObj["audio"].is_string()) {
        med.audio = mObj["audio"].get<string>();
    }
    m.setMedia(med);
}


        ajoutermanga(m);
    }
    
    return true;
}


void bibli::ajoutermanga(const manga& m) {
    mangas.push_back(m);
}

bool bibli::supprimermanga(int id) {
    auto it = remove_if(mangas.begin(), mangas.end(), [id](const manga& m) {
        return m.getId() == id;
    });
    if (it != mangas.end()) {
        mangas.erase(it, mangas.end());
        return true;
    }
    return false;
}


const manga* bibli::rechercherParId(int id) const {
    for (const auto& m : mangas) {
        if (m.getId() == id) {
            return &m;
        }
    }
    return nullptr;
}


vector<manga> bibli::rechercherParTitreInsensible(const string& motCle) const {
    vector<manga> resultats;
    string cible = enMinuscules(motCle);

    for (const auto& m : mangas) {
        if (enMinuscules(m.getTitre()).find(cible) != string::npos) {
            resultats.push_back(m);
        }
    }
    return resultats;
}


void bibli::trierParId() {
    for (size_t i = 0; i < mangas.size(); ++i) {
        for (size_t j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getId() > mangas[j].getId()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}


void bibli::trierParScore() {
    for (size_t i = 0; i < mangas.size(); ++i) {
        for (size_t j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getScore() < mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}


void bibli::trierParTitre() {
    for (size_t i = 0; i < mangas.size(); ++i) {
        for (size_t j = i + 1; j < mangas.size(); ++j) {
            if (enMinuscules(mangas[i].getTitre()) > enMinuscules(mangas[j].getTitre())) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}


void bibli::trierParChapitres() {
    for (size_t i = 0; i < mangas.size(); ++i) {
        for (size_t j = i + 1; j < mangas.size(); ++j) {
            bool iInconnu = !mangas[i].getChapitres().has_value();
            bool jInconnu = !mangas[j].getChapitres().has_value();

            if (iInconnu && !jInconnu) {
                swap(mangas[i], mangas[j]);
            } else if (!iInconnu && !jInconnu && mangas[i].getChapitres().value() > mangas[j].getChapitres().value()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}
vector<manga> bibli::filtrer(double scoreMin, const string& genre) const {
    vector<manga> resultats;
    string genreCible = enMinuscules(genre);

    for (const auto& m : mangas) {
        bool scoreValide = m.getScore() >= scoreMin;
        bool genreValide = genreCible.empty();

        if (!genreValide) {
            for (const auto& g : m.getGenres()) {
                if (enMinuscules(g) == genreCible) {
                    genreValide = true;
                    break;
                }
            }
        }

        if (scoreValide && genreValide) {
            resultats.push_back(m);
        }
    }
    return resultats;
}



void bibli::afficherTop5() {
    for (size_t i = 0; i < 5 && i < mangas.size(); ++i) {
        for (size_t j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getScore() < mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }


    int limite = min(5, static_cast<int>(mangas.size()));
    cout << "\n TOP " << limite << " MANGAS PAR SCORE\n";
    cout << left
         << setw(8) << "ID"
         << setw(33) << "Titre"
         << setw(15) << "Genre"
         << setw(10) << "Chap."
         << "Score\n"
         << string(74, '-') << "\n";

    for (int i = 0; i < limite; ++i) {
        mangas[i].afficherInformations();
    }
}

void bibli::afficherTout() const {
    cout << left
         << setw(8) << "ID"
         << setw(33) << "Titre"
         << setw(15) << "Genre"
         << setw(10) << "Chap."
         << "Score\n"
         << string(74, '-') << "\n";

    for (const auto& m : mangas) {
        m.afficherInformations();
    }
    cout << "\nTotal : " << mangas.size() << " mangas.\n";
}
