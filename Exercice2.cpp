#include <iostream>
#include <string>
#include <memory>
class Forme {
public:
    virtual void afficher() = 0;
    virtual ~Forme() {}
};

class Cercle : public Forme {
public:
    void afficher() override {
        std::cout << "Ceci est un Cercle" << std::endl;
    }
};

class Carre : public Forme {
public:
    void afficher() override {
        std::cout << "Ceci est un Carre" << std::endl;
    }
};

class Triangle : public Forme {
public:
    void afficher() override {
        std::cout << "Ceci est un Triangle" << std::endl;
    }
};
class FabriqueForme {
public:
    static std::unique_ptr<Forme> creerForme(const std::string& type) {
        if (type == "Cercle") {
            return std::make_unique<Cercle>();
        } else if (type == "Carre") {
            return std::make_unique<Carre>();
        } else if (type == "Triangle") {
            return std::make_unique<Triangle>();
        } else {
            return nullptr;
        }
    }
};
int main() {
    auto forme1 = FabriqueForme::creerForme("Cercle");
    auto forme2 = FabriqueForme::creerForme("Carre");
    auto forme3 = FabriqueForme::creerForme("Triangle");

    forme1->afficher();
    forme2->afficher();
    forme3->afficher();

    return 0;
}
