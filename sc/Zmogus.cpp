//v1.5: Zmogus klasės realizacija.
#include "Zmogus.h"
#include <utility> //std::move

Zmogus::Zmogus() {}

Zmogus::Zmogus(const std::string &vardas, const std::string &pavarde)
    : vardas_(vardas), pavarde_(pavarde) {}

//kopijavimo konstruktorius
Zmogus::Zmogus(const Zmogus &kitas)
    : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_) {
    if(pranesimai) std::cout<<"Kopijavimo konstruktorius iskviestas zmogui "<<vardas_<<" "<<pavarde_<<std::endl;
}

//perkėlimo konstruktorius: string perkeliami, kitas lieka tuščias
Zmogus::Zmogus(Zmogus &&kitas) noexcept
    : vardas_(std::move(kitas.vardas_)), pavarde_(std::move(kitas.pavarde_)) {
    if(pranesimai) std::cout<<"Perkelimo konstruktorius iskviestas zmogui "<<vardas_<<" "<<pavarde_<<std::endl;
}

//kopijavimo priskyrimas
Zmogus &Zmogus::operator=(const Zmogus &kitas){
    if(this!=&kitas){
        vardas_=kitas.vardas_;
        pavarde_=kitas.pavarde_;
        if(pranesimai) std::cout<<"Kopijavimo priskyrimo operatorius iskviestas zmogui "<<vardas_<<" "<<pavarde_<<std::endl;
    }
    return *this;
}

//perkėlimo priskyrimas
Zmogus &Zmogus::operator=(Zmogus &&kitas) noexcept{
    if(this!=&kitas){
        vardas_=std::move(kitas.vardas_);
        pavarde_=std::move(kitas.pavarde_);
        if(pranesimai) std::cout<<"Perkelimo priskyrimo operatorius iskviestas zmogui "<<vardas_<<" "<<pavarde_<<std::endl;
    }
    return *this;
}

//Virtualus destruktorius vis tiek turi turėti realizaciją, nes jį iškviečia Studentas destruktorius   
Zmogus::~Zmogus(){
    if(pranesimai) std::cout<<"Destruktorius iskviestas zmogui "<<vardas_<<" "<<pavarde_<<std::endl;
}
