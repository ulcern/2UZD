//v1.1: Studentas klasės realizacija ir funkcijos, kurios dirba su Studentas objektais.
#include "Studentas.h"
#include <algorithm> //sort
#include <sstream> //istringstream eilutei skaidyti
#include <iomanip> //setw, setprecision

//Galutinio balo funkcijos

double Vidurkis(const std::vector<int> &paz){
    if(paz.empty())
        return 0.0;
    int sum=0;
    for(int p:paz)
        sum+=p;
    return double(sum)/double(paz.size());
}

//Pažymiai perduodami const nuoroda, o viduje nukopijuojami, todėl studento tikri pažymiai nesurikiuojami.
double Mediana(const std::vector<int> &paz){
    if(paz.empty())
        return 0.0;
    std::vector<int> kopija=paz;
    std::sort(kopija.begin(), kopija.end());
    size_t n=kopija.size();
    if(n%2==0)
        return (kopija[n/2-1]+kopija[n/2])/2.0;
    return kopija[n/2];
}



//Konstruktoriai: default konstruktorius: tuščias studentas, bet visi skaičiai apibrėžti.
Studentas::Studentas() : egz_(0), galutinis_(0.0), mediana_(0.0) {}

Studentas::Studentas(const std::string &vardas, const std::string &pavarde, const std::vector<int> &paz, int egz)
    : vardas_(vardas), pavarde_(pavarde), paz_(paz), egz_(egz), galutinis_(0.0), mediana_(0.0) {
    skaiciuoti_galutinius();
}

//konstruktorius iš srauto: kreipiasi į readStudent
Studentas::Studentas(std::istream &is) : egz_(0), galutinis_(0.0), mediana_(0.0) {
    readStudent(is);
}

//kopijavimo konstruktorius: naujas objektas - tiksli kito kopija (string ir vector kopijuoja savo duomenis)
Studentas::Studentas(const Studentas &kitas)
    : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_), paz_(kitas.paz_),
      egz_(kitas.egz_), galutinis_(kitas.galutinis_), mediana_(kitas.mediana_) {}

//perkėlimo konstruktorius
Studentas::Studentas(Studentas &&kitas) noexcept
    : vardas_(std::move(kitas.vardas_)), pavarde_(std::move(kitas.pavarde_)), paz_(std::move(kitas.paz_)),
      egz_(kitas.egz_), galutinis_(kitas.galutinis_), mediana_(kitas.mediana_) {
    kitas.egz_=0;
    kitas.galutinis_=0.0;
    kitas.mediana_=0.0;
}

//kopijavimo priskyrimas: S1=S2;
Studentas &Studentas::operator=(const Studentas &kitas){
    if(this!=&kitas){ //apsauga nuo S=S
        vardas_=kitas.vardas_;
        pavarde_=kitas.pavarde_;
        paz_=kitas.paz_;
        egz_=kitas.egz_;
        galutinis_=kitas.galutinis_;
        mediana_=kitas.mediana_;
    }
    return *this;
}

//perkėlimo priskyrimas: S1=std::move(S2);
Studentas &Studentas::operator=(Studentas &&kitas) noexcept{
    if(this!=&kitas){
        vardas_=std::move(kitas.vardas_);
        pavarde_=std::move(kitas.pavarde_);
        paz_=std::move(kitas.paz_);
        egz_=kitas.egz_;
        galutinis_=kitas.galutinis_;
        mediana_=kitas.mediana_;
        kitas.egz_=0;
        kitas.galutinis_=0.0;
        kitas.mediana_=0.0;
    }
    return *this;
}

//destruktorius: string ir vector atmintį atlaisvina patys, todėl ranka nieko trinti nereikia.
//paz_.clear() parodo, kad studento duomenys sunaikinami kartu su objektu.
Studentas::~Studentas(){
    paz_.clear();
}


//nario funkcijos
void Studentas::skaiciuoti_galutinius(){
    galutinis_=galBalas(Vidurkis);
    mediana_=galBalas(Mediana);
}

double Studentas::galBalas(double (*nd_balas)(const std::vector<int> &)) const{
    if(paz_.empty()) //nėra nd - skaičiuojamas tik egzaminas (kaip iki v1.0)
        return egz_*0.6;
    return nd_balas(paz_)*0.4+egz_*0.6;
}

//Paremta v1.0 Skaityti_sugeneruota funkcijos ciklo viduriu: eilutė -> vardas, pavardė, skaičiai, paskutinis - egzaminas.
std::istream &Studentas::readStudent(std::istream &is){
    std::string eilute;
    while(std::getline(is, eilute)){
        std::istringstream E(eilute);
        std::string vardas, pavarde;
        if(!(E>>vardas>>pavarde)) //tuščia eilutė : praleidžiam
            continue;
        std::vector<int> paz;
        int laikinas_paz;
        while(E>>laikinas_paz)
            paz.push_back(laikinas_paz);
        if(paz.empty()) //nėra pažymių : praleidžiam
            continue;
        //Objektas keičiamas tik tada, kai visa eilutė nuskaityta sėkmingai.
        vardas_=std::move(vardas);
        pavarde_=std::move(pavarde);
        egz_=paz.back(); //paskutinis sk. eilutėje yra egzaminas, o likę nd
        paz.pop_back();
        paz_=std::move(paz);
        skaiciuoti_galutinius();
        return is;
    }
    return is; //failas baigėsi: getline nustatė fail() būseną, todėl while(S.readStudent(F)) sustos
}


//ne nario funkcijos

std::istream &operator>>(std::istream &is, Studentas &S){
    return S.readStudent(is);
}

std::ostream &operator<<(std::ostream &os, const Studentas &S){
    os<<std::setw(20)<<std::left<<S.vardas()<<std::setw(20)<<std::left<<S.pavarde()
      <<std::fixed<<std::setprecision(2)<<S.galutinis();
    return os;
}

//sort naudoja šias funkcijas 2 stud. palyginti: true, jei a turi eiti prieš b.
//Jei vardai vienodi, lyginamos pavardės (ir atvirkščiai).
bool Pagal_varda(const Studentas &a, const Studentas &b){
    if(a.vardas()!=b.vardas())
        return a.vardas()<b.vardas();
    return a.pavarde()<b.pavarde();
}

bool Pagal_pavarde(const Studentas &a, const Studentas &b){
    if(a.pavarde()!=b.pavarde())
        return a.pavarde()<b.pavarde();
    return a.vardas()<b.vardas();
}

//Rikiuojama didėjimo tvarka pagal galutinį balą (vidurkį): mažiausias balas pirmas.
bool Pagal_galutini(const Studentas &a, const Studentas &b){
    return a.galutinis()<b.galutinis();
}

//v1.0: 2 strategijai. true, jei a balas didesnis: geriausi studentai pradžioje, vargsiukai gale.
bool Pagal_galutini_mazejant(const Studentas &a, const Studentas &b){
    return a.galutinis()>b.galutinis();
}
