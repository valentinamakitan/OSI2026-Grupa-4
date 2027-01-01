#include "registracije.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>

using namespace std;

static vector<string> podijeliCSV(const string& linija) {
    vector<string> kolone;
    stringstream ss(linija);
    string dio;
    while (getline(ss, dio, ',')) {
        kolone.push_back(dio);
    }
    return kolone;
}

static string formatirajSada(const char* format) {
    time_t sada = time(nullptr);
    char bafer[25];
    strftime(bafer, sizeof(bafer), format, localtime(&sada));
    return bafer;
}

// Dio JMBG-ova u bazi je bez pocetne nule, pa ih poredimo bez nula na pocetku
static string bezNula(string s) {
    s.erase(0, s.find_first_not_of('0'));
    return s;
}

bool postojiDuplikat(const string& jmbg, const string& brojKnjizice, const string& putanjaPacijenti) {
    ifstream fajl(putanjaPacijenti);
    if (!fajl.is_open()) return false;

    string linija;
    getline(fajl, linija); // preskoci zaglavlje

    while (getline(fajl, linija)) {
        if (linija.empty()) continue;
        if (linija.back() == '\r') linija.pop_back();

        vector<string> k = podijeliCSV(linija);
        if (k.size() < 3) continue;

        if (bezNula(k[1]) == bezNula(jmbg) || k[2] == brojKnjizice) {
            return true;
        }
    }
    return false;
}

bool jeValidanIzabraniLjekar(int ljekarId, const string& putanjaLjekari) {
    ifstream fajl(putanjaLjekari);
    if (!fajl.is_open()) return false;

    string linija;
    getline(fajl, linija); // preskoci zaglavlje

    while (getline(fajl, linija)) {
        if (linija.empty()) continue;
        if (linija.back() == '\r') linija.pop_back();

        vector<string> k = podijeliCSV(linija);
        if (k.size() < 3) continue;

        if (atoi(k[0].c_str()) == ljekarId &&
            k[1] == "Porodicna medicina" &&
            k[2] == "1") {
            return true;
        }
    }
    return false;
}

static int sljedeciKorisnikId(const string& putanjaKorisnici) {
    ifstream fajl(putanjaKorisnici);
    string linija;
    getline(fajl, linija); // preskoci zaglavlje

    int maxId = 0;
    while (getline(fajl, linija)) {
        int id = atoi(linija.c_str()); // cita broj do prvog zareza
        if (id > maxId) maxId = id;
    }
    return maxId + 1;
}

RezultatRegistracije registrujPacijenta(
    const NoviPacijent& np,
    const string& putanjaKorisnici,
    const string& putanjaPacijenti,
    const string& putanjaLjekari
) {
    if (np.ime.empty() || np.prezime.empty() || np.jmbg.empty() ||
        np.brojKnjizice.empty() || np.email.empty() || np.telefon.empty()) {
        return {false, -1, "Greska: Sva polja su obavezna."};
    }

    if (np.jmbg.length() != 13 ||
        np.jmbg.find_first_not_of("0123456789") != string::npos) {
        return {false, -1, "Greska: JMBG mora imati tacno 13 cifara."};
    }

    // zarez ili novi red bi pokvarili CSV
    for (const string& s : {np.ime, np.prezime, np.brojKnjizice, np.email, np.telefon}) {
        if (s.find_first_of(",\r\n") != string::npos) {
            return {false, -1, "Greska: Zarez nije dozvoljen u podacima."};
        }
    }

    if (postojiDuplikat(np.jmbg, np.brojKnjizice, putanjaPacijenti)) {
        return {false, -1, "Upozorenje: Pacijent sa ovim JMBG-om ili brojem knjizice vec postoji."};
    }

    if (!jeValidanIzabraniLjekar(np.izabraniLjekarId, putanjaLjekari)) {
        return {false, -1, "Greska: Izabrani ljekar nije aktivan ljekar porodicne medicine."};
    }

    // otvaramo oba fajla prije upisa, da ne ostane nalog bez pacijenta
    ofstream outK(putanjaKorisnici, ios::app);
    ofstream outP(putanjaPacijenti, ios::app);
    if (!outK.is_open() || !outP.is_open()) {
        return {false, -1, "Greska: Nije moguce upisati u bazu."};
    }

    int noviId = sljedeciKorisnikId(putanjaKorisnici);
    string korisnickoIme = "pac_" + to_string(noviId);
    string lozinkaHash = "hash_" + to_string(noviId);

    outK << noviId << ",1," << korisnickoIme << "," << lozinkaHash << ","
         << np.ime << "," << np.prezime << "," << np.email << "," << np.telefon
         << ",1," << formatirajSada("%d.%m.%Y %H:%M") << "\n";

    outP << noviId << "," << np.jmbg << "," << np.brojKnjizice << ","
         << np.izabraniLjekarId << "," << formatirajSada("%d.%m.%Y") << ",0,0\n";

    return {true, noviId, "Pacijent uspjesno registrovan! Novi ID: " + to_string(noviId)};
}