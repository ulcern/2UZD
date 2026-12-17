//v1.1: Studentas yra klasė (iki v1.0 buvo struct).
//Visas darbo su studentu interfeisas yra viename faile: klasė, galutinio balo funkcijos ir palyginimo funkcijos rikiavimui.
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Zmogus.h" //v1.5 yra bazinė klasė

//Funkcijos, kurias galima paduoti į Studentas::galBalas (pagal jas skaičiuojama nd dalis).
double Vidurkis(const std::vector<int> &paz);
double Mediana(const std::vector<int> &paz); //pažymiai nukopijuojami viduje, todėl studento pažymiai nekeičiami

//v1.5: Studentas yra išvestinė klasė iš Zmogus (public paveldėjimas: Studentas "yra" Zmogus).
//vardas_ ir pavarde_ dabar paveldimi iš Zmogus, čia lieka tik tai, kas būdinga studentui.
class Studentas : public Zmogus{
//realizacija
private:
    std::vector<int> paz_; //namų darbų pažymiai
    int egz_; //egzaminas
    //Galutiniai balai suskaičiuojami vieną kartą (kai studentas sukuriamas arba nuskaitomas), nes rikiuojant ir dalijant į grupes jų prireikia labai daug kartų.
    double galutinis_; //su vidurkiu
    double mediana_; //su mediana
    void skaiciuoti_galutinius();

//interfeisas
public:
    //Konstruktoriai
    Studentas(); //default konstruktorius
    Studentas(const std::string &vardas, const std::string &pavarde, const std::vector<int> &paz, int egz);
    explicit Studentas(std::istream &is); //kviečia readStudent. explicit - kad srautas netyčia nevirstų Studentu

    //Kopijavimo (1 strat) ir perkėlimo (2+3 strat std::move, stable_partition) konstruktoriai bei priskyrimo operatoriai 
    Studentas(const Studentas &kitas);
    Studentas(Studentas &&kitas) noexcept;
    Studentas &operator=(const Studentas &kitas);
    Studentas &operator=(Studentas &&kitas) noexcept;

    ~Studentas() override; //destruktorius (virtualus, nes Zmogus destruktorius virtualus)

    //getters inline. Grąžina const nuorodą: nekopijuoja string, bet ir pakeisti neleidžia.
    //vardas() ir pavarde() paveldimi iš Zmogus.
    inline const std::vector<int> &pazymiai() const { return paz_; }
    inline int egzaminas() const { return egz_; }
    inline double galutinis() const { return galutinis_; } //su vidurkiu
    inline double mediana() const { return mediana_; } //su mediana

    //Galutinis balas su bet kuria funkcija (Vidurkis arba Mediana): 0.4*nd+0.6*egz.
    double galBalas(double (*nd_balas)(const std::vector<int> &)=Mediana) const;

    //setter: vienos eilutės "Vardas Pavarde nd1 nd2 bla bla bla egz" nuskaitymas. Tik taip objektą galima pakeisti.
    //Tuščios eilutės ir eilutės be pažymių praleidžiamos. Jei studento nuskaityti nepavyko, srautas būna fail() būsenos.
    std::istream &readStudent(std::istream &is) override; //v1.5: realizuoja Zmogus grynai virtualią funkciją

    //v1.2: įvedimas klaviatūra (juos naudoja operator>>, kai srautas yra std::cin).
    std::istream &ivestiRanka(std::istream &is); //vardas, pavardė, nd (0=pabaiga), egzaminas
    std::istream &generuotiAtsitiktinai(std::istream &is); //vardas, pavardė įvedami, pažymiai sugeneruojami

    //v1.2: išvedimas tokiu pat formatu, kokį skaito readStudent: "Vardas Pavarde nd1 nd2 ... egz".
    std::ostream &writeStudent(std::ostream &os) const override;

    //v1.5: išvedimas į ekraną (anksčiau buvo operator<< viduje). Realizuoja Zmogus grynai virtualią funkciją.
    std::ostream &spausdinti(std::ostream &os) const override;
};

std::istream &operator>>(std::istream &is, Studentas &S);
std::ostream &operator<<(std::ostream &os, const Studentas &S);

//Ne klasės nario funkcijos, bet dirba su Studentas objektais, todėl yra čia.
//Rikiavimui: true, jei a turi eiti prieš b.
bool Pagal_varda(const Studentas &a, const Studentas &b);
bool Pagal_pavarde(const Studentas &a, const Studentas &b);
bool Pagal_galutini(const Studentas &a, const Studentas &b); //didėjančiai
bool Pagal_galutini_mazejant(const Studentas &a, const Studentas &b); //v1.0: 2 strategijai

//v1.0: sąlyga, pagal kurią studentas yra kietiakas. Naudojama visuose algoritmuose
inline bool Kietiakas(const Studentas &S){ return S.galutinis()>=5.0; }
