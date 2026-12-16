//Studento įvedimas ranka arba su sugeneruotais pažymiais.
//cd "C:\Users\Me\Documents\VU\5 Semestras\Objektinis programavimas\Kodas\1_uzduotis\v02\refraktoringas"
//g++ -std=c++17 -O2 -Wall main.cpp ivedimas.cpp skaiciavimai.cpp failai.cpp -o studentai.exe; .\studentai.exe
#pragma once
#include "Studentas.h"
#include "Bibliotekos.h"

Studentas Stud_iv();
Studentas Stud_iv_atsitiktinai();
void Tikrinti_pabaiga(); //jei įvestis pasibaigė (EOF), programa tvarkingai baigiama, kad neliktų amžino ciklo
