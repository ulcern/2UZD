//Darbas su failais: generavimas, skaitymas, rašymas ir sugeneruotų failų dalijimas.
#pragma once
#include "Bibliotekos.h"
#include "Studentas.h"
#include "ivedimas.h" //Tikrinti_pabaiga
#include "skaiciavimai.h" //Rikiuoti, Strategija1-3

//Vieno failo testo laikai (sekundėmis).
//v1.1: perkelta iš Studentas.h, nes Studentas.h dabar skirtas tik Studentas klasei.
struct Laikai{
    double skaitymas=0;
    double rikiavimas=0;
    double dalijimas=0;
    double vargsiukai=0; //vargsiukų failo išvedimas
    double kietiakiai=0; //kietiakų failo išvedimas
};

void Generuoti_faila(int kiekis, int nd_sk); //sukuria studentai<kiekis>.txt su atsitiktiniais pažymiais

//v0.3: šablonas - studentai pridedami į vector arba list (push_back turi abu konteineriai).
template <typename Konteineris>
void Skaityti_faila(Konteineris &Grupe){
    string failo_vardas;
    std::ifstream F;
    //Jei failo nėra randam dar kartą arba grįžtam į meniu.
    while(true){
        cout<<"Iveskite failo varda (pvz.: kursiokai.txt studentai100000.txt, studentai10000.txt, studentai1000000.txt): ";
        cin>>failo_vardas;
        Tikrinti_pabaiga();
        F.open(failo_vardas);
        if(F)
            break;
        F.clear();
        int toliau;
        cout<<"Failo '"<<failo_vardas<<"' ,deja, nepavyko atidaryti. Bandyti dar karta (1) ar grizti i meniu (2)? ";
        while(!(cin>>toliau)||(toliau!=1&&toliau!=2)){
            Tikrinti_pabaiga();
            cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1 arba 2). Prasau bandykite dar karta: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        if(toliau==2)
            return;
    }

    string eilute;
    getline(F, eilute); //pirma eilute yra anstraste, todėl ją galima praleisti. 
    int nuskaityta=0;
    while(getline(F, eilute)){
        std::istringstream E(eilute);
        //v1.1: pirma viskas patikrinama vietiniuose kintamuosiuose, o Studentas sukuriamas tik iš teisingų duomenų.
        string vardas, pavarde;
        vector <int> paz;
        if(!(E>>vardas>>pavarde)) //tuscia eilute, todėl praleidziam
            continue;
        string zodis;
        while(E>>zodis){
            std::istringstream sk(zodis);
            int laikinas_paz;
            char liko;
            //tinka tik sveikasis skaicius nuo 1 iki 10 (duh)
            if(sk>>laikinas_paz&&!(sk>>liko)&&laikinas_paz>=1&&laikinas_paz<=10)
                paz.push_back(laikinas_paz);
            else
                cout<<vardas<<" "<<pavarde<<": netinkamas pazymys '"<<zodis<<"' praleistas."<<endl;
        }
        if(paz.empty()){
            cout<<vardas<<" "<<pavarde<<": nera pazymiu, studentas praleistas."<<endl;
            continue;
        }
        //paskutinis sk. eiluteje yra egzaminas, o likę nd
        int egz=paz.back();
        paz.pop_back();
        Grupe.push_back(Studentas(vardas, pavarde, paz, egz)); //laikinas objektas -> perkėlimo konstruktorius
        nuskaityta++;
    }
    F.close();
    cout<<"Is failo nuskaityta studentu: "<<nuskaityta<<endl;
}

//Skaito sugeneruotą failą, kurio vardas jau žinomas (nereikia klausti naudotojo).
//Sugeneruotuose failuose visi pažymiai teisingi, todėl skaičius skaitom tiesiai į int (greičiau nei kiekvieną žodį tikrinti).
template <typename Konteineris>
void Skaityti_sugeneruota(string failo_vardas, Konteineris &Grupe){
    std::ifstream F(failo_vardas);
    if(!F){
        cout<<"Failo "<<failo_vardas<<" nera. Pirma ji sugeneruokite (meniu 5)."<<endl;
        return;
    }
    string eilute;
    getline(F, eilute); //antraštė praleidžiama
    //v1.1: visą eilutės skaitymą ir galutinių balų skaičiavimą atlieka Studentas::readStudent.
    //Kol eilutės nuskaitomos sėkmingai, studentas pridedamas į konteinerį.
    Studentas Pirmas;
    while(Pirmas.readStudent(F))
        Grupe.push_back(Pirmas); //kopijavimo konstruktorius (kaip v1.0), kad struct ir class palyginimas būtų sąžiningas
    F.close();
}

