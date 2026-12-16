//Čia failas yra padarytas paėmus include/studentas.h pirmą dalį, kur yra tik bibliotekos ir using
//ir nukopijuotos čia.


//v1.1: visiems failams bendri include ir using (anksčiau buvo Studentas.h, bet dabar Studentas.h skirtas tik klasei).
#pragma once //failas įtraukiamas tik vieną kartą, net jei #include parašytas keliuose failuose

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm> //sort, stable_partition
#include <limits>
#include <random>
#include <fstream>
#include <sstream> //istringstream eilutei skaidyti
#include <chrono> //laiko matavimai
#include <cstdlib> //exit(), kai baigiasi įvestis

#include <list> //v0.3: antras konteineris palyginimui su vector
#include <iterator> //v1.0: make_move_iterator

using std::list;
using std::cout;
using std::cin;
using std::endl;
using std::setw;
using std::string;
using std::vector;
using std::left;
using std::right;
using std::numeric_limits;
using std::streamsize;
using std::fixed;
using std::setprecision;
