<pre>

  Buvo sukurtas doxygen su pradiniais v1.5 failais per clion ir paskui atnaujintas.
Panaudoti Catch2 testai iš https://github.com/catchorg/Catch2/releases/tag/v2.13.10 (failas Include/catch2/catch.hpp). 
Sukūriau 4 testus sc/Testai.cpp faile: TEST_CASE("Default konstruktorius", "[konstruktorius]"), TEST_CASE("Kopijavimo konstruktorius", "[kopijavimas]"), TEST_CASE("Kopijavimo priskyrimo operatorius", "[kopijavimas]") ir TEST_CASE("Nuskaitymas is srauto ir galutinis balas", "[getteriai]"). Testai tikrina klasės Studentas (išvestinės iš Zmogus) veikimą: default konstruktorių, kopijavimo konstruktorių, kopijavimo priskyrimo operatorių, nuskaitymą iš srauto, getterius ir galutinio balo skaičiavimą (su vidurkiu ir mediana).
  Testai paleidžiami per meniu punktą 9 (jį reikia pačiam pasirinkti).
  Tikrinant kodą jis visus testus praėjo (All tests passed (18 assertions in 4 test cases)), tai matoma nuotraukoje.
  <img width="995" height="487" alt="image" src="https://github.com/user-attachments/assets/d85fe878-73ea-4d22-b555-e0d0fdf47482" />

v1.5 versija:
  Sukurta bazinė abstrakti klasė Zmogus (Zmogus.h, Zmogus.cpp), kurioje saugomas vardas vardas_ ir pavardė pavarde_. Iš jos išvestine
  klase padaryta Studentas klasė (class Studentas : public Zmogus). Zmogus yra abstrakti, nes spausdinti(), writeStudent() ir readStudent()
  padarytos grynai virtualiomis (= 0). Programa nesikompiliuoja, kai main'e nuimamas komentaras nuo Zmogus z; ir gauname klaidą:
  "error: cannot declare variable 'z' to be of abstract type 'Zmogus'", tai įrodo, kad Zmogus klasė yra abstrakti (meniu 8).
  Studentas palaiko v1.2 trejų metodų taisyklę: kopijavimo konstruktorius, kopijavimo priskyrimo operatorius ir destruktorius (ir perkėlimo
  metodai) iškviečia atitinkamą Zmogus metodą. Tikrinama meniu 7.
  <img width="830" height="352" alt="Screenshot1" src="https://github.com/user-attachments/assets/a9e203d8-d35c-4204-9ca1-8f687c041362" />
<img width="847" height="515" alt="screenshot2" src="https://github.com/user-attachments/assets/283ae2b6-be08-4252-b080-477065b5ee8d" />
  <img width="1491" height="637" alt="screenshot2 5" src="https://github.com/user-attachments/assets/f248a1e7-7100-424f-b481-0e6e7fc61fdc" />
<img width="1490" height="332" alt="screenshot3" src="https://github.com/user-attachments/assets/75e641ff-50d4-4e7d-bfa0-7e9d44953fc3" />


  
v1.2 versija:
  1) Rule of 3: sukurtas destruktorius (~Studentas();), kopijavimo konstruktorius (Studentas(const Studentas &kitas);) ir kopijavimo priskyrimo
  operatorius (Studentas &operator=(const Studentas &kitas);). Taip pat realizuoti perkėlimo konstruktorius (Studentas(Studentas &&kitas) noexcept;)
  ir perkėlimo priskyrimo operatorius (Studentas &operator=(Studentas &&kitas) noexcept;), nes turint savą destruktorių kompiliatorius jų nesukuria.
  Realizavimas yra Studentas.cpp faile, tikrinama main'e (meniu 7, funkcija Tikrinti_metodus()). List ir vector 7 pasirinkime nelabai matterina
  2) operator >> ir operator << realizavimas: operatoriai realizuoti kaip ne klasės funkcijos (ne friend, nes naudoja tik viešus metodus).
  operator << išveda į ekraną ir į failą pačiame operatoriuje (if (&os == &std::cout)). Į ekraną išvedamas vardas, pavardė, pažymiai, egzaminas
  ir galutiniai balai, o į failą member funkcija writeStudent() įrašo eilutę "Vardas Pavarde nd... egz", kurią vėl galima nuskaityti su >>.
  operator >> realizuotas įvedimui iš konsolės ir iš failo (if (&is == &std::cin)). Jei įvedama iš konsolės, paklausiama, ar pažymius vesti ranka
  (member funkcija ivestiRanka()), ar sugeneruoti (generuotiAtsitiktinai()). Jei įvedama iš failo, naudojama member funkcija readStudent(),
  kuri nuskaito vieną eilutę. Visais atvejais galutinės reikšmės suskaičiuojamos su member funkcija skaiciuoti_galutinius(). Pabaigoje kiekvienas
  operatorius grąžina stream'ą (operator >> - is, operator << - os). Meniu 7 studentai įvedami su cin >>, išvedami su cout <<, įrašomi į failą
  isvestis.txt su << ir nuskaitomi atgal su >>. Meniu 1-6 veikia kaip v1.1.
