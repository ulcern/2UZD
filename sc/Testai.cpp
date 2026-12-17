//v2.0: Unit testai su Catch2 (meniu 9).
//CATCH_CONFIG_RUNNER: main() funkciją rašome patys, o Catch2 testus paleidžiame iš meniu.
#define CATCH_CONFIG_RUNNER
#include "catch2/catch.hpp"
#include "Studentas.h"
#include <sstream>

TEST_CASE("Default konstruktorius", "[konstruktorius]"){
    Studentas S;
    REQUIRE(S.vardas()=="");
    REQUIRE(S.pavarde()=="");
    REQUIRE(S.egzaminas()==0);
    REQUIRE(S.pazymiai().empty());
    REQUIRE(S.galutinis()==0.0);
}

TEST_CASE("Kopijavimo konstruktorius", "[kopijavimas]"){
    Studentas S("Jonas", "Jonaitis", {10, 9, 8}, 7);
    Studentas K(S);
    REQUIRE(K.vardas()=="Jonas");
    REQUIRE(K.pavarde()=="Jonaitis");
    REQUIRE(K.pazymiai()==S.pazymiai());
    REQUIRE(K.egzaminas()==7);
}

TEST_CASE("Kopijavimo priskyrimo operatorius", "[kopijavimas]"){
    Studentas S("Petras", "Petraitis", {7, 6, 5}, 9);
    Studentas K;
    K=S;
    REQUIRE(K.vardas()=="Petras");
    REQUIRE(K.pazymiai()==S.pazymiai());
    REQUIRE(K.galutinis()==S.galutinis());
}

TEST_CASE("Nuskaitymas is srauto ir galutinis balas", "[getteriai]"){
    std::stringstream ss("Ona Onaite 9 8 7 6"); //paskutinis skaicius - egzaminas
    Studentas S(ss);
    REQUIRE(S.vardas()=="Ona");
    REQUIRE(S.pavarde()=="Onaite");
    REQUIRE(S.egzaminas()==6);
    REQUIRE(S.pazymiai().size()==3);
    REQUIRE(S.galutinis()==Approx(0.4*8+0.6*6)); //vidurkis 8
    REQUIRE(S.mediana()==Approx(0.4*8+0.6*6));   //mediana 8
}

int Paleisti_testus(){
    std::cout<<"Testavimas su Catch2 testais"<<std::endl;
    return Catch::Session().run();
}
