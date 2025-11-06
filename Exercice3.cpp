#include <iostream>
#include <vector>
#include <algorithm>
#include <memory>
class Observateur {
public:
    virtual void mettreAJour(float temperature, float humidite, float pression) = 0;
    virtual ~Observateur() {}
};
class StationMeteo {
private:
    std::vector<Observateur*> observateurs;
    float temperature;
    float humidite;
    float pression;

public:
    void ajouterObservateur(Observateur* obs) {
        observateurs.push_back(obs);
    }

    void supprimerObservateur(Observateur* obs) {
        observateurs.erase(std::remove(observateurs.begin(), observateurs.end(), obs),
            observateurs.end()
        );
    }

    void notifierObservateurs() {
        for (auto obs : observateurs) {
            obs->mettreAJour(temperature, humidite, pression);
        }
    }
    void setDonnees(float t, float h, float p) {
        temperature = t;
        humidite = h;
        pression = p;
        notifierObservateurs();
    }
};
class AffichageTemperature : public Observateur {
public:
    void mettreAJour(float temperature, float, float) override {
        std::cout << "Temperature : " << temperature << " C" << std::endl;
    }
};

class AffichageHumidite : public Observateur {
public:
    void mettreAJour(float, float humidite, float) override {
        std::cout << "Humidite : " << humidite << "%" << std::endl;
    }
};

class AffichagePression : public Observateur {
public:
    void mettreAJour(float, float, float pression) override {
        std::cout << "Pression : " << pression << " Pa" << std::endl;
    }
};
int main() {
    StationMeteo station;

    AffichageTemperature temp;
    AffichageHumidite hum;
    AffichagePression pres;
    station.ajouterObservateur(&temp);
    station.ajouterObservateur(&hum);
    station.ajouterObservateur(&pres);
    station.setDonnees(25.0, 60.0, 1013.0);
    station.setDonnees(28.5, 55.0, 1010.0);

    return 0;
}
