//v1.1: Studentas klasės realizacija ir funkcijos, kurios dirba su Studentas objektais.
#include "Studentas.h"
#include <algorithm> //sort
#include <sstream> //istringstream eilutei skaidyti
#include <iomanip> //setw, setprecision
#include <random> //generuotiAtsitiktinai
#include <limits> //numeric_limits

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
    : Zmogus(vardas, pavarde), paz_(paz), egz_(egz), galutinis_(0.0), mediana_(0.0) { //v1.5: vardą ir pavardę nustato Zmogus konstruktorius
    skaiciuoti_galutinius();
}

//konstruktorius iš srauto: kreipiasi į readStudent
Studentas::Studentas(std::istream &is) : egz_(0), galutinis_(0.0), mediana_(0.0) {
    readStudent(is);
}

//kopijavimo konstruktorius: naujas objektas - tiksli kito kopija (string ir vector kopijuoja savo duomenis)
//v1.5: Zmogus dalį (vardą, pavardę) nukopijuoja Zmogus kopijavimo konstruktorius.
Studentas::Studentas(const Studentas &kitas)
    : Zmogus(kitas), paz_(kitas.paz_),
      egz_(kitas.egz_), galutinis_(kitas.galutinis_), mediana_(kitas.mediana_) {
    if(pranesimai) std::cout<<"Kopijavimo konstruktorius iskviestas studentui "<<vardas_<<" "<<pavarde_<<std::endl; //v1.5
}

//perkėlimo konstruktorius
Studentas::Studentas(Studentas &&kitas) noexcept
    : Zmogus(std::move(kitas)), paz_(std::move(kitas.paz_)), //v1.5: Zmogus perkelia tik savo dalį, todėl paz_ dar galima perkelti
      egz_(kitas.egz_), galutinis_(kitas.galutinis_), mediana_(kitas.mediana_) {
    kitas.egz_=0;
    kitas.galutinis_=0.0;
    kitas.mediana_=0.0;
    if(pranesimai) std::cout<<"Perkelimo konstruktorius iskviestas studentui "<<vardas_<<" "<<pavarde_<<std::endl; //v1.5
}

//kopijavimo priskyrimas: S1=S2;
Studentas &Studentas::operator=(const Studentas &kitas){
    if(this!=&kitas){ //apsauga nuo S=S
        Zmogus::operator=(kitas); //v1.5: vardą ir pavardę priskiria Zmogus
        paz_=kitas.paz_;
        egz_=kitas.egz_;
        galutinis_=kitas.galutinis_;
        mediana_=kitas.mediana_;
        if(pranesimai) std::cout<<"Kopijavimo priskyrimo operatorius iskviestas studentui "<<vardas_<<" "<<pavarde_<<std::endl; //v1.5
    }
    return *this;
}

//perkėlimo priskyrimas: S1=std::move(S2);
Studentas &Studentas::operator=(Studentas &&kitas) noexcept{
    if(this!=&kitas){
        Zmogus::operator=(std::move(kitas)); //v1.5: Zmogus perkelia vardą ir pavardę
        paz_=std::move(kitas.paz_);
        egz_=kitas.egz_;
        galutinis_=kitas.galutinis_;
        mediana_=kitas.mediana_;
        kitas.egz_=0;
        kitas.galutinis_=0.0;
        kitas.mediana_=0.0;
        if(pranesimai) std::cout<<"Perkelimo priskyrimo operatorius iskviestas studentui "<<vardas_<<" "<<pavarde_<<std::endl; //v1.5
    }
    return *this;
}

