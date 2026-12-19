#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;
// Apskaiciuoja vienos prekes pradine suma (kaina * kiekis)
double eilutesSuma(double kaina, int kiekis) {
    return kaina * kiekis;
}

// Apskaiciuoja 10 procentu nuolaida, jei prekes kiekis yra bent 10 vienetu
double nuolaidosSuma(double kaina, int kiekis) {
    if (kiekis >= 10) {
        return eilutesSuma(kaina, kiekis) * 0.10;
    }
    return 0.0;
}

// Apskaiciuoja galutine vienos prekes suma, atemus nuolaida
double galutineEilutesSuma(double kaina, int kiekis) {
    return eilutesSuma(kaina, kiekis)
           - nuolaidosSuma(kaina, kiekis);
}

// Apskaiciuoja pradine viso uzsakymo suma
double pradineUzsakymoSuma(
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    double suma = 0.0;

    for (int i = 0; i < prekiuSkaicius; i++) {
        suma += eilutesSuma(kainos[i], kiekiai[i]);
    }

    return suma;
}

// Apskaiciuoja visu prekiu bendra nuolaida
double bendraNuolaida(
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    double suma = 0.0;

    for (int i = 0; i < prekiuSkaicius; i++) {
        suma += nuolaidosSuma(kainos[i], kiekiai[i]);
    }

    return suma;
}

// Apskaiciuoja galutine uzsakymo suma
double galutineUzsakymoSuma(
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    double suma = 0.0;

    for (int i = 0; i < prekiuSkaicius; i++) {
        suma += galutineEilutesSuma(kainos[i], kiekiai[i]);
    }
    return suma;
}

// Apskaiciuoja pasirinktos kategorijos galutine suma
double kategorijosSuma(
    string pasirinktaKategorija,
    const string kategorijos[],
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    double suma = 0.0;

    for (int i = 0; i < prekiuSkaicius; i++) {
        if (kategorijos[i] == pasirinktaKategorija) {
            suma += galutineEilutesSuma(kainos[i], kiekiai[i]);
        }
    }

    return suma;
}

// Parodo visas prekes arba tik pasirinktos kategorijos prekes
void rodytiPrekes(
    ostream &srautas,
    const string kategorijos[],
    const string pavadinimai[],
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius,
    string filtras
) {
    srautas << fixed << setprecision(2);

    srautas << "\n";
    srautas << left << setw(14) << "Kategorija"
            << setw(50) << "Preke"
            << right << setw(10) << "Kaina"
            << setw(8) << "Kiekis"
            << setw(14) << "Suma"
            << setw(14) << "Nuolaida"
            << setw(14) << "Moketi" << endl;

    srautas << string(125, '-') << endl;

    bool rasta = false;

    for (int i = 0; i < prekiuSkaicius; i++) {
        if (filtras == "Visos" || kategorijos[i] == filtras) {
            srautas << left << setw(14) << kategorijos[i]
                    << setw(50) << pavadinimai[i]
                    << right << setw(10) << kainos[i]
                    << setw(8) << kiekiai[i]
                    << setw(14) << eilutesSuma(kainos[i], kiekiai[i])
                    << setw(14) << nuolaidosSuma(kainos[i], kiekiai[i])
                    << setw(14) << galutineEilutesSuma(kainos[i], kiekiai[i])
                    << endl;

            rasta = true;
        }
    }

    if (!rasta) {
        srautas << "Si kategorija neturi prekiu." << endl;
    }
}

