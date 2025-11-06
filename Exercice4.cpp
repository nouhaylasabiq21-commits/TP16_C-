#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
class StrategieTri {
public:
    virtual void trier(std::vector<std::string>& vec) = 0;
    virtual ~StrategieTri() {}
};
class TriCroissant : public StrategieTri {
public:
    void trier(std::vector<std::string>& vec) override {
        std::sort(vec.begin(), vec.end());
    }
};

class TriDecroissant : public StrategieTri {
public:
    void trier(std::vector<std::string>& vec) override {
        std::sort(vec.begin(), vec.end(), std::greater<std::string>());
    }
};

class TriParLongueur : public StrategieTri {
public:
    void trier(std::vector<std::string>& vec) override {
        std::sort(vec.begin(), vec.end(),
                  [](const std::string& a, const std::string& b){
                      return a.length() < b.length();
                  });
    }
};
class GestionnaireTri {
private:
    StrategieTri* strategie;

public:
    GestionnaireTri(StrategieTri* s = nullptr) : strategie(s) {}

    void setStrategie(StrategieTri* s) {
        strategie = s;
    }

    void trier(std::vector<std::string>& vec) {
        if (strategie) {
            strategie->trier(vec);
        }
    }
};
void afficherVector(const std::vector<std::string>& vec) {
    for (const auto& s : vec) {
        std::cout << s << " ";
    }
    std::cout << std::endl;
}
int main() {
    std::vector<std::string> donnees = {"pomme", "banane", "kiwi", "ananas", "mangue"};

    TriCroissant triC;
    TriDecroissant triD;
    TriParLongueur triL;

    GestionnaireTri gestionnaire(&triC);

    std::cout << "Tri croissant : ";
    gestionnaire.trier(donnees);
    afficherVector(donnees);

    gestionnaire.setStrategie(&triD);
    std::cout << "Tri decroissant : ";
    gestionnaire.trier(donnees);
    afficherVector(donnees);

    gestionnaire.setStrategie(&triL);
    std::cout << "Tri par longueur : ";
    gestionnaire.trier(donnees);
    afficherVector(donnees);

    return 0;
}