v1.1 tyrimas: kaip veikia programa v1.1 su skirtingais optimizavimo flag'ais.

v1.1 1 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų skaitymo iš failų greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.217518 s  |  2.150711 s  |  0.215121 s  |  2.182975 s  |  0.217546 s  |  2.330764 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.234161 s  |  2.565065 s  |  0.239709 s  |  2.220418 s  |  0.223078 s  |  2.196950 s  |
---------------------------------------------------------------------------------------------------------------------------

v1.1 2 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų rikiavimo (pagal vardą) greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.079507 s  |  1.046368 s  |  0.079714 s  |  1.063787 s  |  0.070500 s  |  1.022852 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.074040 s  |  1.125174 s  |  0.078574 s  |  0.778628 s  |  0.077899 s  |  1.000074 s  |
---------------------------------------------------------------------------------------------------------------------------

v1.1 3 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų dalijimo į dvi kategorijas greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.008975 s  |  0.089786 s  |  0.009264 s  |  0.095402 s  |  0.009565 s  |  0.108042 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.009396 s  |  0.111954 s  |  0.009914 s  |  0.103739 s  |  0.009809 s  |  0.098992 s  |
---------------------------------------------------------------------------------------------------------------------------

v1.1 4 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų įrašymo į vargšiukų failą greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.067159 s  |  0.558248 s  |  0.069313 s  |  0.565360 s  |  0.073522 s  |  0.600301 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.065741 s  |  0.619264 s  |  0.068988 s  |  0.585686 s  |  0.067557 s  |  0.558745 s  |
---------------------------------------------------------------------------------------------------------------------------

v1.1 5 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų įrašymo į kietiakų failą greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.086259 s  |  0.800288 s  |  0.082723 s  |  0.898259 s  |  0.086261 s  |  0.936101 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.083727 s  |  0.889774 s  |  0.094357 s  |  0.836346 s  |  0.088764 s  |  0.800533 s  |
---------------------------------------------------------------------------------------------------------------------------

v1.1 6 Lentelė. Struct (v1.0) ir Class (v1.1) efektyvumo tyrimas su vector ir 3 strategija - vidutinis duomenų viso testo (visi žingsniai kartu) greitis (vidurkiai iš 3 iteracijų)
---------------------------------------------------------------------------------------------------------------------------
|                               |                                   Optimizavimo flag'as                                  |
|                               |-----------------------------------------------------------------------------------------|
|                               |              O1             |              O2             |              O3             |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |         Failo dydis         |         Failo dydis         |         Failo dydis         |
|                               |-----------------------------|-----------------------------|-----------------------------|
|                               |    100000    |   1000000    |    100000    |   1000000    |    100000    |   1000000    |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Struct     |  0.459419 s  |  4.645401 s  |  0.456135 s  |  4.805782 s  |  0.457394 s  |  4.998060 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|--------------|
|               |    Class      |  0.467064 s  |  5.311229 s  |  0.491542 s  |  4.524817 s  |  0.467107 s  |  4.655294 s  |
---------------------------------------------------------------------------------------------------------------------------
Mano class(skaičius).exe failo dydžiai naudojant skirtingus optimizavimo flagus class dalyke: 
  O1: 190 KB.
  O2: 181 KB;
  O3: 181 KB.

