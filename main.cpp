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

        cout << kategorijos[i] << " | "
                << pavadinimai[i] << " | "
                << kainos[i] << " | "
                << kiekiai[i] << " | "
                << eilutesSuma(kainos[i], kiekiai[i]) << " | "
                << nuolaidosSuma(kainos[i], kiekiai[i]) << " | "
                << galutineEilutesSuma(kainos[i], kiekiai[i])
                << endl;
    }
    cout << fixed << setprecision(2);

    cout << "\nPradine uzsakymo suma: "
            << pradineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    cout << "Bendra nuolaida: "
            << bendraNuolaida(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;

    cout << "Galutine uzsakymo suma: "
            << galutineUzsakymoSuma(kainos, kiekiai, prekiuSkaicius)
            << " Eur" << endl;
    cout << "\nSUMOS PAGAL KATEGORIJAS" << endl;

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
    return 0;
}
