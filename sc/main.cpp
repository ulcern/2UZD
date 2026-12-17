//Kodas rašytas su Visual Studio Code programa.
//Lietuvių kalba naudojama tik komentarams, nes nenoriu, kad netyčia kodas užlūžtų.

//Kai testuoju ar kodas veikia:
//Kai per vs studio pasileidžiu terminalą darau g++ --version
//einu darau open ir select folder, kur kodas yra ir tada darau šitaip:

//v1.1-v1.2 (iš projekto aplanko):
//g++ -std=c++17 -O2 -Wall -IInclude sc/main.cpp sc/Studentas.cpp sc/ivedimas.cpp sc/skaiciavimai.cpp sc/failai.cpp -o studentai.exe; .\studentai.exe
//v1.5 (pridėtas Zmogus.cpp):
//g++ -std=c++17 -O2 -Wall -IInclude sc/main.cpp sc/Zmogus.cpp sc/Studentas.cpp sc/ivedimas.cpp sc/skaiciavimai.cpp sc/failai.cpp -o studentai.exe; .\studentai.exe
//v2.0 (pridėti Catch2 testai):
//g++ -std=c++17 -O2 -Wall -IInclude sc/main.cpp sc/Zmogus.cpp sc/Studentas.cpp sc/ivedimas.cpp sc/skaiciavimai.cpp sc/failai.cpp sc/Testai.cpp -o studentai.exe; .\studentai.exe
//arba tiesiog run.bat (CMake)

// .\studentai.exe


#include "Bibliotekos.h"
#include "Studentas.h"
#include "ivedimas.h"
#include "skaiciavimai.h"
#include "failai.h"
#include "Zmogus.h" //v1.5
#include <type_traits> //v1.5: is_abstract, is_base_of

int Paleisti_testus(); //v2.0: Catch2 unit testai (sc/Testai.cpp)

//v1.2: "Rule of three" metodų ir perdengtų >> << operatorių tikrinimas (meniu 7).
void Tikrinti_metodus(){
    //1. Įvestis klaviatūra (cin>>S: ranka arba sugeneruoti) ir išvestis į ekraną (cout<<S)
    Studentas s1, s3;
    cout<<"Iveskite pirmo studento duomenis (s1):"<<endl;
    if(!(cin>>s1)) Tikrinti_pabaiga();
    cout<<"Iveskite antro studento duomenis (s3):"<<endl;
    if(!(cin>>s3)) Tikrinti_pabaiga();
    cout<<endl<<"s1: "<<s1<<endl<<"s3: "<<s3<<endl;

    //2. Išvestis į failą (F<<S) ir įvestis iš failo (F>>S)
    {
        std::ofstream F("isvestis.txt");
        F<<s1<<'\n'<<s3<<'\n';
    }
    cout<<endl<<"s1 ir s3 irasyti i isvestis.txt (F<<S). Nuskaityta is failo (F>>S):"<<endl;
    std::ifstream F("isvestis.txt");
    Studentas S;
    while(F>>S)
        cout<<S<<endl;

    //3. Kopijavimo konstruktorius
    Studentas s2(s1);
    cout<<endl<<"Kopijavimo konstruktorius s2(s1):"<<endl<<"s2: "<<s2<<endl;
    cout<<"s1 pazymiu adresas: "<<s1.pazymiai().data()<<", s2 pazymiu adresas: "<<s2.pazymiai().data()<<" (skirtingi - atskira kopija)"<<endl;

    //4. Kopijavimo priskyrimo operatorius
    s3=s1;
    cout<<endl<<"Kopijavimo priskyrimas s3=s1:"<<endl<<"s3: "<<s3<<endl;

    //5. Perkėlimo konstruktorius ir perkėlimo priskyrimas
    Studentas s4(std::move(s2));
    cout<<endl<<"Perkelimo konstruktorius s4(std::move(s2)):"<<endl<<"s4: "<<s4<<endl<<"s2: "<<s2<<" (tuscias)"<<endl;
    s2=std::move(s4);
    cout<<"Perkelimo priskyrimas s2=std::move(s4):"<<endl<<"s2: "<<s2<<endl<<"s4: "<<s4<<" (tuscias)"<<endl;

    //6. Destruktorius
    {
        Studentas s5(s1);
        cout<<endl<<"s5 bloko viduje: "<<s5<<endl;
    } //čia kviečiamas s5 destruktorius
    cout<<"Bloko pabaiga - s5 destruktorius iskviestas automatiskai."<<endl;
}

