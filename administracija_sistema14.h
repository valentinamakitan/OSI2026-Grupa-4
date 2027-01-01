#ifndef ADMINISTRACIJA_SISTEMA14_H
#define ADMINISTRACIJA_SISTEMA14_H

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

class PutanjeAdministracije {
private:
    std::string korijen;

public:
    explicit PutanjeAdministracije(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : korijen(korijenBaze) {}

    std::string korisniciCsv() const { return korijen + "/podaci_csv/korisnici.csv"; }
    std::string ljekariCsv() const { return korijen + "/podaci_csv/ljekari.csv"; }
    std::string ambulanteCsv() const { return korijen + "/podaci_csv/ambulante.csv"; }
    std::string sifarnikDijagnozaCsv() const { return korijen + "/podaci_csv/sifarnik_dijagnoza.csv"; }
    std::string sifarnikLijekovaCsv() const { return korijen + "/podaci_csv/sifarnik_lijekova.csv"; }
    std::string ulogeCsv() const { return korijen + "/podaci_csv/uloge.csv"; }
    std::string konfiguracijaTxt() const { return korijen + "/konfiguracija/konfiguracija.txt"; }
};

class NalogOsoblja {
private:
    std::string id;
    std::string ime;
    std::string prezime;
    std::string uloga;
    std::string specijalnost;
    int aktivan;

public:
    NalogOsoblja() : aktivan(1) {}

    NalogOsoblja(
        const std::string& idKorisnika,
        const std::string& imeK,
        const std::string& prezimeK,
        const std::string& ulogaK,
        const std::string& spec,
        int akt
    )
        : id(idKorisnika), ime(imeK), prezime(prezimeK), uloga(ulogaK), specijalnost(spec), aktivan(akt) {}

    const std::string& getId() const { return id; }
    const std::string& getIme() const { return ime; }
    const std::string& getPrezime() const { return prezime; }
    const std::string& getUloga() const { return uloga; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    int getAktivan() const { return aktivan; }

    void setIme(const std::string& v) { ime = v; }
    void setPrezime(const std::string& v) { prezime = v; }
    void setUloga(const std::string& v) { uloga = v; }
    void setSpecijalnost(const std::string& v) { specijalnost = v; }
    void deaktiviraj() { aktivan = 0; }
    void aktiviraj() { aktivan = 1; }
};

class AmbulantaZapis {
private:
    std::string id;
    std::string naziv;
    std::string lokacija;
    int aktivna;

public:
    AmbulantaZapis() : aktivna(1) {}

    AmbulantaZapis(const std::string& idAmb, const std::string& nazivAmb, const std::string& lok, int akt)
        : id(idAmb), naziv(nazivAmb), lokacija(lok), aktivna(akt) {}

    const std::string& getId() const { return id; }
    const std::string& getNaziv() const { return naziv; }
    const std::string& getLokacija() const { return lokacija; }
    int getAktivan() const { return aktivna; }

    void setNaziv(const std::string& v) { naziv = v; }
    void setLokacija(const std::string& v) { lokacija = v; }
    void deaktiviraj() { aktivna = 0; }
    void aktiviraj() { aktivna = 1; }
};

class DijagnozaSifarnikZapis {
private:
    std::string sifra;
    std::string naziv;
    int aktivna;

public:
    DijagnozaSifarnikZapis() : aktivna(1) {}

    DijagnozaSifarnikZapis(const std::string& s, const std::string& n, int a)
        : sifra(s), naziv(n), aktivna(a) {}

    const std::string& getSifra() const { return sifra; }
    const std::string& getNaziv() const { return naziv; }
    int getAktivna() const { return aktivna; }

    void setNaziv(const std::string& v) { naziv = v; }
    void deaktiviraj() { aktivna = 0; }
    void aktiviraj() { aktivna = 1; }
};

class LijekSifarnikZapis {
private:
    std::string sifra;
    std::string naziv;
    std::string oblik;
    int aktivan;

public:
    LijekSifarnikZapis() : aktivan(1) {}