Išvados:
  1. O1 flag padidina .exe failą (190 KB), O2 ir O3: sumažina (181 KB)
  2. Dalijimas į dvi grupes (3 strategija) yra greičiausias etapas (mažiau nei 0.12 s), o perėjimas nuo struct prie class programos greičio beveik nepakeitė.
  3. Failo nuskaitymas (1.1) yra lėčiausias etapas, o struct nuskaito truputį greičiau nei class.

  Releases:
  v0.1: studentų pažymių vidurkių bei medianų skaičiavimai iš ranka įvestų arba atsitiktinai sugeneruotų duomenų, kurie taip pat gali būti nuskaitomi iš failo turimo failo;
  v0.2: didelių (1000-10000000 duomenų įrašų) failų generavimas, studentų dalijimas į vargšiukus ir kietiakus, refaktoringas (į .h ir .cpp suskirsčiau), spartos matavimai;
  v0.3 pre-release: testavimas, ar vektoriai, ar list greičiau veikia atliekant aukščiau parašytas užduotis. Sukurti šablonai, egzistuoja konteinerių spartos palyginimas, objektų adresai atmintyje;
  v1.0 trijų strategijų tikrinimas duomenų struktūros skaidymui.
  
Naudojimo instrukcija:
  1. Atsisiųsti iš GitHub package v1.1 išleistą (released)
  2. Un-zip failus Extract All arba copy paste juos į kitą folder
  3. Atsisiųsti CMake versiją 3.10 arba naujesnę aš atsisiunčiau iš binary distributions šitą versiją 	cmake-4.5.1-windows-x86_64.msi
  4. Paleisti run.bat failą iš atsisiųsto GitHub package.
  5. Jei pasirinksite programą testuoti su kursiokai.txt failu, reikia rašyti jo pavadinimą be kabučių, kad programa jį atidarytų.

  
Efektyvumo tyrimas:
  Atlikti 6 tyrimo paleidimai (kiekvienai iš trijų strategijų ir kiekvienam iš dviejų konteinerių) su tais pačiais anksčiau (v0.2) sugeneruotais failais, rikiuojant pagal vardą. Lentelėse yra kiekvieno programos etapo vidutinis
  laikas (iš 3 iteracijų). Svarbiausios yra 1.3 2.3 ir 3.3 lentelės (dalijimas į dvi kategorijas).
  
Testavimo sistemos parametrai:
  Processor:	AMD Ryzen 5 5600H with Radeon Graphics (3.30 GHz)
  Installed RAM:	32.0 GB (27.9 GB usable)
  Storage:	477 GB ĮRAŠYTI: SSD
  System Type:	64-bit operating system, x64-based processor

1.1 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis duomenų skaitymo iš failų greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.017069 s  |  0.045099 s  |  0.249439 s  |  2.567753 s  | 25.120741 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.003467 s  |  0.040295 s  |  0.240749 s  |  2.587384 s  | 25.050360 s  |
------------------------------------------------------------------------------------------------------------

1.2 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis duomenų rikiavimo (pagal vardą) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000573 s  |  0.007490 s  |  0.088748 s  |  1.207471 s  | 14.692843 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000233 s  |  0.002544 s  |  0.031948 s  |  0.433300 s  |  4.966596 s  |
------------------------------------------------------------------------------------------------------------

1.3 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis duomenų dalijimo į dvi kategorijas greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000553 s  |  0.002974 s  |  0.021624 s  |  0.200762 s  |  1.974075 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000423 s  |  0.003077 s  |  0.034986 s  |  0.308326 s  |  3.071935 s  |
------------------------------------------------------------------------------------------------------------

1.4 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis duomenų įrašymo į vargšiukų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.010282 s  |  0.022119 s  |  0.093205 s  |  0.643313 s  |  6.401334 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.011377 s  |  0.016254 s  |  0.083436 s  |  0.687857 s  |  6.633373 s  |
------------------------------------------------------------------------------------------------------------

1.5 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis duomenų įrašymo į kietiakų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.006765 s  |  0.018715 s  |  0.114287 s  |  0.936129 s  |  9.509274 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.010548 s  |  0.044724 s  |  0.111853 s  |  0.974978 s  |  9.694062 s  |
------------------------------------------------------------------------------------------------------------

1.6 Lentelė. Vector ir list efektyvumo tyrimas 1 strategija - vidutinis viso testo (visi žingsniai kartu) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.035242 s  |  0.096396 s  |  0.567303 s  |  5.555426 s  | 57.698267 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.026049 s  |  0.106895 s  |  0.502973 s  |  4.991845 s  | 49.416326 s  |
------------------------------------------------------------------------------------------------------------

2.1 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis duomenų skaitymo iš failų greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.003291 s  |  0.030712 s  |  0.228751 s  |  2.488920 s  | 27.162405 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.004288 s  |  0.036452 s  |  0.269399 s  |  3.045575 s  | 28.071081 s  |
------------------------------------------------------------------------------------------------------------

