//v1.1: Studentas yra klasė (iki v1.0 buvo struct).
//Visas darbo su studentu interfeisas yra viename faile: klasė, galutinio balo funkcijos ir palyginimo funkcijos rikiavimui.
//Header'yje nėra "using" - jie patektų į kiekvieną failą, kuris įtraukia šį header'į, todėl rašoma std::.
#pragma once

#include <iostream>
#include <string>
#include <vector>

//Funkcijos, kurias galima paduoti į Studentas::galBalas (pagal jas skaičiuojama nd dalis).
double Vidurkis(const std::vector<int> &paz);
double Mediana(const std::vector<int> &paz); //pažymiai nukopijuojami viduje, todėl studento pažymiai nekeičiami

class Studentas{
//realizacija (naudotojas tiesiogiai jų nemato ir pakeisti negali)
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> paz_; //namų darbų pažymiai
    int egz_; //egzaminas
    //Galutiniai balai suskaičiuojami vieną kartą (kai studentas sukuriamas arba nuskaitomas),
    //nes rikiuojant ir dalijant į grupes jų prireikia labai daug kartų.
    double galutinis_; //su vidurkiu
    double mediana_; //su mediana
    void skaiciuoti_galutinius(); //privati: kviečiama tik pačios klasės viduje

//interfeisas
public:
    //Konstruktoriai: bet kaip sukurtas objektas visada turi apibrėžtas reikšmes (iki v1.0 struct'e egz ir galutinis buvo "šiukšlės").
    Studentas(); //default konstruktorius
    Studentas(const std::string &vardas, const std::string &pavarde, const std::vector<int> &paz, int egz);
    Studentas(std::istream &is); //kviečia readStudent

    //Kopijavimo ir perkėlimo konstruktoriai bei priskyrimo operatoriai.
    //Kopijavimo reikia 1 strategijai (push_back(S)), perkėlimo - 2 ir 3 strategijoms (std::move, stable_partition).
    Studentas(const Studentas &kitas);
    Studentas(Studentas &&kitas) noexcept; //noexcept, kad vector'ius didėdamas perkeltų, o ne kopijuotų
    Studentas &operator=(const Studentas &kitas);
    Studentas &operator=(Studentas &&kitas) noexcept;

    ~Studentas(); //destruktorius

    //get'eriai, inline. Grąžina const nuorodą: nekopijuoja string'o, bet ir pakeisti neleidžia.
    inline const std::string &vardas() const { return vardas_; }
    inline const std::string &pavarde() const { return pavarde_; }
    inline const std::vector<int> &pazymiai() const { return paz_; }
    inline int egzaminas() const { return egz_; }
    inline double galutinis() const { return galutinis_; } //su vidurkiu
    inline double mediana() const { return mediana_; } //su mediana

    //Galutinis balas su bet kuria funkcija (Vidurkis arba Mediana): 0.4*nd + 0.6*egz.
    double galBalas(double (*nd_balas)(const std::vector<int> &)=Mediana) const;

    //set'eris: vienos eilutės "Vardas Pavarde nd1 nd2 ... egz" nuskaitymas. Tik taip objektą galima pakeisti.
    std::istream &readStudent(std::istream &is);
};

//Ne klasės nario funkcijos, bet dirba su Studentas objektais, todėl yra čia.
//Rikiavimui: true, jei a turi eiti prieš b.
bool Pagal_varda(const Studentas &a, const Studentas &b);
bool Pagal_pavarde(const Studentas &a, const Studentas &b);
bool Pagal_galutini(const Studentas &a, const Studentas &b); //didėjančiai
bool Pagal_galutini_mazejant(const Studentas &a, const Studentas &b); //v1.0: 2 strategijai

//v1.0: sąlyga, pagal kurią studentas yra kietiakas. Naudojama visuose algoritmuose (partition, remove_if...).
inline bool Kietiakas(const Studentas &S){ return S.galutinis()>=5.0; }
