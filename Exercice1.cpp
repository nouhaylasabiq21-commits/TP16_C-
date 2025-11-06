#include <iostream>
#include <string>

class Configuration {
private:
    std::string cheminFichier;
    std::string utilisateur;
    std::string motDePasse;
    static Configuration* instance;
    Configuration() : cheminFichier("/chemin/vers/fichier"),
                      utilisateur("admin"),
                      motDePasse("1234") {}

    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

public:
    static Configuration* getInstance() {
        if (instance == nullptr) {
            instance = new Configuration();
        }
        return instance;
    }
    void afficherParametres() {
        std::cout << "Chemin fichier : " << cheminFichier << std::endl;
        std::cout << "Utilisateur : " << utilisateur << std::endl;
        std::cout << "Mot de passe : " << motDePasse << std::endl;
    }
};
Configuration* Configuration::instance = nullptr;

int main() {
    Configuration* config1 = Configuration::getInstance();
    Configuration* config2 = Configuration::getInstance();

    config1->afficherParametres();

    std::cout << "config1 et config2 sont la meme instance ? "
              << (config1 == config2 ? "Oui" : "Non") << std::endl;

    return 0;
}
