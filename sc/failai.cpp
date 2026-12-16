#include "failai.h"
#include "ivedimas.h" //Tikrinti_pabaiga

//Sugeneruojame studentų failą txt sistemoje
//pirma eilute antraste, toliau VardasX PavardeX, nd_sk nd pažymiai ir egzaminas.
void Generuoti_faila(int kiekis, int nd_sk){
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> pazymys(1, 10);

    string failo_vardas="studentai"+std::to_string(kiekis)+".txt";

    //Jei failas jau egzistuoja jo iš naujo nekuriame.
    //Testavimui turi būti naudojami tie patys failai.
    std::ifstream Tikrinti(failo_vardas);
    if(Tikrinti){
        cout<<"Geros naujienos! Sis failas su pasirinktu duomenu kiekiu jau yra sugeneruotas kompiuteryje ("<<failo_vardas<<")."<<endl;
        return;
    }
    Tikrinti.close();

    //Laikas matuojamas tik tada, kai failas tikrai kuriamas (jei failas jau yra, išeinam anksčiau ir nieko nematuojam).
    auto pradzia=std::chrono::high_resolution_clock::now(); //laikas pradedamas skaiciuoti

    //Kaip pernai: pirma viskas surašoma į buferį (stringstream), o tada į failą įrašoma vienu kartu.
    std::stringstream B;
    //antraštė
    B<<setw(21)<<left<<"Vardas"<<setw(23)<<left<<"Pavarde";
    for(int i=1; i<=nd_sk; i++)
        B<<setw(10)<<left<<"ND"+std::to_string(i);
    B<<"Egz."<<'\n';
    //studentai
    for(int i=1; i<=kiekis; i++){
        B<<setw(21)<<left<<"Vardas"+std::to_string(i)<<setw(23)<<left<<"Pavarde"+std::to_string(i);
        for(int j=0; j<nd_sk; j++)
            B<<setw(10)<<left<<pazymys(gen);
        B<<pazymys(gen)<<'\n'; //paskutinis skaicius - egzaminas
    }
    auto buferis=std::chrono::high_resolution_clock::now(); //kaip pernai: atskirai matuojam įrašymą į buferį ir į failą

    std::ofstream G(failo_vardas);
    if(!G){
        cout<<"Nepavyko sukurti failo "<<failo_vardas<<endl;
        return;
    }
    G<<B.str(); //visas buferis į failą vienu kartu
    G.close();

    auto pabaiga=std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> i_buferi=buferis-pradzia;  //pažymių generavimas ir surašymas į buferį
    std::chrono::duration<double> i_faila=pabaiga-buferis;   //buferio įrašymas į failą
    std::chrono::duration<double> trukme=pabaiga-pradzia;
    cout<<endl<<"Sukurtas failas "<<failo_vardas<<" ("<<kiekis<<" studentu)"<<endl;
    cout<<"Irasymas i buferi uztruko: "<<fixed<<setprecision(6)<<i_buferi.count()<<" s"<<endl;
    cout<<"Irasymas i faila uztruko: "<<i_faila.count()<<" s"<<endl;
    cout<<"Failo kurimas is viso uztruko: "<<trukme.count()<<" s"<<endl;
}