2.2 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis duomenų rikiavimo (pagal vardą) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000506 s  |  0.007259 s  |  0.084988 s  |  1.445042 s  | 15.246575 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000277 s  |  0.002263 s  |  0.041760 s  |  0.452717 s  |  4.973178 s  |
------------------------------------------------------------------------------------------------------------

2.3 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis duomenų dalijimo į dvi kategorijas greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000858 s  |  0.011834 s  |  0.111150 s  |  1.762892 s  | 18.536120 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000517 s  |  0.007182 s  |  0.110059 s  |  2.032746 s  | 25.992166 s  |
------------------------------------------------------------------------------------------------------------

2.4 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis duomenų įrašymo į vargšiukų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.005537 s  |  0.012296 s  |  0.086453 s  |  0.776158 s  |  6.419628 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.011068 s  |  0.014010 s  |  0.101669 s  |  0.889142 s  |  6.728779 s  |
------------------------------------------------------------------------------------------------------------

2.5 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis duomenų įrašymo į kietiakų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.009246 s  |  0.016849 s  |  0.136526 s  |  1.048248 s  |  9.033113 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.009123 s  |  0.023630 s  |  0.129377 s  |  1.159512 s  | 11.426905 s  |
------------------------------------------------------------------------------------------------------------

2.6 Lentelė. Vector ir list efektyvumo tyrimas 2 strategija - vidutinis viso testo (visi žingsniai kartu) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.019437 s  |  0.078950 s  |  0.647868 s  |  7.521260 s  | 76.397841 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.025272 s  |  0.083538 s  |  0.652264 s  |  7.579693 s  | 77.192109 s  |
------------------------------------------------------------------------------------------------------------

3.1 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis duomenų skaitymo iš failų greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.011981 s  |  0.028448 s  |  0.238713 s  |  2.159692 s  | 21.938837 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.002870 s  |  0.030218 s  |  0.231353 s  |  2.294984 s  | 22.004178 s  |
------------------------------------------------------------------------------------------------------------

3.2 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis duomenų rikiavimo (pagal vardą) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000450 s  |  0.006001 s  |  0.085343 s  |  1.056844 s  | 12.951062 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000133 s  |  0.002113 s  |  0.028794 s  |  0.393362 s  |  4.657078 s  |
------------------------------------------------------------------------------------------------------------

3.3 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis duomenų dalijimo į dvi kategorijas greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.000183 s  |  0.001076 s  |  0.009638 s  |  0.096804 s  |  1.020235 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.000257 s  |  0.001774 s  |  0.027330 s  |  0.293903 s  |  2.980937 s  |
------------------------------------------------------------------------------------------------------------

3.4 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis duomenų įrašymo į vargšiukų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.002630 s  |  0.009302 s  |  0.069970 s  |  0.552389 s  |  5.482376 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.002300 s  |  0.008580 s  |  0.074885 s  |  0.598671 s  |  5.811934 s  |
------------------------------------------------------------------------------------------------------------

3.5 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis duomenų įrašymo į kietiakų failą greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.002889 s  |  0.012448 s  |  0.097180 s  |  0.806784 s  |  7.842006 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.003315 s  |  0.013665 s  |  0.092472 s  |  0.856345 s  |  8.416583 s  |
------------------------------------------------------------------------------------------------------------

3.6 Lentelė. Vector ir list efektyvumo tyrimas 3 strategija - vidutinis viso testo (visi žingsniai kartu) greitis (vidurkiai iš 3 iteracijų)
------------------------------------------------------------------------------------------------------------
|                               |                               Failo dydis                                |
|                               |--------------------------------------------------------------------------|
|                               |     1000     |    10000     |    100000    |   1000000    |   10000000   |
|-------------------------------|--------------|--------------|--------------|--------------|--------------|
|    Duomenų    |    Vector     |  0.018132 s  |  0.057276 s  |  0.500844 s  |  4.672512 s  | 49.234516 s  |
|     tipas     |---------------|--------------|--------------|--------------|--------------|--------------|
|               |     List      |  0.008875 s  |  0.056350 s  |  0.454835 s  |  4.437266 s  | 43.870710 s  |
------------------------------------------------------------------------------------------------------------


Išvados:
1. Rikiavimo etape galima pastebėti reikšmingus skirtumus tarp vektors and lists: lists yra rikiuojamni apie 3 kartus greičiau.
2. 1 strategija naudoja 2 kartus daugiau atminties, o 2 strategija yra lėčiausia, nes du kartus rikiuoja.
3. 3 versija yra pati greičiausia iš visų

</pre>