    LijekSifarnikZapis(const std::string& s, const std::string& n, const std::string& o, int a)
        : sifra(s), naziv(n), oblik(o), aktivan(a) {}

    const std::string& getSifra() const { return sifra; }
    const std::string& getNaziv() const { return naziv; }
    const std::string& getOblik() const { return oblik; }
    int getAktivan() const { return aktivan; }

    void setNaziv(const std::string& v) { naziv = v; }
    void setOblik(const std::string& v) { oblik = v; }
    void deaktiviraj() { aktivan = 0; }
    void aktiviraj() { aktivan = 1; }
};

class RezultatAdministracije {
private:
    bool uspjeh;
    std::string poruka;

public:
    RezultatAdministracije() : uspjeh(false) {}
    RezultatAdministracije(bool ok, const std::string& msg) : uspjeh(ok), poruka(msg) {}

    bool jeUspjesno() const { return uspjeh; }
    const std::string& getPoruka() const { return poruka; }
};

class AdministracijaSistema {
private:
    PutanjeAdministracije putanje;
    NalogOsoblja* nalozi;
    int brojNaloga;
    int kapacitetNaloga;

    AmbulantaZapis* ambulante;
    int brojAmbulanti;
    int kapacitetAmbulanti;

    DijagnozaSifarnikZapis* dijagnoze;
    int brojDijagnoza;
    int kapacitetDijagnoza;

    LijekSifarnikZapis* lijekovi;
    int brojLijekova;
    int kapacitetLijekova;

    std::string zaglavljeKorisnici;
    std::string zaglavljeLjekari;
    std::string zaglavljeAmbulante;
    std::string zaglavljeDijagnoze;
    std::string zaglavljeLijekovi;

