#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;
double eilutesSuma(double kaina, int kiekis) {
    return kaina * kiekis;
}

double nuolaidosSuma(double kaina, int kiekis) {
    if (kiekis >= 10) {
        return eilutesSuma(kaina, kiekis) * 0.10;
    }

    return 0.0;
}

double galutineEilutesSuma(double kaina, int kiekis) {
    return eilutesSuma(kaina, kiekis)
           - nuolaidosSuma(kaina, kiekis);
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

    return 0;
}