//destruktorius: string ir vector atmintį atlaisvina patys, todėl ranka nieko trinti nereikia.
//paz_.clear() parodo, kad studento duomenys sunaikinami kartu su objektu.
Studentas::~Studentas(){
    if(pranesimai) std::cout<<"Destruktorius iskviestas studentui "<<vardas_<<" "<<pavarde_<<std::endl; //v1.5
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


//v1.2: skaičius nuo min iki max iš klaviatūros. Neteisingai įvedus klausiama iš naujo. false - įvestis baigėsi (EOF).
static bool Skaityti_skaiciu(std::istream &is, int min, int max, int &rez){
    while(!(is>>rez)||rez<min||rez>max){
        if(is.eof())
            return false;
        std::cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo "<<min<<" iki "<<max<<"). Bandykite dar karta: ";
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return true;
}

//v1.2: įvedimas ranka. Objektas pakeičiamas tik tada, kai viskas įvesta.
std::istream &Studentas::ivestiRanka(std::istream &is){
    std::string vardas, pavarde;
    std::vector<int> paz;
    int laikinas_paz, egz;
    std::cout<<"Vardas: ";
    if(!(is>>vardas)) return is;
    std::cout<<"Pavarde: ";
    if(!(is>>pavarde)) return is;
    std::cout<<"Iveskite namu darbu pazymius (1-10). Noredami baigti, iveskite 0."<<std::endl;
    while(true){
        std::cout<<"Pazymys nr. "<<paz.size()+1<<": ";
        if(!Skaityti_skaiciu(is, 0, 10, laikinas_paz)) return is;
        if(laikinas_paz==0)
            break;
        paz.push_back(laikinas_paz);
    }
    std::cout<<"Egzamino pazymys: ";
    if(!Skaityti_skaiciu(is, 1, 10, egz)) return is;
    vardas_=std::move(vardas);
    pavarde_=std::move(pavarde);
    paz_=std::move(paz);
    egz_=egz;
    skaiciuoti_galutinius();
    return is;
}

//v1.2: vardas ir pavardė įvedami, o 0-20 nd ir egzaminas sugeneruojami.
std::istream &Studentas::generuotiAtsitiktinai(std::istream &is){
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> kiek(0, 20), pazymys(1, 10);
    std::string vardas, pavarde;
    std::cout<<"Vardas: ";
    if(!(is>>vardas)) return is;
    std::cout<<"Pavarde: ";
    if(!(is>>pavarde)) return is;
    vardas_=std::move(vardas);
    pavarde_=std::move(pavarde);
    paz_.assign(kiek(gen), 0);
    for(int &p:paz_)
        p=pazymys(gen);
    egz_=pazymys(gen);
    skaiciuoti_galutinius();
    return is;
}

//v1.2: "Vardas Pavarde nd1 nd2 ... egz"
std::ostream &Studentas::writeStudent(std::ostream &os) const{
    os<<vardas_<<" "<<pavarde_;
    for(int p:paz_)
        os<<" "<<p;
    os<<" "<<egz_;
    return os;
}

//v1.5: išvedimas į ekraną (vardas, pavardė, nd, egzaminas, galutiniai balai)
std::ostream &Studentas::spausdinti(std::ostream &os) const{
    os<<std::setw(15)<<std::left<<vardas_<<std::setw(15)<<std::left<<pavarde_<<"ND:";
    for(int p:paz_)
        os<<" "<<p;
    os<<" | Egz: "<<egz_<<std::fixed<<std::setprecision(2)
      <<" | Galutinis (Vid.): "<<galutinis_<<" | Galutinis (Med.): "<<mediana_;
    return os;
}


//ne nario funkcijos

//v1.2: jei srautas yra std::cin - klaviatūra (ranka arba sugeneruoti), kitaip (failas) - readStudent.
std::istream &operator>>(std::istream &is, Studentas &S){
    if(&is!=&std::cin)
        return S.readStudent(is);
    std::cout<<"Pazymius vesti ranka (1) ar sugeneruoti (2)? ";
    int budas;
    if(!Skaityti_skaiciu(is, 1, 2, budas))
        return is;
    if(budas==1)
        return S.ivestiRanka(is);
    return S.generuotiAtsitiktinai(is);
}

//v1.2: jei srautas yra std::cout - ekranui, kitaip (failas) - formatas, kurį vėl galima nuskaityti su >>.
std::ostream &operator<<(std::ostream &os, const Studentas &S){
    if(&os!=&std::cout)
        return S.writeStudent(os);
    return S.spausdinti(os); //v1.5: ekrano formatas perkeltas į spausdinti()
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
