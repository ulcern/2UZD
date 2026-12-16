#include "skaiciavimai.h"
//v1.1: Pagal_varda, Pagal_pavarde, Pagal_galutini, Pagal_galutini_mazejant, mediana ir galutinio balo skaičiavimas
//perkelti į Studentas.cpp. Čia lieka tik konteinerių rikiavimas.

void Rikiuoti(vector <Studentas> &Grupe, int rikiuoti){
    if(rikiuoti==1)
        sort(Grupe.begin(), Grupe.end(), Pagal_varda);
    else if(rikiuoti==2)
        sort(Grupe.begin(), Grupe.end(), Pagal_pavarde);
    else if(rikiuoti==4)
        sort(Grupe.begin(), Grupe.end(), Pagal_galutini);
    //3 - nerikiuojam
}

//list elementai atmintyje nėra vienas šalia kito, todėl std::sort netinka.
//list::sort() rikiuoja perjungdamas rodykles tarp mazgų, o ne kopijuodamas pačius studentus.
void Rikiuoti(list <Studentas> &Grupe, int rikiuoti){
    if(rikiuoti==1)
        Grupe.sort(Pagal_varda);
    else if(rikiuoti==2)
        Grupe.sort(Pagal_pavarde);
    else if(rikiuoti==4)
        Grupe.sort(Pagal_galutini);
}

//vector - std::sort, list - list::sort() (kaip ir Rikiuoti).
void Rikiuoti_mazejant(vector <Studentas> &Grupe){
    sort(Grupe.begin(), Grupe.end(), Pagal_galutini_mazejant);
}

void Rikiuoti_mazejant(list <Studentas> &Grupe){
    Grupe.sort(Pagal_galutini_mazejant);
}
