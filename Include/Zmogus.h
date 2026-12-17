//v1.5: bazinė klasė žmogui aprašyti. Iš jos išvedama Studentas klasė.
#pragma once
#include <iostream>
#include <string>

class Zmogus{
protected: //protected, kad išvestinė klasė (Studentas) galėtų tiesiogiai naudoti
    std::string vardas_;
    std::string pavarde_;

    //Konstruktoriai protected: juos gali kviesti tik išvestinės klasės (pvz. Studentas konstruktorius).
    Zmogus();
    Zmogus(const std::string &vardas, const std::string &pavarde);

public:
    //getters (perkelti iš Studentas, nes vardas ir pavardė yra bet kurio žmogaus savybė)
    inline const std::string &vardas() const { return vardas_; }
    inline const std::string &pavarde() const { return pavarde_; }
};
