#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <conio.h>
using namespace std;

struct Camera {
    int nrCamera;
    bool ocupata;
    string numeClient;
    string prenumeClient;
    int zileRezervare;
    int zi, luna, an; // data check-in
};

// validare camera
bool cameraValida(int nr) {
    if (nr == 102 || nr == 104 || nr == 106 || nr == 108) return true;
    if (nr >= 137 && nr <= 166) return true;
    if (nr >= 190 && nr <= 197) return true;
    if (nr >= 200 && nr <= 266) return true;
    if (nr >= 300 && nr <= 366) return true;
    if (nr >= 400 && nr <= 436) return true;
    if (nr >= 500 && nr <= 536) return true;
    return false;
}

bool esteInterior(int nr) {
    if ((nr >= 200 && nr <= 236) || (nr >= 300 && nr <= 336) ||
        (nr >= 400 && nr <= 436) || (nr >= 500 && nr <= 536) ||
        nr == 102 || nr == 104 || nr == 106 || nr == 108) {
        return true;
    }
    return false;
}

// pret
double pretNoapteStandard(int nrCamera) {
    return esteInterior(nrCamera) ? 225.0 : 200.0;
}

double calculeazaPret(int nrCamera, int nopti) {
    double pretNoapte = pretNoapteStandard(nrCamera);
    double total = pretNoapte * nopti;
    if (nopti >= 4 && nopti <= 7) total *= 0.95; // -5%
    else if (nopti >= 8 && nopti <= 14) total *= 0.90; // -10%
    else if (nopti > 14) total *= 0.85; // -15%
    return total;
}

