//Rikiavimas ir dalijimas į dvi grupes.
//v1.1: galutinio balo skaičiavimas (Skaiciuoti_galutini, Rask_mediana) ir palyginimo funkcijos perkeltos į Studentas.h/.cpp,
//nes jos dirba tik su vienu studentu. Čia lieka tik tai, kas dirba su studentų konteineriais.
#pragma once
#include "Bibliotekos.h"
#include "Studentas.h"

//v0.3: rikiavimas pagal pasirinkimą (1-vardas, 2-pavardė, 3-nerikiuoti, 4-galutinis).
//Dvi perkrautos funkcijos, nes std::sort veikia tik su vector (reikia atsitiktinės prieigos iteratorių),
//o list turi savo nario funkciją list::sort().
void Rikiuoti(vector <Studentas> &Grupe, int rikiuoti);
void Rikiuoti(list <Studentas> &Grupe, int rikiuoti);
//v1.0: 2 strategijai yra rikiavimas pagal galutinį balą mažėjančiai (geriausi pradžioje, vargsiukai gale).
void Rikiuoti_mazejant(vector <Studentas> &Grupe);
void Rikiuoti_mazejant(list <Studentas> &Grupe);

//1 strategija (tokia buvo v0.1-v0.3): bendras konteineris studentai<kiekis> nekeičiamas, studentai NUKOPIJUOJAMI į du naujus.
//Tas pats studentas atmintyje yra du kartus (Grupe + vargsiukai arba kietiakiai), todėl atminties reikia apie 2 kartus daugiau.
//v1.1: push_back(S) kviečia Studentas kopijavimo konstruktorių.
template <typename Konteineris>
void Strategija1(const Konteineris &Grupe, Konteineris &vargsiukai, Konteineris &kietiakiai){
    for(const auto &S:Grupe){
        if(Kietiakas(S))
            kietiakiai.push_back(S);
        else
            vargsiukai.push_back(S);
    }
}

//2 strategija: sukuriamas tik 1 naujas konteineris (vargsiukai).
//Studentai surikiuojami pagal galutinį balą mažėjančiai, todėl visi vargsiukai atsiduria GALE.
//Tuomet vargsiukai imami iš galo: perkeliami į vargsiukai ir ištrinami su pop_back().
//Grupe lieka tik kietiakiai, kiekvienas studentas atmintyje tik vieną kartą.
//Pabaigoje abi grupės vėl surikiuojamos pagal naudotojo pasirinkimą, nes rikiavimas pagal balą tvarką pakeitė.
//v1.1: std::move kviečia Studentas perkėlimo konstruktorių.
template <typename Konteineris>
void Strategija2(Konteineris &Grupe, Konteineris &vargsiukai, int rikiuoti){
    Rikiuoti_mazejant(Grupe);
    while(!Grupe.empty()&&!Kietiakas(Grupe.back())){
        vargsiukai.push_back(std::move(Grupe.back())); //move - studentas nekopijuojamas, o perkeliamas
        Grupe.pop_back(); //ištrinamas paskutinis
    }
    Rikiuoti(Grupe, rikiuoti); //grąžinama naudotojo pasirinkta tvarka
    Rikiuoti(vargsiukai, rikiuoti);
}

//3 strategija: 2 strategija (vienas naujas konteineris), bet vietoj rikiavimo ir trynimo po vieną - efektyvus algoritmas.
//std::stable_partition perkelia kietiakius į pradžią, vargsiukus į galą ir grąžina ribą tarp jų.
//"stable" - išlieka naudotojo pasirinktas rikiavimas (pagal vardą/pavardę) abiejose grupėse.
//Tada vargsiukai perkeliami (move) į naują konteinerį ir iš Grupe ištrinami VIENU erase() kvietimu.
//Veikia ir su vector, ir su list (stable_partition reikia tik dvikrypčių iteratorių).
//v1.1: stable_partition ir make_move_iterator naudoja Studentas perkėlimo konstruktorių/priskyrimą.
template <typename Konteineris>
void Strategija3(Konteineris &Grupe, Konteineris &vargsiukai){
    auto riba=std::stable_partition(Grupe.begin(), Grupe.end(), Kietiakas);
    vargsiukai.assign(std::make_move_iterator(riba), std::make_move_iterator(Grupe.end()));
    Grupe.erase(riba, Grupe.end());
}