//v1.5: abstrakčios Zmogus klasės tikrinimas (meniu 8).
void Tikrinti_zmogu(){
    //Zmogus objekto sukurti negalima. Atkomentavus eilutę žemiau, programa nesikompiliuoja:
    //"cannot declare variable 'z' to be of abstract type 'Zmogus'" (nes Zmogus turi grynai virtualių funkcijų).
    //Zmogus z;
    //static_assert tikrina kompiliavimo metu: jei sąlyga netenkinama, programa nesikompiliuoja.
    static_assert(std::is_abstract<Zmogus>::value, "Zmogus turi buti abstrakti klase");
    static_assert(std::is_base_of<Zmogus, Studentas>::value, "Studentas turi buti isvestine is Zmogus");
    cout<<endl<<"Zmogus yra abstrakti klase: taip (Zmogus objekto sukurti negalima)"<<endl;
    cout<<"Studentas isvestine is Zmogus: taip"<<endl;
    cout<<"Rule of three su Studentas - zr. meniu 7"<<endl;
}

//v0.3: visa programa (meniu) yra šablonas. Konteineris yra vector<Studentas> arba list<Studentas>,
//todėl tas pats kodas veikia su abiem konteineriais. konteinerio_pav - "vector" arba "list" (tik išvedimui).
template <typename Konteineris>
void Programa(string konteinerio_pav)
{
    Konteineris Grupe;
    int meniu;
    while(true){
        cout<<endl<<"MENIU ("<<konteinerio_pav<<", ivesta studentu: "<<Grupe.size()<<")"<<endl;
        cout<<"1 - ivesti studenta (pazymius rasyti ranka)"<<endl;
        cout<<"2 - ivesti studenta (pazymius sugeneruoti)"<<endl;
        cout<<"3 - nuskaityti studentus is failo"<<endl;
        cout<<"4 - baigti ir parodyti rezultatus"<<endl;
        cout<<"5 - sugeneruoti studentu faila"<<endl;
        cout<<"6 - padalinti sugeneruotus failus i vargsiukus ir kietiakius"<<endl;
        cout<<"7 - Rule of three ir >> << operatoriu tikrinimas"<<endl; //v1.2
        cout<<"8 - abstrakcios Zmogus klases tikrinimas"<<endl; //v1.5
        cout<<"9 - unit testai (Catch2)"<<endl; //v2.0
        cout<<"Pasirinkimas: ";
        while(!(cin>>meniu)||meniu<1||meniu>9){
            Tikrinti_pabaiga();
            cout<<"Skaicius neteisingai ivestas (galima ivesti tik nuo 1 iki 9). Prasau bandykite dar karta: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        if(meniu==1||meniu==2){
            if(meniu==1)
                Grupe.push_back(Stud_iv());
            else
                Grupe.push_back(Stud_iv_atsitiktinai());
            //v0.3: šalia studento duomenų parodomas adresas, kur objektas saugomas atmintyje.
            //Grupe.back() - ką tik pridėtas studentas, & - jo adresas.
            const Studentas &S=Grupe.back();
            cout<<S.vardas()<<" "<<S.pavarde()<<", galutinis (vid.): "<<fixed<<setprecision(2)<<S.galutinis()
                <<", objekto adresas atmintyje ("<<konteinerio_pav<<"): "<<&S<<endl;
        }
        else if(meniu==7){ //v1.2: vietoj adresų išvedimo
            Zmogus::pranesimai=true; //v1.5: rodomi kopijavimo, perkėlimo ir destruktoriaus pranešimai
            Tikrinti_metodus();
            Zmogus::pranesimai=false;
        }
        else if(meniu==8) //v1.5
            Tikrinti_zmogu();
        else if(meniu==9){ //v2.0
            Zmogus::pranesimai=true; //matosi, kada kviečiami kopijavimo metodai ir destruktoriai
            Paleisti_testus();
            Zmogus::pranesimai=false;
        }
        else if(meniu==3)
            Skaityti_faila(Grupe);
        else if(meniu==5){
            int kiekis, nd_sk;
            cout<<"Kiek studentu duomenu sugeneruoti? Iveskite skaiciu: 1000, 10000, 100000, 1000000, 10000000. Taip pat gali ivesti 0, jei nori sukurti visus 5 failus is karto : ";
            //tinka tik 0 arba 1000, 10000, 100000, 1000000, 10000000
            while(!(cin>>kiekis)||(kiekis!=0&&kiekis!=1000&&kiekis!=10000&&kiekis!=100000&&kiekis!=1000000&&kiekis!=10000000)){
                Tikrinti_pabaiga();
                cout<<"Problema! Uzduotis praso, kad butu sugeneruoti failai su 1000, 10000, 100000, 1000000 arba 10000000 irasu. Pasirink ir ivesk viena is siu skaiciu (arba 0, jeigu nori, kad visi 5 failai butu sukurti is karto). Aciu:) ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            cout<<"Kiek namu darbu pazymiu kiekvienam studentui (1-20)? ";
            while(!(cin>>nd_sk)||nd_sk<1||nd_sk>20){
                Tikrinti_pabaiga();
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik nuo 1 iki 20). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            if(kiekis==0){ //visi 5 failai iš eilės, su tuo paciu nd skaiciumi
                int dydziai[]={1000, 10000, 100000, 1000000, 10000000};
                for(int d:dydziai)
                    Generuoti_faila(d, nd_sk);
            }
            else
                Generuoti_faila(kiekis, nd_sk);
        }
        else if(meniu==6){
            int kiekis, rikiuoti;
            cout<<"Kuri faila padalinti? Iveskite 1000, 10000, 100000, 1000000, 10000000 arba 0, jei norite padalinti visus 5 failus: ";
            while(!(cin>>kiekis)||(kiekis!=0&&kiekis!=1000&&kiekis!=10000&&kiekis!=100000&&kiekis!=1000000&&kiekis!=10000000)){
                Tikrinti_pabaiga();
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik 0, 1000, 10000, 100000, 1000000 arba 10000000). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            cout<<"Ar rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? ";
            while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>4){
                Tikrinti_pabaiga();
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2, 3 arba 4). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            //v1.0: dalijimo strategijos pasirinkimas
            int strategija;
            cout<<"Kuria strategija dalinti?"<<endl;
            cout<<"1 - kopijuoti i du naujus konteinerius (vargsiukai ir kietiakiai)"<<endl;
            cout<<"2 - surikiuoti pagal bala, vargsiukus perkelti i nauja konteineri ir istrinti is galo"<<endl;
            cout<<"3 - efektyvi: std::stable_partition + vienas erase"<<endl;
            cout<<"Pasirinkimas: ";
            while(!(cin>>strategija)||strategija<1||strategija>3){
                Tikrinti_pabaiga();
                cout<<"Skaicius neteisingai ivestas (galima ivesti tik nuo 1 iki 3). Prasau bandykite dar karta: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
            }
            //Kaip pernai: parametras klausiamas tik kartą, o tada failai testuojami KARTAI kartų be jokių klausimų.
            //Testuojama tik su jau sukurtais failais (meniu 5), todėl kiekvieną kartą duomenys tie patys.
            const int KARTAI=3;
            vector <int> dydziai;
            if(kiekis==0) //visi 5 failai iš eilės
                dydziai={1000, 10000, 100000, 1000000, 10000000};
            else
                dydziai={kiekis};
            vector <Laikai> sumos(dydziai.size()); //kiekvienam failui sudedami visų kartų laikai
            for(int k=0; k<KARTAI; k++){
                cout<<endl<<k+1<<" iteracija:"<<endl;
                for(size_t i=0; i<dydziai.size(); i++){
                    Laikai L=Testuoti_faila<Konteineris>(dydziai[i], rikiuoti, strategija);
                    sumos[i].skaitymas+=L.skaitymas;
                    sumos[i].rikiavimas+=L.rikiavimas;
                    sumos[i].dalijimas+=L.dalijimas;
                    sumos[i].vargsiukai+=L.vargsiukai;
                    sumos[i].kietiakiai+=L.kietiakiai;
                }
            }
            //Vidurkių lentelė pirma surašoma į buferį T, tada parodoma ekrane ir įrašoma į testavimo_rezultatai.txt
            //(kaip pernai Testavimas.txt - lieka testavimo įrodymas ir lengva perkelti į README.md).
            std::stringstream T;
            T<<"VIDURKIAI IS "<<KARTAI<<" ITERACIJU (s), konteineris: "<<konteinerio_pav<<", rikiavimo pasirinkimas: "<<rikiuoti<<", strategija: "<<strategija<<endl;
            T<<setw(12)<<left<<"Irasu"<<setw(12)<<left<<"Skaitymas"<<setw(12)<<left<<"Rikiavimas"<<setw(12)<<left<<"Dalijimas"
             <<setw(14)<<left<<"Vargsiukai"<<setw(14)<<left<<"Kietiakiai"<<"Is viso"<<endl;
            for(size_t i=0; i<dydziai.size(); i++){
                Laikai &S=sumos[i];
                if(S.skaitymas==0){ //failas nebuvo rastas
                    T<<setw(12)<<left<<dydziai[i]<<"failas nerastas"<<endl;
                    continue;
                }
                double viso=S.skaitymas+S.rikiavimas+S.dalijimas+S.vargsiukai+S.kietiakiai;
                T<<fixed<<setprecision(6)<<setw(12)<<left<<dydziai[i]<<setw(12)<<left<<S.skaitymas/KARTAI<<setw(12)<<left<<S.rikiavimas/KARTAI
                 <<setw(12)<<left<<S.dalijimas/KARTAI<<setw(14)<<left<<S.vargsiukai/KARTAI<<setw(14)<<left<<S.kietiakiai/KARTAI<<viso/KARTAI<<endl;
            }
            cout<<endl<<T.str();
            //v0.3: vector ir list rezultatai rašomi į tą patį failą testavimo_rezultatai.txt.
            //std::ios::app - nauja lentelė pridedama failo gale, todėl ankstesni rezultatai neištrinami.
            //Lentelės antraštėje parašyta, kuris konteineris (vector ar list) buvo naudotas.
            std::ofstream R("testavimo_rezultatai.txt", std::ios::app);
            if(R){
                R<<T.str()<<endl;
                R.close();
                cout<<"Vidurkiai prideti i faila testavimo_rezultatai.txt"<<endl;
            }
            else
                cout<<"Nepavyko atidaryti failo testavimo_rezultatai.txt"<<endl;
        }
        else
            break;
    }
    if(Grupe.empty()){
        cout<<"Nebuvo ivesta nei vieno studento."<<endl;
        return;
    }
    string spr; //pasirinkimas: vidurki, mediana arba abu
    cout<<"Ka man isvesti: galutini vidurki/mediana/abu? ";
    cin>>spr;
    Tikrinti_pabaiga();
    while(spr!="vidurki"&&spr!="mediana"&&spr!="abu"){
        cout<<"Duomuo neteisingai ivestas (galima pasirinkti tik: vidurki, mediana arba abu). Prasau bandykite dar karta: ";
        cin>>spr;
        Tikrinti_pabaiga();
    }
    int rikiuoti;
    cout<<"Ar man rikiuoti studentus pagal vardus (1), pavardes (2), nerikiuoti (3), galutini bala (4)? ";
    while(!(cin>>rikiuoti)||rikiuoti<1||rikiuoti>4){
        Tikrinti_pabaiga();
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2, 3 arba 4). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    Rikiuoti(Grupe, rikiuoti);
    //3 reiškia nerikiuojam, todėl studentai lieka tokia tvarka, kokia buvo įvesti
    int kur; //ką daryti su gautais rezultatais
    cout<<"Ka daryti su gautais rezultatais? Parodyti ekrane (1), sukurti faila rezultatai.txt (2), abu (3): ";
    while(!(cin>>kur)||kur<1||kur>3){
        Tikrinti_pabaiga();
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1, 2 arba 3). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    if(kur==1||kur==3){ //rodom ekrane
        if(spr=="vidurki"){
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<endl;
            for(int i=0; i<50; i++){
                cout<<"-";
            }
        }
        else if(spr=="mediana"){
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
            for(int i=0; i<50; i++){
                cout<<"-";
            }
        }
        else{ //abu
            cout<<setw(20)<<left<<"Vardas"<<setw(20)<<left<<"Pavarde"<<setw(18)<<left<<"Galutinis (Vid.)"<<setw(18)<<left<<"Galutinis (Med.)"<<endl;
            for(int i=0; i<68; i++){
                cout<<"-";
            }
        }
        cout<<endl;
        for(const auto &Past:Grupe){
            cout<<setw(20)<<left<<Past.vardas()<<setw(20)<<left<<Past.pavarde();
            if(spr=="vidurki"||spr=="abu")
                cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.galutinis();
            if(spr=="mediana"||spr=="abu")
                cout<<setw(18)<<left<<fixed<<setprecision(2)<<Past.mediana();
            cout<<endl;
        }
    }
    if(kur==2||kur==3) //irasom i faila
        Rasyti_faila(Grupe, spr, "rezultatai.txt"); //tie patys rezultatai įrašomi ir į failą

    //Studentų dalijimas į vargsiukus ir kietiakius daromas tik per meniu 6.
}

int main()
{
    //v0.3: naudotojas pasirenka konteinerį, ir visa programa veikia su juo.
    int konteineris;
    cout<<"Kuri konteineri naudoti: vector (1) ar list (2)? ";
    while(!(cin>>konteineris)||(konteineris!=1&&konteineris!=2)){
        Tikrinti_pabaiga();
        cout<<"Skaicius neteisingai ivestas (galima ivesti tik 1 arba 2). Prasau bandykite dar karta: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    if(konteineris==1)
        Programa<vector <Studentas>>("vector");
    else
        Programa<list <Studentas>>("list");
    return 0;
}
