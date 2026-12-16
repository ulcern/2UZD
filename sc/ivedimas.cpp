#include "ivedimas.h"

Studentas Stud_iv(){
    int laikinas_paz;
    //v1.1: į Studentas laukus tiesiogiai rašyti nebegalima (jie private), todėl pirma pildomi vietiniai kintamieji.
    string vardas, pavarde;
    vector <int> paz;
    int egz;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>vardas;
    cout<<"Pavarde: "; cin>>pavarde;
    cout<<"IVeskite "<<vardas<<" "<<pavarde<<" namu darbu pazymius (1-10). Noredami baigti juos vesti, iveskite 0."<<endl;
    while(true){ //pažymių sk. iš anksto idk rašom, kol įves 0
        cout<<"Pazymys nr. "<<paz.size()+1<<": ";
        while(!(cin>>laikinas_paz)||laikinas_paz<0||laikinas_paz>10){
            Tikrinti_pabaiga();
            cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10, arba 0, jei norima baigti). Pazymys nr. "<<paz.size()+1<<": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if(laikinas_paz==0) //0 reiškia paž įvedimo pabaigą
            break;
        paz.push_back(laikinas_paz);
    }
    cout<<"Iveskite "<<vardas<<" "<<pavarde<<" egzamino pazymi: ";
    while(!(cin>>egz)||egz<1||egz>10){
        Tikrinti_pabaiga();
        cout<<"Duomuo neteisingai ivestas (galima ivesti tik sveikaji skaiciu nuo 1 iki 10). Iveskite egzamino pazymi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return Studentas(vardas, pavarde, paz, egz); //konstruktorius iškart suskaičiuoja galutinius balus
}

Studentas Stud_iv_atsitiktinai(){
    //mt19937: atsitiktiniu skaiciu generatorius, random_device: duoda jam atsitiktine pradžią (seed).
    //static: generatorius sukuriamas tik 1 kartą (pirmo iškvietimo metu), veliau tik tesiamas.
    //Be static kiekvienam studentui butu kuriamas naujas generatorius ir pazymiai galetu kartotis.
    static std::mt19937 gen(std::random_device{}());

    //uniform_int_distribution:kiekvienas skaicius is intervalo gaunamas su vienoda tikimybe:
    //kiek: kiek paz sugeneruoti (nuo 0 iki 20), pazymys=vienas pazymys (nuo 1 iki 10).
    std::uniform_int_distribution<int> kiek(0, 20), pazymys(1, 10);

    int n, laikinas_paz;
    string vardas, pavarde;
    vector <int> paz;
    int egz;
    cout<<"Iveskite studento duomenis: "<<endl;
    cout<<"Vardas: "; cin>>vardas;
    cout<<"Pavarde: "; cin>>pavarde;

    //Atsitiktinis paz sk, todėl n gali buti ir 0.
    n=kiek(gen);
    cout<<"Sugeneruoti pazymiai:";

    for(int a=0; a<n; a++){
        laikinas_paz=pazymys(gen);
        paz.push_back(laikinas_paz);
        cout<<" "<<laikinas_paz;
    }

    //egz paž generuojamas nuo 1-10
    egz=pazymys(gen);
    cout<<endl<<"Egzamino rezultatas: "<<egz<<endl;

    return Studentas(vardas, pavarde, paz, egz); //konstruktorius iškart suskaičiuoja galutinius balus
}

//Jei įvestis pasibaigė (EOF - pvz. Ctrl+Z/Ctrl+D arba duomenys paduoti iš failo ir jie baigėsi),
//cin.clear() nebepadeda ir while ciklas kartotųsi amžinai. Todėl tokiu atveju programa baigiama.
void Tikrinti_pabaiga(){
    if(cin.eof()){
        cout<<endl<<"Ivestis baigesi (EOF), programa baigiama."<<endl;
        std::exit(0);
    }
}
