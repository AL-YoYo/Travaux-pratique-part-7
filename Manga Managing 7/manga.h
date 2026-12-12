#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>
#include <optional>

using namespace std;

struct Media {
    string cover = "";
    string trailer = "";
    string audio = "";
};

struct Character {
    string name = "Inconnu";
    string role = "Secondaire";
};

class manga {
private:
    int id;
    string titre;
    string titreOriginal;
    vector<string> titresAlternatifs;
    string auteur;
    string dateSortie;
    string statut;
    string synopsis;
    vector<string> genres;
    optional<int> chapitres;
    double score;
    Media media;
    vector<Character> personnages;

public:
    manga();
    manga(int id, const string& titre, const vector<string>& genres, optional<int> chapitres, double score);

    // Accesseurs principaux
    int getId() const;
    string getTitre() const;
    string getTitreOriginal() const;
    vector<string> getTitresAlternatifs() const;
    string getAuteur() const;
    string getDateSortie() const;
    string getStatut() const;
    string getSynopsis() const;
    vector<string> getGenres() const;
    optional<int> getChapitres() const;
    double getScore() const;
    Media getMedia() const;
    vector<Character> getPersonnages() const;

    // Mutateurs
    void setTitre(const string& titre);
    void setTitreOriginal(const string& titreOriginal);
    void setTitresAlternatifs(const vector<string>& titresAlternatifs);
    void setAuteur(const string& auteur);
    void setDateSortie(const string& dateSortie);
    void setStatut(const string& statut);
    void setSynopsis(const string& synopsis);
    void setGenres(const vector<string>& genres);
    void setChapitres(optional<int> chapitres);
    void setScore(double score);
    void setMedia(const Media& media);
    void setPersonnages(const vector<Character>& personnages);

    // Affichage uniforme
    static void afficherEntete();
    void afficherInformations() const;
    void afficherDetailsComplet() const;
};

#endif