//Rezultatai įkeliami į nurodytą failą (tokia pat lentelė kaip ekrane).
//v0.3: šablonas, todėl tinka ir vector, ir list.
//Ta pati funkcija naudojama rezultatai.txt, vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt failams.
template <typename Konteineris>
void Rasyti_faila(const Konteineris &Grupe, string spr, string failo_vardas){
    //Kaip pernai: visa lentelė pirma surašoma į buferį (atmintyje), o į failą įrašoma vienu kartu.
    //Taip failas neliečiamas po kiekvienos eilutės, todėl dideli failai įrašomi daug greičiau.
    std::stringstream B;
    if(spr=="vidurki"){
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
        for(int i=0; i<58; i++){
            B<<"-";
        }
    }
    else if(spr=="mediana"){
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<58; i++){
            B<<"-";
        }
    }
    else{ //abu
        B<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
        for(int i=0; i<76; i++){
            B<<"-";
        }
    }
    B<<endl;
    for(const auto &Past:Grupe){
        B<<setw(20)<<left<<Past.vardas()<<setw(20)<<left<<Past.pavarde();
        if(spr=="vidurki"||spr=="abu")
            B<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis();
        if(spr=="mediana"||spr=="abu")
            B<<setw(18)<<left<<fixed<<setprecision(2)<<Past.mediana();
        B<<endl;
    }
    std::ofstream R(failo_vardas);
    if(!R){
        cout<<"Nepavyko sukurti failo "<<failo_vardas<<endl;
        return;
    }
    R<<B.str(); //visas buferis į failą vienu kartu
    R.close();
    cout<<"Rezultatai irasyti i faila "<<failo_vardas<<endl;
}

//Vieno sugeneruoto failo testas (kaip pernai skaitymas_is_genruoto_failo + studentu_rusiavimas):
//nuskaitom, surikiuojam, padalinam ir išvedam į vargsiukai<kiekis>.txt ir kietiakiai<kiekis>.txt.
//Kiekvienas žingsnis matuojamas atskirai, laikai grąžinami struktūroje Laikai.
//Jei failo nėra, grąžinami nuliai (L.skaitymas==0).
//v0.3: šablonas - Konteineris yra vector<Studentas> arba list<Studentas>.
//Kviečiama taip: Testuoti_faila<vector <Studentas>>(kiekis, rikiuoti, strategija), nes tipo iš argumentų nustatyti negalima.
//v1.0: strategija - kuria strategija (1-3) dalijami studentai.
template <typename Konteineris>
Laikai Testuoti_faila(int kiekis, int rikiuoti, int strategija){
    using namespace std::chrono;
    Laikai L;
    string failo_vardas="studentai"+std::to_string(kiekis)+".txt";
    string k=std::to_string(kiekis);
    Konteineris Grupe, vargsiukai, kietiakiai;

    //1. duomenų nuskaitymas iš failo
    auto pradzia=high_resolution_clock::now();
    Skaityti_sugeneruota(failo_vardas, Grupe);
    double skaitymas=duration<double>(high_resolution_clock::now()-pradzia).count();
    if(Grupe.empty())
        return L; //failo nėra, todėl ir laikų nėra
    L.skaitymas=skaitymas;
    cout<<endl<<"Failo is "<<kiekis<<" irasu nuskaitymo laikas: "<<fixed<<setprecision(6)<<L.skaitymas<<" s"<<endl;
    cout<<"Duomenys nuskaityti is failo. Rastas studentu skaicius: "<<Grupe.size()<<endl;

    //2. rikiavimas pagal naudotojo pasirinktą parametrą (3 - nerikiuojam)
    pradzia=high_resolution_clock::now();
    Rikiuoti(Grupe, rikiuoti);
    L.rikiavimas=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu rikiavimo laikas: "<<fixed<<setprecision(6)<<L.rikiavimas<<" s"<<endl;

    //3. studentų dalijimas į dvi grupes pasirinkta strategija
    pradzia=high_resolution_clock::now();
    if(strategija==1)
        Strategija1(Grupe, vargsiukai, kietiakiai);
    else if(strategija==2)
        Strategija2(Grupe, vargsiukai, rikiuoti);
    else
        Strategija3(Grupe, vargsiukai);
    L.dalijimas=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu dalijimo i dvi grupes laikas ("<<strategija<<" strategija): "<<fixed<<setprecision(6)<<L.dalijimas<<" s"<<endl;

    //Atminties palyginimas: 1 strategija - kiekvienas studentas laikomas 2 kartus (Grupe + viena grupė),
    //kitos strategijos - 1 kartą (Grupe liko kietiakiai + vargsiukai).
    cout<<"Studentu objektu atmintyje po dalijimo: "<<Grupe.size()+vargsiukai.size()+kietiakiai.size()<<endl;

    //Po 2-3 strategijų Grupe lieka tik kietiakiai, todėl jie tiesiog perkeliami (swap - O(1), nieko nekopijuoja).
    if(strategija!=1)
        kietiakiai.swap(Grupe);

    //4. vargsiukų išvedimas į failą
    pradzia=high_resolution_clock::now();
    Rasyti_faila(vargsiukai, "vidurki", "vargsiukai"+k+".txt");
    L.vargsiukai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i vargsiuku faila laikas: "<<fixed<<setprecision(6)<<L.vargsiukai<<" s"<<endl;

    //5. kietiakių išvedimas į failą
    pradzia=high_resolution_clock::now();
    Rasyti_faila(kietiakiai, "vidurki", "kietiakiai"+k+".txt");
    L.kietiakiai=duration<double>(high_resolution_clock::now()-pradzia).count();
    cout<<kiekis<<" irasu irasymo i kietiaku faila laikas: "<<fixed<<setprecision(6)<<L.kietiakiai<<" s"<<endl;

    cout<<"Vargsiukai (<5.0): "<<vargsiukai.size()<<", kietiakiai (>=5.0): "<<kietiakiai.size()<<endl;
    cout<<kiekis<<" irasu testo laikas: "<<fixed<<setprecision(6)<<L.skaitymas+L.rikiavimas+L.dalijimas+L.vargsiukai+L.kietiakiai<<" s"<<endl;
    return L;
}