// Parodo pilna uzsakymo ataskaita
void rodytiAtaskaita(
    ostream &srautas,
    const string kategorijos[],
    const string pavadinimai[],
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    srautas << fixed << setprecision(2);

    srautas << "\n========== PILNA UZSAKYMO ATASKAITA =========="
            << endl;

    // Parodome visas prekes
    rodytiPrekes(
        srautas, kategorijos, pavadinimai, kainos,
        kiekiai, prekiuSkaicius, "Visos"
    );

    // Parodome bendra uzsakymo suvestine
    srautas << "\n========== UZSAKYMO SUVESTINE ==========" << endl;

    srautas << "Pradine suma: "
            << pradineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    srautas << "Bendra nuolaida: "
            << bendraNuolaida(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    srautas << "Galutine suma: "
            << galutineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    // Parodome sumas pagal kategorijas
    srautas << "\n========== KATEGORIJU SUMOS ==========" << endl;

    srautas << "Dviraciai: "
            << kategorijosSuma("Dviraciai", kategorijos, kainos,
                               kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    srautas << "Dalys: "
            << kategorijosSuma("Dalys", kategorijos, kainos,
                               kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    srautas << "Aksesuarai: "
            << kategorijosSuma("Aksesuarai", kategorijos, kainos,
                               kiekiai, prekiuSkaicius)
            << " Eur" << endl;
}
// Issaugo pilna ataskaita i faila
bool issaugotiAtaskaita(
    const string kategorijos[],
    const string pavadinimai[],
    const double kainos[],
    const int kiekiai[],
    int prekiuSkaicius
) {
    ofstream failas("ataskaita.txt");

    if (!failas.is_open()) {
        cout << "Nepavyko sukurti ataskaitos failo!" << endl;
        return false;
    }

    rodytiAtaskaita(
        failas, kategorijos, pavadinimai,
        kainos, kiekiai, prekiuSkaicius
    );

    failas.close();

    if (!failas) {
        cout << "Klaida issaugant ataskaita!" << endl;
        return false;
    }

    return true;
}

int main() {
    ifstream failas("uzsakymas.txt");

    if (!failas.is_open()) {
        cout << "Nepavyko atidaryti failo!" << endl;
        return 1;
    }

    string eilute;

    // Nuskaitome pirma eilute
    getline(failas, eilute);

    int prekiuSkaicius = stoi(eilute);
    const int MAX_PREKIU = 100;

    if (prekiuSkaicius < 1 || prekiuSkaicius > MAX_PREKIU) {
        cout << "Neteisingas prekiu irasu skaicius!" << endl;
        return 1;
    }

    string kategorijos[MAX_PREKIU];
    string pavadinimai[MAX_PREKIU];

    double kainos[MAX_PREKIU];
    int kiekiai[MAX_PREKIU];

    cout << "Prekiu irasu skaicius: "
            << prekiuSkaicius << endl;

    for (int i = 0; i < prekiuSkaicius; i++) {
        getline(failas, eilute);

        stringstream eilutesSrautas(eilute);

        string kainosTekstas;
        string kiekioTekstas;

        getline(eilutesSrautas, kategorijos[i], ';');
        getline(eilutesSrautas, pavadinimai[i], ';');
        getline(eilutesSrautas, kainosTekstas, ';');
        getline(eilutesSrautas, kiekioTekstas, ';');

        kainos[i] = stod(kainosTekstas);
        kiekiai[i] = stoi(kiekioTekstas);
    }

    string pasirinkimas;

    do {
        cout << "\n===== DVIRACIU PARDUOTUVE =====" << endl;
        cout << "1. Rodyti visas prekes" << endl;
        cout << "2. Rodyti pasirinktos kategorijos prekes" << endl;
        cout << "3. Rodyti uzsakymo sumas" << endl;
        cout << "4. Rodyti sumas pagal kategorijas" << endl;
        cout << "5. Rodyti pilna ataskaita" << endl;
        cout << "6. Issaugoti ataskaita i faila" << endl;
        cout << "7. Baigti programa" << endl;

        cout << "Pasirinkite veiksma: ";
        getline(cin, pasirinkimas);

        if (pasirinkimas == "1") {
            rodytiPrekes(
                cout, kategorijos, pavadinimai, kainos,
                kiekiai, prekiuSkaicius, "Visos"
            );
        } else if (pasirinkimas == "2") {
            string kategorijosPasirinkimas;
            string pasirinktaKategorija = "";

            do {
                cout << "\nPASIRINKITE KATEGORIJA" << endl;
                cout << "1. Dviraciai" << endl;
                cout << "2. Dalys" << endl;
                cout << "3. Aksesuarai" << endl;

                cout << "Jusu pasirinkimas: ";
                getline(cin, kategorijosPasirinkimas);

                if (kategorijosPasirinkimas == "1") {
                    pasirinktaKategorija = "Dviraciai";
                } else if (kategorijosPasirinkimas == "2") {
                    pasirinktaKategorija = "Dalys";
                } else if (kategorijosPasirinkimas == "3") {
                    pasirinktaKategorija = "Aksesuarai";
                } else {
                    cout << "Neteisingas pasirinkimas! Bandykite dar karta." << endl;
                }
            } while (pasirinktaKategorija == "");

            rodytiPrekes(
                cout, kategorijos, pavadinimai, kainos,
                kiekiai, prekiuSkaicius, pasirinktaKategorija
            );
        } else if (pasirinkimas == "3") {
            cout << fixed << setprecision(2);

            cout << "\n===== UZSAKYMO SUVESTINE =====" << endl;

            cout << "Pradine uzsakymo suma: "
                    << pradineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
                    << " Eur" << endl;

            cout << "Bendra nuolaida: "
                    << bendraNuolaida(kainos, kiekiai, prekiuSkaicius)
                    << " Eur" << endl;

            cout << "Galutine uzsakymo suma: "
                    << galutineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
                    << " Eur" << endl;
        } else if (pasirinkimas == "4") {
            cout << fixed << setprecision(2);

            cout << "\n===== SUMOS PAGAL KATEGORIJAS =====" << endl;

            cout << "Dviraciai: "
                    << kategorijosSuma("Dviraciai", kategorijos, kainos,
                                       kiekiai, prekiuSkaicius)
                    << " Eur" << endl;

            cout << "Dalys: "
                    << kategorijosSuma("Dalys", kategorijos, kainos,
                                       kiekiai, prekiuSkaicius)
                    << " Eur" << endl;

            cout << "Aksesuarai: "
                    << kategorijosSuma("Aksesuarai", kategorijos, kainos,
                                       kiekiai, prekiuSkaicius)
                    << " Eur" << endl;
        } else if (pasirinkimas == "5") {
            rodytiAtaskaita(
                cout, kategorijos, pavadinimai, kainos,
                kiekiai, prekiuSkaicius
            );
        } else if (pasirinkimas == "6") {

            if (issaugotiAtaskaita(
                kategorijos, pavadinimai, kainos,
                kiekiai, prekiuSkaicius
            )) {
                cout << "Ataskaita sekmingai issaugota!" << endl;
            }

        } else if (pasirinkimas == "7") {
            cout << "Programa baigta." << endl;
        } else {
            cout << "Neteisingas pasirinkimas! Bandykite dar karta." << endl;
        }
    } while (pasirinkimas != "7");

    return 0;
}
