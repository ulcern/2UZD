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

    //Rule of three (+ perkėlimas). Protected, kad kad nebūtų galima nukopijuoti tik Zmogus dalies (slicing),
    //\o Studentas savo kopijavimo/perkėlimo metoduose galėtų juos iškviesti.
    Zmogus(const Zmogus &kitas);
    Zmogus(Zmogus &&kitas) noexcept;
    Zmogus &operator=(const Zmogus &kitas);
    Zmogus &operator=(Zmogus &&kitas) noexcept;

public:
    //v1.5: jei true, kopijavimo/perkėlimo metodai ir destruktorius išveda pranešimą
    inline static bool pranesimai=false;

    //getters (perkelti iš Studentas, nes vardas ir pavardė yra bet kurio žmogaus savybė)
    inline const std::string &vardas() const { return vardas_; }
    inline const std::string &pavarde() const { return pavarde_; }

    //Grynai virtualios funkcijos (=0): Zmogus jų neturi realizacijos, todėl klasė yra abstrakti reikia isvestines klases (Studentas)
    virtual std::ostream &spausdinti(std::ostream &os) const=0; //išvedimas į ekraną
    virtual std::ostream &writeStudent(std::ostream &os) const=0; //išvedimas į failą
    virtual std::istream &readStudent(std::istream &is)=0; //nuskaitymas iš failo

    //virtualus destruktorius: jei objektas trinamas per Zmogus* rodyklę, bus iškviestas ir Studentas destruktorius.
    virtual ~Zmogus();
};