// validare data
bool dataValida(int zi, int luna, int an) {
    time_t now = time(0);
    tm local;
    localtime_s(&local, &now);

    int ziCurenta = local.tm_mday;
    int lunaCurenta = local.tm_mon + 1;
    int anCurent = local.tm_year + 1900;

    if (an < anCurent) return false;
    if (an == anCurent && luna < lunaCurenta) return false;
    if (an == anCurent && luna == lunaCurenta && zi < ziCurenta) return false;

    if (luna < 1 || luna > 12) return false;

    int zileInLuna[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if ((an % 4 == 0 && an % 100 != 0) || (an % 400 == 0)) {
        zileInLuna[1] = 29;
    }

    if (zi < 1 || zi > zileInLuna[luna - 1]) return false;

    return true;
}

// parsare
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

vector<string> split(const string& s, char delim) {
    vector<string> parts;
    string token;
    stringstream ss(s);
    while (getline(ss, token, delim)) parts.push_back(token);
    return parts;
}

// initializare
void initializareHotel(vector<Camera>& hotel) {
    hotel.clear();
    int singles[] = { 102,104,106,108 };
    for (int nr : singles) hotel.push_back({ nr,false,"","",0,0,0,0 });
    for (int i = 137; i <= 166; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
    for (int i = 190; i <= 197; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
    for (int i = 200; i <= 266; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
    for (int i = 300; i <= 366; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
    for (int i = 400; i <= 436; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
    for (int i = 500; i <= 536; ++i) hotel.push_back({ i,false,"","",0,0,0,0 });
}

// salvare/incarcare
void salveazaInFisier(const vector<Camera>& hotel, const string& filename = "hotel.txt") {
    ofstream fout(filename);
    for (const auto& c : hotel) {
        fout << c.nrCamera << ';' << (c.ocupata ? 1 : 0) << ';'
            << c.numeClient << ';' << c.prenumeClient << ';'
            << c.zileRezervare << ';' << c.zi << ';' << c.luna << ';' << c.an << '\n';
    }
}

void incarcaDinFisier(vector<Camera>& hotel, const string& filename = "hotel.txt") {
    ifstream fin(filename);
    if (!fin) {
        initializareHotel(hotel);
        return;
    }
    initializareHotel(hotel);
    string linie;
    while (getline(fin, linie)) {
        auto parts = split(linie, ';');
        if (parts.size() < 8) continue;
        int nr = stoi(trim(parts[0]));
        int ocup = stoi(trim(parts[1]));
        string nume = trim(parts[2]);
        string prenume = trim(parts[3]);
        int zile = stoi(trim(parts[4]));
        int zi = stoi(trim(parts[5]));
        int luna = stoi(trim(parts[6]));
        int an = stoi(trim(parts[7]));
        auto it = find_if(hotel.begin(), hotel.end(), [nr](const Camera& c) { return c.nrCamera == nr; });
        if (it != hotel.end()) {
            it->ocupata = ocup;
            it->numeClient = nume;
            it->prenumeClient = prenume;
            it->zileRezervare = zile;
            it->zi = zi;
            it->luna = luna;
            it->an = an;
        }
    }
}

// afisare
void afisareToateCamerele(const vector<Camera>& hotel) {
    cout << left << setw(10) << "Camera" << setw(10) << "Status" << setw(15)
        << "Nume" << setw(15) << "Prenume" << setw(8) << "Zile" << setw(12) << "Tip" << "Data check-in\n";
    cout << string(90, '-') << "\n";
    for (const auto& c : hotel) {
        cout << left << setw(10) << c.nrCamera
            << setw(10) << (c.ocupata ? "ocupata" : "libera")
            << setw(15) << (c.ocupata ? c.numeClient : "-")
            << setw(15) << (c.ocupata ? c.prenumeClient : "-")
            << setw(8) << (c.ocupata ? to_string(c.zileRezervare) : "-")
            << setw(12) << (esteInterior(c.nrCamera) ? "interior" : "exterior")
            << (c.ocupata ? to_string(c.zi) + "/" + to_string(c.luna) + "/" + to_string(c.an) : "-") << "\n";
    }
}

void afisareCamereLibere(const vector<Camera>& hotel) {
    cout << "Camere libere:\n";
    for (const auto& c : hotel) if (!c.ocupata) cout << c.nrCamera << " (" << (esteInterior(c.nrCamera) ? "interior" : "exterior") << ")\n";
}

// rezervare
void rezervaCamera(vector<Camera>& hotel) {
    int nr; cout << "Introdu numarul camerei: "; cin >> nr;
    if (!cameraValida(nr)) { cout << "Camera invalida!\n"; return; }
    auto it = find_if(hotel.begin(), hotel.end(), [nr](const Camera& c) { return c.nrCamera == nr; });
    if (it->ocupata) { cout << "Camera ocupata!\n"; return; }

    cin.ignore();
    string nume, prenume;
    cout << "Introdu numele: "; getline(cin, nume); nume = trim(nume);
    cout << "Introdu prenumele: "; getline(cin, prenume); prenume = trim(prenume);
    if (nume.empty() || prenume.empty()) { cout << "Nume/prenume invalid.\n"; return; }

    int zile; cout << "Introdu nr. nopti: "; cin >> zile;
    if (zile <= 0) { cout << "Numar invalid.\n"; return; }

    int zi, luna, an;
    do {
        cout << "Introdu data check-in (zi luna an): "; cin >> zi >> luna >> an;
        if (!dataValida(zi, luna, an)) { cout << "Data invalida! Introduceti din nou.\n"; }
    } while (!dataValida(zi, luna, an));

    double cost = calculeazaPret(nr, zile);
    cout << "Pret total: " << cost << " RON. Confirmi? (1=da,0=nu): ";
    int conf; cin >> conf;
    if (conf != 1) { cout << "Rezervare anulata.\n"; return; }

    it->ocupata = true;
    it->numeClient = nume;
    it->prenumeClient = prenume;
    it->zileRezervare = zile;
    it->zi = zi; it->luna = luna; it->an = an;
    cout << "Rezervare efectuata pentru " << nume << " " << prenume << ".\n";
}

// eliberare
void elibereazaCamera(vector<Camera>& hotel) {
    int nr; cout << "Introdu camera: "; cin >> nr;
    auto it = find_if(hotel.begin(), hotel.end(), [nr](const Camera& c) { return c.nrCamera == nr; });
    if (it == hotel.end() || !it->ocupata) { cout << "Camera libera deja!\n"; return; }
    double cost = calculeazaPret(nr, it->zileRezervare);
    cout << "Total de plata: " << cost << " RON. Confirmi eliberarea? (1=da): ";
    int conf; cin >> conf;
    if (conf != 1) return;
    it->ocupata = false; it->numeClient = ""; it->prenumeClient = ""; it->zileRezervare = 0;
    cout << "Camera eliberata.\n";
}

string toLower(const string& s) {
    string out = s;
    transform(out.begin(), out.end(), out.begin(), ::tolower);
    return out;
}

bool incepeCu(const string& s1, const string& s2) {
    if (s2.size() > s1.size()) return false;
    return equal(s2.begin(), s2.end(), s1.begin());
}

void cautaClient(const vector<Camera>& hotel) {
    cin.ignore();
    string nume, prenume;
    cout << "Nume (sau initiala): "; getline(cin, nume); nume = trim(nume);
    cout << "Prenume (sau initiala): "; getline(cin, prenume); prenume = trim(prenume);

    if (nume.empty() && prenume.empty()) {
        cout << "Trebuie sa introduci macar numele sau prenumele.\n";
        return;
    }

    bool gasit = false;
    for (const auto& c : hotel) {
        if (c.ocupata) {
            string n = toLower(c.numeClient);
            string p = toLower(c.prenumeClient);
            string nCautat = toLower(nume);
            string pCautat = toLower(prenume);

            bool okNume = nCautat.empty() || incepeCu(n, nCautat);
            bool okPrenume = pCautat.empty() || incepeCu(p, pCautat);

            if (okNume && okPrenume) {
                cout << "Gasit: " << c.numeClient << " " << c.prenumeClient
                    << " in camera " << c.nrCamera
                    << ", rezervare de " << c.zileRezervare
                    << " nopti, check-in: " << c.zi << "/" << c.luna << "/" << c.an << "\n";
                gasit = true;
            }
        }
    }
    if (!gasit) cout << "Niciun client nu corespunde cautarii.\n";
}

// raport
void genereazaRaport(const vector<Camera>& hotel, const string& filename = "raport.txt") {
    ofstream fout(filename);
    fout << "Raport rezervari hotel\n======================\n";
    for (const auto& c : hotel) {
        if (c.ocupata) {
            double cost = calculeazaPret(c.nrCamera, c.zileRezervare);
            fout << "Camera " << c.nrCamera << " | " << c.numeClient << " " << c.prenumeClient
                << " | Zile: " << c.zileRezervare << " | Check-in: "
                << c.zi << "/" << c.luna << "/" << c.an
                << " | Cost: " << fixed << setprecision(2) << cost << " RON\n";
        }
    }
    cout << "Raport generat in " << filename << "\n";
}

string citesteParola(const string& mesaj) {
    cout << mesaj;
    string parola;
    char ch;
    while ((ch = _getch()) != '\r') { 
        if (ch == '\b') { 
            if (!parola.empty()) {
                parola.pop_back();
                cout << "\b \b";
            }
        }
        else {
            parola.push_back(ch);
            cout << '*'; // afisare * in loc de litere
        }
    }
    cout << endl;
    return parola;
}

bool autentificare() {
    const string parolaCorecta = "travel";
    int incercari = 3;
    while (incercari > 0) {
        string parola = citesteParola("Introdu parola pentru acces: ");
        if (parola == parolaCorecta) {
            cout << "Autentificare reusita!\n";
            return true;
        }
        incercari--;
        cout << "Parola gresita! Mai ai " << incercari << " incercari.\n";
    }
    return false;
}

// meniu
void meniu() {
    vector<Camera> hotel;
    incarcaDinFisier(hotel);
    int opt;
    do {
        cout << "\n    BINE AI VENIT LA GLENSTONE LODGE!    \n"
            << "1. Afiseaza toate camerele\n"
            << "2. Afiseaza camere libere\n"
            << "3. Rezerva camera\n"
            << "4. Elibereaza camera\n"
            << "5. Cauta client\n"
            << "6. Genereaza raport\n"
            << "7. Salveaza manual\n"
            << "0. Iesire\n"
            << "Optiune: ";
        cin >> opt;
        switch (opt) {
        case 1: afisareToateCamerele(hotel); break;
        case 2: afisareCamereLibere(hotel); break;
        case 3: rezervaCamera(hotel); break;
        case 4: elibereazaCamera(hotel); break;
        case 5: cautaClient(hotel); break;
        case 6: genereazaRaport(hotel); break;
        case 7: salveazaInFisier(hotel); cout << "Salvat in hotel.txt\n"; break;
        case 0: salveazaInFisier(hotel); cout << "La revedere!\n"; break;
        default: cout << "Optiune invalida!\n";
        }
    } while (opt != 0);
}

int main() {
    cout << "Pornire sistem gestiune hotel...\n";
    
    if (autentificare()) {
        meniu();
    }
    else {
        cout << "Acces interzis.\n";
    }
    return 0;
}