    static std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
            ++start;
        }
        size_t end = s.size();
        while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
            --end;
        }
        return s.substr(start, end - start);
    }

    static std::string naMalaSlova(const std::string& s) {
        std::string r = s;
        for (size_t i = 0; i < r.size(); ++i) {
            r[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(r[i])));
        }
        return r;
    }

    static char detektujSeparator(const std::string& linija) {
        int tackaZarez = 0;
        int zarez = 0;
        bool uNavodnicima = false;
        for (size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') {
                uNavodnicima = !uNavodnicima;
            } else if (!uNavodnicima) {
                if (c == ';') ++tackaZarez;
                else if (c == ',') ++zarez;
            }
        }
        return (tackaZarez > zarez) ? ';' : ',';
    }

    static int podijeliCsv(const std::string& linija, std::string* kolone, int maxKolona) {
        char sep = detektujSeparator(linija);
        int brojac = 0;
        std::string token;
        bool uNavodnicima = false;
        for (size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') {
                if (uNavodnicima && i + 1 < linija.size() && linija[i + 1] == '"') {
                    token += '"';
                    ++i;
                } else {
                    uNavodnicima = !uNavodnicima;
                }
            } else if (c == sep && !uNavodnicima) {
                if (brojac < maxKolona) {
                    kolone[brojac++] = trim(token);
                }
                token.clear();
            } else {
                token += c;
            }
        }
        if (brojac < maxKolona) {
            kolone[brojac++] = trim(token);
        }
        return brojac;
    }

    static std::string escapeCsv(const std::string& polje) {
        bool trebaNavodnike = false;
        for (size_t i = 0; i < polje.size(); ++i) {
            char c = polje[i];
            if (c == ',' || c == ';' || c == '"' || c == '\n' || c == '\r') {
                trebaNavodnike = true;
                break;
            }
        }
        if (!trebaNavodnike) return polje;

        std::string out = "\"";
        for (size_t i = 0; i < polje.size(); ++i) {
            if (polje[i] == '"') out += "\"\"";
            else out += polje[i];
        }
        out += "\"";
        return out;
    }

    static int sigurnoStoi(const std::string& s, int podrazumijevano = 1) {
        std::string t = trim(s);
        if (t.empty()) return podrazumijevano;
        try {
            return std::stoi(t);
        } catch (...) {
            return podrazumijevano;
        }
    }

    static bool jeAdministrator(const std::string& uloga) {
        std::string u = naMalaSlova(trim(uloga));
        return u == "administrator" || u == "admin";
    }

    static bool jeUlogaLjekara(const std::string& uloga) {
        std::string u = naMalaSlova(trim(uloga));
        return u.find("ljekar") != std::string::npos;
    }

    void oslobodi() {
        delete[] nalozi; nalozi = nullptr; brojNaloga = 0; kapacitetNaloga = 0;
        delete[] ambulante; ambulante = nullptr; brojAmbulanti = 0; kapacitetAmbulanti = 0;
        delete[] dijagnoze; dijagnoze = nullptr; brojDijagnoza = 0; kapacitetDijagnoza = 0;
        delete[] lijekovi; lijekovi = nullptr; brojLijekova = 0; kapacitetLijekova = 0;
    }

    void osigurajKapacitetNalozi() {
        if (brojNaloga < kapacitetNaloga) return;
        int nk = (kapacitetNaloga == 0) ? 32 : kapacitetNaloga * 2;
        NalogOsoblja* nov = new NalogOsoblja[nk];
        for (int i = 0; i < brojNaloga; ++i) nov[i] = nalozi[i];
        delete[] nalozi;
        nalozi = nov;
        kapacitetNaloga = nk;
    }

    void osigurajKapacitetAmbulante() {
        if (brojAmbulanti < kapacitetAmbulanti) return;
        int nk = (kapacitetAmbulanti == 0) ? 16 : kapacitetAmbulanti * 2;
        AmbulantaZapis* nov = new AmbulantaZapis[nk];
        for (int i = 0; i < brojAmbulanti; ++i) nov[i] = ambulante[i];
        delete[] ambulante;
        ambulante = nov;
        kapacitetAmbulanti = nk;
    }

    void osigurajKapacitetDijagnoze() {
        if (brojDijagnoza < kapacitetDijagnoza) return;
        int nk = (kapacitetDijagnoza == 0) ? 64 : kapacitetDijagnoza * 2;
        DijagnozaSifarnikZapis* nov = new DijagnozaSifarnikZapis[nk];
        for (int i = 0; i < brojDijagnoza; ++i) nov[i] = dijagnoze[i];
        delete[] dijagnoze;
        dijagnoze = nov;
        kapacitetDijagnoza = nk;
    }

    void osigurajKapacitetLijekova() {
        if (brojLijekova < kapacitetLijekova) return;
        int nk = (kapacitetLijekova == 0) ? 64 : kapacitetLijekova * 2;
        LijekSifarnikZapis* nov = new LijekSifarnikZapis[nk];
        for (int i = 0; i < brojLijekova; ++i) nov[i] = lijekovi[i];
        delete[] lijekovi;
        lijekovi = nov;
        kapacitetLijekova = nk;
    }

    void kopirajIz(const AdministracijaSistema& drugi) {
        putanje = drugi.putanje;
        zaglavljeKorisnici = drugi.zaglavljeKorisnici;
        zaglavljeLjekari = drugi.zaglavljeLjekari;
        zaglavljeAmbulante = drugi.zaglavljeAmbulante;
        zaglavljeDijagnoze = drugi.zaglavljeDijagnoze;
        zaglavljeLijekovi = drugi.zaglavljeLijekovi;

        brojNaloga = drugi.brojNaloga;
        kapacitetNaloga = drugi.kapacitetNaloga;
        nalozi = (kapacitetNaloga > 0) ? new NalogOsoblja[kapacitetNaloga] : nullptr;
        for (int i = 0; i < brojNaloga; ++i) nalozi[i] = drugi.nalozi[i];

        brojAmbulanti = drugi.brojAmbulanti;
        kapacitetAmbulanti = drugi.kapacitetAmbulanti;
        ambulante = (kapacitetAmbulanti > 0) ? new AmbulantaZapis[kapacitetAmbulanti] : nullptr;
        for (int i = 0; i < brojAmbulanti; ++i) ambulante[i] = drugi.ambulante[i];

        brojDijagnoza = drugi.brojDijagnoza;
        kapacitetDijagnoza = drugi.kapacitetDijagnoza;
        dijagnoze = (kapacitetDijagnoza > 0) ? new DijagnozaSifarnikZapis[kapacitetDijagnoza] : nullptr;
        for (int i = 0; i < brojDijagnoza; ++i) dijagnoze[i] = drugi.dijagnoze[i];

        brojLijekova = drugi.brojLijekova;
        kapacitetLijekova = drugi.kapacitetLijekova;
        lijekovi = (kapacitetLijekova > 0) ? new LijekSifarnikZapis[kapacitetLijekova] : nullptr;
        for (int i = 0; i < brojLijekova; ++i) lijekovi[i] = drugi.lijekovi[i];
    }

    void ucitajNalogeiLjekare() {
        zaglavljeKorisnici = "id,ime,prezime,uloga,aktivan";
        zaglavljeLjekari = "korisnik_id,specijalnost,aktivan";

        std::ifstream fk(putanje.korisniciCsv().c_str());
        if (fk.is_open()) {
            std::string linija;
            bool prvi = true;
            while (std::getline(fk, linija)) {
                linija = trim(linija);
                if (linija.empty()) continue;
                if (prvi) { zaglavljeKorisnici = linija; prvi = false; continue; }
                std::string kol[10];
                int n = podijeliCsv(linija, kol, 10);
                if (n < 3) continue;
                std::string uloga = (n >= 4) ? kol[3] : "";
                int akt = (n >= 5) ? sigurnoStoi(kol[4], 1) : 1;
                osigurajKapacitetNalozi();
                nalozi[brojNaloga++] = NalogOsoblja(kol[0], kol[1], kol[2], uloga, "", akt);
            }
        }

        std::ifstream fl(putanje.ljekariCsv().c_str());
        if (fl.is_open()) {
            std::string linija;
            bool prvi = true;
            while (std::getline(fl, linija)) {
                linija = trim(linija);
                if (linija.empty()) continue;
                if (prvi) { zaglavljeLjekari = linija; prvi = false; continue; }
                std::string kol[6];
                int n = podijeliCsv(linija, kol, 6);
                if (n < 2) continue;
                int akt = (n >= 3) ? sigurnoStoi(kol[2], 1) : 1;
                int idx = pronadjiNalog(kol[0]);
                if (idx != -1) {
                    nalozi[idx].setSpecijalnost(kol[1]);
                    if (akt == 0) nalozi[idx].deaktiviraj();
                    else nalozi[idx].aktiviraj();
                } else {
                    osigurajKapacitetNalozi();
                    nalozi[brojNaloga++] = NalogOsoblja(kol[0], "", "", "Ljekar", kol[1], akt);
                }
            }
        }
    }

    void ucitajAmbulante() {
        zaglavljeAmbulante = "id,naziv,lokacija,aktivan";
        std::ifstream f(putanje.ambulanteCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeAmbulante = linija; prvi = false; continue; }
            std::string kol[6];
            int n = podijeliCsv(linija, kol, 6);
            if (n < 2) continue;
            std::string lok = (n >= 3) ? kol[2] : "";
            int akt = (n >= 4) ? sigurnoStoi(kol[3], 1) : 1;
            osigurajKapacitetAmbulante();
            ambulante[brojAmbulanti++] = AmbulantaZapis(kol[0], kol[1], lok, akt);
        }
    }

    void ucitajDijagnoze() {
        zaglavljeDijagnoze = "sifra,naziv,aktivna";
        std::ifstream f(putanje.sifarnikDijagnozaCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeDijagnoze = linija; prvi = false; continue; }
            std::string kol[6];
            int n = podijeliCsv(linija, kol, 6);
            if (n < 2) continue;
            int akt = (n >= 3) ? sigurnoStoi(kol[2], 1) : 1;
            osigurajKapacitetDijagnoze();
            dijagnoze[brojDijagnoza++] = DijagnozaSifarnikZapis(kol[0], kol[1], akt);
        }
    }

    void ucitajLijekove() {
        zaglavljeLijekovi = "sifra,naziv,oblik,aktivan";
        std::ifstream f(putanje.sifarnikLijekovaCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeLijekovi = linija; prvi = false; continue; }
            std::string kol[6];
            int n = podijeliCsv(linija, kol, 6);
            if (n < 2) continue;
            std::string oblik = (n >= 3) ? kol[2] : "";
            int akt = (n >= 4) ? sigurnoStoi(kol[3], 1) : 1;
            osigurajKapacitetLijekova();
            lijekovi[brojLijekova++] = LijekSifarnikZapis(kol[0], kol[1], oblik, akt);
        }
    }

    int pronadjiNalog(const std::string& id) const {
        std::string trazeni = trim(id);
        for (int i = 0; i < brojNaloga; ++i) {
            if (trim(nalozi[i].getId()) == trazeni) return i;
        }
        return -1;
    }

    int pronadjiAmbulantu(const std::string& id) const {
        std::string trazeni = trim(id);
        for (int i = 0; i < brojAmbulanti; ++i) {
            if (trim(ambulante[i].getId()) == trazeni) return i;
        }
        return -1;
    }

    int pronadjiDijagnozu(const std::string& sifra) const {
        std::string trazena = trim(sifra);
        for (int i = 0; i < brojDijagnoza; ++i) {
            if (trim(dijagnoze[i].getSifra()) == trazena) return i;
        }
        return -1;
    }

    int pronadjiLijek(const std::string& sifra) const {
        std::string trazena = trim(sifra);
        for (int i = 0; i < brojLijekova; ++i) {
            if (trim(lijekovi[i].getSifra()) == trazena) return i;
        }
        return -1;
    }

    bool sacuvajNalogeILjekare() const {
        std::ofstream fk(putanje.korisniciCsv().c_str());
        if (!fk.is_open()) return false;
        fk << zaglavljeKorisnici << "\n";
        for (int i = 0; i < brojNaloga; ++i) {
            fk << escapeCsv(nalozi[i].getId()) << ","
               << escapeCsv(nalozi[i].getIme()) << ","
               << escapeCsv(nalozi[i].getPrezime()) << ","
               << escapeCsv(nalozi[i].getUloga()) << ","
               << nalozi[i].getAktivan() << "\n";
        }
        fk.close();

        std::ofstream fl(putanje.ljekariCsv().c_str());
        if (!fl.is_open()) return false;
        fl << zaglavljeLjekari << "\n";
        for (int i = 0; i < brojNaloga; ++i) {
            if (!trim(nalozi[i].getSpecijalnost()).empty() || jeUlogaLjekara(nalozi[i].getUloga())) {
                fl << escapeCsv(nalozi[i].getId()) << ","
                   << escapeCsv(nalozi[i].getSpecijalnost()) << ","
                   << nalozi[i].getAktivan() << "\n";
            }
        }
        fl.close();
        return true;
    }

    bool sacuvajAmbulante() const {
        std::ofstream f(putanje.ambulanteCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeAmbulante << "\n";
        for (int i = 0; i < brojAmbulanti; ++i) {
            f << escapeCsv(ambulante[i].getId()) << ","
              << escapeCsv(ambulante[i].getNaziv()) << ","
              << escapeCsv(ambulante[i].getLokacija()) << ","
              << ambulante[i].getAktivan() << "\n";
        }
        f.close();
        return true;
    }

    bool sacuvajDijagnoze() const {
        std::ofstream f(putanje.sifarnikDijagnozaCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeDijagnoze << "\n";
        for (int i = 0; i < brojDijagnoza; ++i) {
            f << escapeCsv(dijagnoze[i].getSifra()) << ","
              << escapeCsv(dijagnoze[i].getNaziv()) << ","
              << dijagnoze[i].getAktivna() << "\n";
        }
        f.close();
        return true;
    }

    bool sacuvajLijekove() const {
        std::ofstream f(putanje.sifarnikLijekovaCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeLijekovi << "\n";
        for (int i = 0; i < brojLijekova; ++i) {
            f << escapeCsv(lijekovi[i].getSifra()) << ","
              << escapeCsv(lijekovi[i].getNaziv()) << ","
              << escapeCsv(lijekovi[i].getOblik()) << ","
              << lijekovi[i].getAktivan() << "\n";
        }
        f.close();
        return true;
    }

public:
    explicit AdministracijaSistema(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : putanje(korijenBaze),
          nalozi(nullptr), brojNaloga(0), kapacitetNaloga(0),
          ambulante(nullptr), brojAmbulanti(0), kapacitetAmbulanti(0),
          dijagnoze(nullptr), brojDijagnoza(0), kapacitetDijagnoza(0),
          lijekovi(nullptr), brojLijekova(0), kapacitetLijekova(0) {}

    AdministracijaSistema(const AdministracijaSistema& drugi)
        : putanje(drugi.putanje),
          nalozi(nullptr), brojNaloga(0), kapacitetNaloga(0),
          ambulante(nullptr), brojAmbulanti(0), kapacitetAmbulanti(0),
          dijagnoze(nullptr), brojDijagnoza(0), kapacitetDijagnoza(0),
          lijekovi(nullptr), brojLijekova(0), kapacitetLijekova(0) {
        kopirajIz(drugi);
    }

    AdministracijaSistema& operator=(const AdministracijaSistema& drugi) {
        if (this != &drugi) {
            oslobodi();
            kopirajIz(drugi);
        }
        return *this;
    }

    ~AdministracijaSistema() { oslobodi(); }

    void ucitajIzBaze() {
        oslobodi();
        ucitajNalogeiLjekare();
        ucitajAmbulante();
        ucitajDijagnoze();
        ucitajLijekove();
    }

    RezultatAdministracije dodajNalogOsoblja(const std::string& ulogaKorisnika, const NalogOsoblja& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen: samo administrator moze upravljati nalozima.");
        }
        if (trim(zapis.getId()).empty() || trim(zapis.getUloga()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan zapis naloga (nedostaje ID ili uloga).");
        }
        if (pronadjiNalog(zapis.getId()) != -1) {
            return RezultatAdministracije(false, "Upozorenje: dupli zapis naloga osoblja.");
        }
        osigurajKapacitetNalozi();
        nalozi[brojNaloga++] = zapis;
        if (!sacuvajNalogeILjekare()) {
            return RezultatAdministracije(false, "Greska pri cuvanju naloga u datoteku.");
        }
        return RezultatAdministracije(true, "Nalog osoblja je dodat i sacuvan.");
    }

    RezultatAdministracije izmijeniNalogOsoblja(const std::string& ulogaKorisnika, const NalogOsoblja& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen: samo administrator moze upravljati nalozima.");
        }
        int idx = pronadjiNalog(zapis.getId());
        if (idx == -1) {
            return RezultatAdministracije(false, "Upozorenje: nalog sa trazenim ID-om ne postoji.");
        }
        if (trim(zapis.getUloga()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan zapis naloga.");
        }
        nalozi[idx] = zapis;
        if (!sacuvajNalogeILjekare()) {
            return RezultatAdministracije(false, "Greska pri cuvanju izmjena naloga.");
        }
        return RezultatAdministracije(true, "Nalog osoblja je azuriran.");
    }

    RezultatAdministracije deaktivirajNalogOsoblja(const std::string& ulogaKorisnika, const std::string& id) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen: samo administrator moze deaktivirati naloge.");
        }
        int idx = pronadjiNalog(id);
        if (idx == -1) {
            return RezultatAdministracije(false, "Upozorenje: nalog ne postoji.");
        }
        nalozi[idx].deaktiviraj();
        if (!sacuvajNalogeILjekare()) {
            return RezultatAdministracije(false, "Greska pri cuvanju deaktiviranog naloga.");
        }
        return RezultatAdministracije(true, "Nalog je deaktiviran i sacuvan u istoriji.");
    }

    RezultatAdministracije dodajAmbulantu(const std::string& ulogaKorisnika, const AmbulantaZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        if (trim(zapis.getId()).empty() || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan zapis ambulante.");
        }
        if (pronadjiAmbulantu(zapis.getId()) != -1) {
            return RezultatAdministracije(false, "Upozorenje: dupli zapis ambulante.");
        }
        osigurajKapacitetAmbulante();
        ambulante[brojAmbulanti++] = zapis;
        if (!sacuvajAmbulante()) {
            return RezultatAdministracije(false, "Greska pri cuvanju ambulante.");
        }
        return RezultatAdministracije(true, "Ambulanta je dodata i sacuvana.");
    }

    RezultatAdministracije izmijeniAmbulantu(const std::string& ulogaKorisnika, const AmbulantaZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiAmbulantu(zapis.getId());
        if (idx == -1 || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan ili nepostojeci zapis ambulante.");
        }
        ambulante[idx] = zapis;
        if (!sacuvajAmbulante()) {
            return RezultatAdministracije(false, "Greska pri cuvanju izmjena ambulante.");
        }
        return RezultatAdministracije(true, "Ambulanta je azurirana.");
    }

    RezultatAdministracije deaktivirajAmbulantu(const std::string& ulogaKorisnika, const std::string& id) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiAmbulantu(id);
        if (idx == -1) {
            return RezultatAdministracije(false, "Upozorenje: ambulanta ne postoji.");
        }
        ambulante[idx].deaktiviraj();
        if (!sacuvajAmbulante()) {
            return RezultatAdministracije(false, "Greska pri cuvanju deaktivacije ambulante.");
        }
        return RezultatAdministracije(true, "Ambulanta je deaktivirana.");
    }

    RezultatAdministracije dodajDijagnozu(const std::string& ulogaKorisnika, const DijagnozaSifarnikZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        if (trim(zapis.getSifra()).empty() || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan zapis dijagnoze.");
        }
        if (pronadjiDijagnozu(zapis.getSifra()) != -1) {
            return RezultatAdministracije(false, "Upozorenje: dupli zapis dijagnoze.");
        }
        osigurajKapacitetDijagnoze();
        dijagnoze[brojDijagnoza++] = zapis;
        if (!sacuvajDijagnoze()) {
            return RezultatAdministracije(false, "Greska pri cuvanju sifarnika dijagnoza.");
        }
        return RezultatAdministracije(true, "Dijagnoza je dodata u sifarnik.");
    }

    RezultatAdministracije izmijeniDijagnozu(const std::string& ulogaKorisnika, const DijagnozaSifarnikZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiDijagnozu(zapis.getSifra());
        if (idx == -1 || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravna ili nepostojeca dijagnoza.");
        }
        dijagnoze[idx] = zapis;
        if (!sacuvajDijagnoze()) {
            return RezultatAdministracije(false, "Greska pri cuvanju izmjena dijagnoze.");
        }
        return RezultatAdministracije(true, "Dijagnoza je azurirana.");
    }

    RezultatAdministracije deaktivirajDijagnozu(const std::string& ulogaKorisnika, const std::string& sifra) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiDijagnozu(sifra);
        if (idx == -1) {
            return RezultatAdministracije(false, "Upozorenje: dijagnoza ne postoji.");
        }
        dijagnoze[idx].deaktiviraj();
        if (!sacuvajDijagnoze()) {
            return RezultatAdministracije(false, "Greska pri cuvanju deaktivacije dijagnoze.");
        }
        return RezultatAdministracije(true, "Dijagnoza je deaktivirana.");
    }

    RezultatAdministracije dodajLijek(const std::string& ulogaKorisnika, const LijekSifarnikZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        if (trim(zapis.getSifra()).empty() || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan zapis lijeka.");
        }
        if (pronadjiLijek(zapis.getSifra()) != -1) {
            return RezultatAdministracije(false, "Upozorenje: dupli zapis lijeka.");
        }
        osigurajKapacitetLijekova();
        lijekovi[brojLijekova++] = zapis;
        if (!sacuvajLijekove()) {
            return RezultatAdministracije(false, "Greska pri cuvanju sifarnika lijekova.");
        }
        return RezultatAdministracije(true, "Lijek je dodat u sifarnik.");
    }

    RezultatAdministracije izmijeniLijek(const std::string& ulogaKorisnika, const LijekSifarnikZapis& zapis) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiLijek(zapis.getSifra());
        if (idx == -1 || trim(zapis.getNaziv()).empty()) {
            return RezultatAdministracije(false, "Upozorenje: neispravan ili nepostojeci lijek.");
        }
        lijekovi[idx] = zapis;
        if (!sacuvajLijekove()) {
            return RezultatAdministracije(false, "Greska pri cuvanju izmjena lijeka.");
        }
        return RezultatAdministracije(true, "Lijek je azuriran.");
    }

    RezultatAdministracije deaktivirajLijek(const std::string& ulogaKorisnika, const std::string& sifra) {
        if (!jeAdministrator(ulogaKorisnika)) {
            return RezultatAdministracije(false, "Pristup odbijen.");
        }
        int idx = pronadjiLijek(sifra);
        if (idx == -1) {
            return RezultatAdministracije(false, "Upozorenje: lijek ne postoji.");
        }
        lijekovi[idx].deaktiviraj();
        if (!sacuvajLijekove()) {
            return RezultatAdministracije(false, "Greska pri cuvanju deaktivacije lijeka.");
        }
        return RezultatAdministracije(true, "Lijek je deaktiviran.");
    }

    void prikaziPregledOblast(int oblast) const {
        if (oblast == 1) {
            std::cout << "\n--- Nalozi osoblja (" << brojNaloga << ") ---\n";
            for (int i = 0; i < brojNaloga; ++i) {
                std::cout << nalozi[i].getId() << " | " << nalozi[i].getIme() << " " << nalozi[i].getPrezime()
                          << " | " << nalozi[i].getUloga() << " | " << nalozi[i].getSpecijalnost()
                          << " | aktivan=" << nalozi[i].getAktivan() << "\n";
            }
        } else if (oblast == 2) {
            std::cout << "\n--- Ambulante (" << brojAmbulanti << ") ---\n";
            for (int i = 0; i < brojAmbulanti; ++i) {
                std::cout << ambulante[i].getId() << " | " << ambulante[i].getNaziv()
                          << " | " << ambulante[i].getLokacija()
                          << " | aktivan=" << ambulante[i].getAktivan() << "\n";
            }
        } else if (oblast == 3) {
            std::cout << "\n--- Sifarnik dijagnoza (" << brojDijagnoza << ") ---\n";
            for (int i = 0; i < brojDijagnoza; ++i) {
                std::cout << dijagnoze[i].getSifra() << " | " << dijagnoze[i].getNaziv()
                          << " | aktivna=" << dijagnoze[i].getAktivna() << "\n";
            }
        } else if (oblast == 4) {
            std::cout << "\n--- Sifarnik lijekova (" << brojLijekova << ") ---\n";
            for (int i = 0; i < brojLijekova; ++i) {
                std::cout << lijekovi[i].getSifra() << " | " << lijekovi[i].getNaziv()
                          << " | " << lijekovi[i].getOblik()
                          << " | aktivan=" << lijekovi[i].getAktivan() << "\n";
            }
        }
    }
};

#endif

