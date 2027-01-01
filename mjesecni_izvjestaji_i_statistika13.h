#ifndef MJESECNI_IZVJESTAJI_I_STATISTIKA13_H_INCLUDED
#define MJESECNI_IZVJESTAJI_I_STATISTIKA13_H_INCLUDED

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

class PutanjeBazeDomZdravlja {
private:
    std::string korijen;

public:
    explicit PutanjeBazeDomZdravlja(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : korijen(korijenBaze) {}

    std::string korisniciCsv() const { return korijen + "/podaci_csv/korisnici.csv"; }
    std::string ljekariCsv() const { return korijen + "/podaci_csv/ljekari.csv"; }
    std::string terminiCsv() const { return korijen + "/podaci_csv/termini.csv"; }
    std::string kartonZapisiCsv() const { return korijen + "/podaci_csv/karton_zapisi.csv"; }
    std::string sifarnikDijagnozaCsv() const { return korijen + "/podaci_csv/sifarnik_dijagnoza.csv"; }
    std::string izvjestajiPregledTxt() const { return korijen + "/logovi_i_izvjestaji_txt/mjesecni_izvjestaji_pregled.txt"; }
};

class ZapisKorisnika {
private:
    std::string id;
    std::string ime;
    std::string prezime;
    std::string uloga;

public:
    ZapisKorisnika() {}
    ZapisKorisnika(const std::string& idKorisnika, const std::string& imeK, const std::string& prezimeK, const std::string& ulogaK)
        : id(idKorisnika), ime(imeK), prezime(prezimeK), uloga(ulogaK) {}

    const std::string& getId() const { return id; }
    std::string getPunoIme() const {
        if (ime.empty() && prezime.empty()) return id;
        if (prezime.empty()) return ime;
        if (ime.empty()) return prezime;
        return ime + " " + prezime;
    }
    const std::string& getUloga() const { return uloga; }
};

class ZapisLjekara {
private:
    std::string korisnikId;
    std::string specijalnost;
    int aktivan;

public:
    ZapisLjekara() : aktivan(1) {}
    ZapisLjekara(const std::string& id, const std::string& spec, int akt)
        : korisnikId(id), specijalnost(spec), aktivan(akt) {}

    const std::string& getKorisnikId() const { return korisnikId; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    int getAktivan() const { return aktivan; }
};

class ZapisDijagnoze {
private:
    std::string sifra;
    std::string naziv;
    int aktivna;

public:
    ZapisDijagnoze() : aktivna(1) {}
    ZapisDijagnoze(const std::string& s, const std::string& n, int a)
        : sifra(s), naziv(n), aktivna(a) {}

    const std::string& getSifra() const { return sifra; }
    const std::string& getNaziv() const { return naziv; }
    int getAktivna() const { return aktivna; }
};

class ZapisTermina {
private:
    std::string id;
    std::string ljekarId;
    std::string datumVrijeme;
    std::string status;

public:
    ZapisTermina() {}
    ZapisTermina(const std::string& idTermina, const std::string& idLjekara, const std::string& dt, const std::string& st)
        : id(idTermina), ljekarId(idLjekara), datumVrijeme(dt), status(st) {}

    const std::string& getId() const { return id; }
    const std::string& getLjekarId() const { return ljekarId; }
    const std::string& getDatumVrijeme() const { return datumVrijeme; }
    const std::string& getStatus() const { return status; }
};

class ZapisKartona {
private:
    std::string id;
    std::string ljekarId;
    std::string datumVrijeme;
    std::string dijagnoza;

public:
    ZapisKartona() {}
    ZapisKartona(const std::string& idZapisa, const std::string& idLjekara, const std::string& dt, const std::string& diag)
        : id(idZapisa), ljekarId(idLjekara), datumVrijeme(dt), dijagnoza(diag) {}

    const std::string& getId() const { return id; }
    const std::string& getLjekarId() const { return ljekarId; }
    const std::string& getDatumVrijeme() const { return datumVrijeme; }
    const std::string& getDijagnoza() const { return dijagnoza; }
};

class StatistikaLjekara {
private:
    std::string ljekarId;
    std::string imePrezime;
    std::string specijalnost;
    int brojPregleda;
    int planiraniTermini;
    int aktivniTermini;
    int propusteniTermini;
    double iskoristenostPosto;

public:
    StatistikaLjekara()
        : brojPregleda(0), planiraniTermini(0), aktivniTermini(0), propusteniTermini(0), iskoristenostPosto(0.0) {}

    StatistikaLjekara(const std::string& id, const std::string& ime, const std::string& spec)
        : ljekarId(id), imePrezime(ime), specijalnost(spec),
          brojPregleda(0), planiraniTermini(0), aktivniTermini(0), propusteniTermini(0), iskoristenostPosto(0.0) {}

    void dodajTermin(const std::string& status) {
        ++planiraniTermini;
        if (status == "OBAVLJEN") {
            ++brojPregleda;
            ++aktivniTermini;
        } else if (status == "PROPUSTEN") {
            ++propusteniTermini;
            ++aktivniTermini;
        } else if (status == "ZAKAZAN") {
            ++aktivniTermini;
        }
    }

    void izracunajIskoristenost() {
        if (aktivniTermini > 0) {
            iskoristenostPosto = (static_cast<double>(brojPregleda) / static_cast<double>(aktivniTermini)) * 100.0;
        } else {
            iskoristenostPosto = 0.0;
        }
    }

    const std::string& getLjekarId() const { return ljekarId; }
    const std::string& getImePrezime() const { return imePrezime; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    int getBrojPregleda() const { return brojPregleda; }
    int getPlaniraniTermini() const { return planiraniTermini; }
    int getAktivniTermini() const { return aktivniTermini; }
    int getPropusteniTermini() const { return propusteniTermini; }
    double getIskoristenostPosto() const { return iskoristenostPosto; }
};

class StatistikaDijagnoze {
private:
    std::string sifra;
    std::string naziv;
    int brojPojavljivanja;

public:
    StatistikaDijagnoze() : brojPojavljivanja(0) {}
    StatistikaDijagnoze(const std::string& s, const std::string& n)
        : sifra(s), naziv(n), brojPojavljivanja(0) {}

    void uvecaj() { ++brojPojavljivanja; }

    const std::string& getSifra() const { return sifra; }
    const std::string& getNaziv() const { return naziv; }
    int getBrojPojavljivanja() const { return brojPojavljivanja; }
};

class MjesecniIzvjestaj {
private:
    int mjesec;
    int godina;
    bool imaPodataka;
    std::string obavjestenje;
    int ukupanBrojPregleda;
    int ukupanBrojPlaniranihTermina;
    int ukupanBrojAktivnihTermina;
    int ukupanBrojPropustenihTermina;
    double ukupnaIskoristenostPosto;
    StatistikaLjekara* ljekari;
    int brojLjekara;
    StatistikaDijagnoze* dijagnoze;
    int brojDijagnoza;

    void oslobodi() {
        delete[] ljekari;
        ljekari = nullptr;
        brojLjekara = 0;

        delete[] dijagnoze;
        dijagnoze = nullptr;
        brojDijagnoza = 0;
    }

    void kopirajIz(const MjesecniIzvjestaj& drugi) {
        mjesec = drugi.mjesec;
        godina = drugi.godina;
        imaPodataka = drugi.imaPodataka;
        obavjestenje = drugi.obavjestenje;
        ukupanBrojPregleda = drugi.ukupanBrojPregleda;
        ukupanBrojPlaniranihTermina = drugi.ukupanBrojPlaniranihTermina;
        ukupanBrojAktivnihTermina = drugi.ukupanBrojAktivnihTermina;
        ukupanBrojPropustenihTermina = drugi.ukupanBrojPropustenihTermina;
        ukupnaIskoristenostPosto = drugi.ukupnaIskoristenostPosto;
        brojLjekara = drugi.brojLjekara;
        brojDijagnoza = drugi.brojDijagnoza;

        if (brojLjekara > 0 && drugi.ljekari != nullptr) {
            ljekari = new StatistikaLjekara[brojLjekara];
            for (int i = 0; i < brojLjekara; ++i) {
                ljekari[i] = drugi.ljekari[i];
            }
        } else {
            ljekari = nullptr;
            brojLjekara = 0;
        }

        if (brojDijagnoza > 0 && drugi.dijagnoze != nullptr) {
            dijagnoze = new StatistikaDijagnoze[brojDijagnoza];
            for (int i = 0; i < brojDijagnoza; ++i) {
                dijagnoze[i] = drugi.dijagnoze[i];
            }
        } else {
            dijagnoze = nullptr;
            brojDijagnoza = 0;
        }
    }

public:
    MjesecniIzvjestaj()
        : mjesec(0), godina(0), imaPodataka(false), ukupanBrojPregleda(0),
          ukupanBrojPlaniranihTermina(0), ukupanBrojAktivnihTermina(0), ukupanBrojPropustenihTermina(0),
          ukupnaIskoristenostPosto(0.0), ljekari(nullptr), brojLjekara(0),
          dijagnoze(nullptr), brojDijagnoza(0) {}

    MjesecniIzvjestaj(int m, int g)
        : mjesec(m), godina(g), imaPodataka(false), ukupanBrojPregleda(0),
          ukupanBrojPlaniranihTermina(0), ukupanBrojAktivnihTermina(0), ukupanBrojPropustenihTermina(0),
          ukupnaIskoristenostPosto(0.0), ljekari(nullptr), brojLjekara(0),
          dijagnoze(nullptr), brojDijagnoza(0) {}

    MjesecniIzvjestaj(const MjesecniIzvjestaj& drugi)
        : mjesec(0), godina(0), imaPodataka(false), ukupanBrojPregleda(0),
          ukupanBrojPlaniranihTermina(0), ukupanBrojAktivnihTermina(0), ukupanBrojPropustenihTermina(0),
          ukupnaIskoristenostPosto(0.0), ljekari(nullptr), brojLjekara(0),
          dijagnoze(nullptr), brojDijagnoza(0) {
        kopirajIz(drugi);
    }

    MjesecniIzvjestaj& operator=(const MjesecniIzvjestaj& drugi) {
        if (this != &drugi) {
            oslobodi();
            kopirajIz(drugi);
        }
        return *this;
    }

    ~MjesecniIzvjestaj() { oslobodi(); }

    void postaviObavjestenje(const std::string& poruka) {
        imaPodataka = false;
        obavjestenje = poruka;
    }

    void popuni(
        const ZapisKorisnika* korisnici,
        int brojKorisnika,
        const ZapisLjekara* katalogLjekara,
        int brojKatalogLjekara,
        const ZapisDijagnoze* katalogDijagnoza,
        int brojKatalogDijagnoza,
        const ZapisTermina* termini,
        int brojTermina,
        const ZapisKartona* kartoni,
        int brojKartona
    ) {
        oslobodi();
        imaPodataka = false;
        obavjestenje.clear();
        ukupanBrojPregleda = 0;
        ukupanBrojPlaniranihTermina = 0;
        ukupanBrojAktivnihTermina = 0;
        ukupanBrojPropustenihTermina = 0;
        ukupnaIskoristenostPosto = 0.0;

        int maxLjekara = brojKatalogLjekara + brojTermina;
        if (maxLjekara <= 0 && brojKartona <= 0) {
            obavjestenje = "Obavjestenje: Nema podataka za izabrani period.";
            return;
        }

        ljekari = new StatistikaLjekara[maxLjekara > 0 ? maxLjekara : 1];
        dijagnoze = new StatistikaDijagnoze[brojKartona > 0 ? brojKartona : 1];

        auto nadjiLjekara = [&](const std::string& id) -> int {
            for (int i = 0; i < brojLjekara; ++i) {
                if (ljekari[i].getLjekarId() == id) {
                    return i;
                }
            }
            return -1;
        };

        auto nadjiImeLjekara = [&](const std::string& id) -> std::string {
            for (int i = 0; i < brojKorisnika; ++i) {
                if (korisnici[i].getId() == id) {
                    return korisnici[i].getPunoIme();
                }
            }
            return "Ljekar #" + id;
        };

        auto nadjiSpecijalnost = [&](const std::string& id) -> std::string {
            for (int i = 0; i < brojKatalogLjekara; ++i) {
                if (katalogLjekara[i].getKorisnikId() == id) {
                    return katalogLjekara[i].getSpecijalnost();
                }
            }
            return "";
        };

        auto nadjiNazivDijagnoze = [&](const std::string& sifra) -> std::string {
            for (int i = 0; i < brojKatalogDijagnoza; ++i) {
                if (katalogDijagnoza[i].getSifra() == sifra) {
                    return katalogDijagnoza[i].getNaziv();
                }
            }
            return sifra;
        };

        for (int i = 0; i < brojTermina; ++i) {
            int idx = nadjiLjekara(termini[i].getLjekarId());
            if (idx == -1) {
                idx = brojLjekara++;
                ljekari[idx] = StatistikaLjekara(
                    termini[i].getLjekarId(),
                    nadjiImeLjekara(termini[i].getLjekarId()),
                    nadjiSpecijalnost(termini[i].getLjekarId())
                );
            }
            ljekari[idx].dodajTermin(termini[i].getStatus());
        }

        for (int i = 0; i < brojKartona; ++i) {
            const std::string& sifra = kartoni[i].getDijagnoza();
            if (!sifra.empty()) {
                int idxD = -1;
                for (int j = 0; j < brojDijagnoza; ++j) {
                    if (dijagnoze[j].getSifra() == sifra) {
                        idxD = j;
                        break;
                    }
                }
                if (idxD == -1) {
                    idxD = brojDijagnoza++;
                    dijagnoze[idxD] = StatistikaDijagnoze(sifra, nadjiNazivDijagnoze(sifra));
                }
                dijagnoze[idxD].uvecaj();
            }
        }

        for (int i = 0; i < brojLjekara; ++i) {
            ljekari[i].izracunajIskoristenost();
            ukupanBrojPregleda += ljekari[i].getBrojPregleda();
            ukupanBrojPlaniranihTermina += ljekari[i].getPlaniraniTermini();
            ukupanBrojAktivnihTermina += ljekari[i].getAktivniTermini();
            ukupanBrojPropustenihTermina += ljekari[i].getPropusteniTermini();
        }

        if (ukupanBrojAktivnihTermina > 0) {
            ukupnaIskoristenostPosto =
                (static_cast<double>(ukupanBrojPregleda) / static_cast<double>(ukupanBrojAktivnihTermina)) * 100.0;
        }

        for (int i = 0; i < brojDijagnoza - 1; ++i) {
            for (int j = 0; j < brojDijagnoza - i - 1; ++j) {
                if (dijagnoze[j].getBrojPojavljivanja() < dijagnoze[j + 1].getBrojPojavljivanja()) {
                    StatistikaDijagnoze temp = dijagnoze[j];
                    dijagnoze[j] = dijagnoze[j + 1];
                    dijagnoze[j + 1] = temp;
                }
            }
        }

        imaPodataka = (brojLjekara > 0 || brojDijagnoza > 0);
        obavjestenje = imaPodataka
            ? "Mjesecni izvjestaj je uspjesno generisan."
            : "Obavjestenje: Nema podataka za izabrani period.";
    }

    void prikazi() const {
        std::cout << "\n======================================================\n";
        std::cout << "MJESECNI IZVJESTAJ I STATISTIKA ("
                  << std::setfill('0') << std::setw(2) << mjesec << "/"
                  << godina << ")\n";
        std::cout << "======================================================\n";

        if (!imaPodataka) {
            std::cout << obavjestenje << "\n";
            return;
        }

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Ukupan broj pregleda:          " << ukupanBrojPregleda << "\n";
        std::cout << "Ukupno planiranih termina:     " << ukupanBrojPlaniranihTermina << "\n";
        std::cout << "Aktivni termini (bez otkaz.):  " << ukupanBrojAktivnihTermina << "\n";
        std::cout << "Ukupna iskoristenost termina:  " << ukupnaIskoristenostPosto << "%\n";
        std::cout << "Ukupan broj propustenih term.: " << ukupanBrojPropustenihTermina << "\n";

        std::cout << "\n--- Pregledi i iskoristenost po ljekaru ---\n";
        for (int i = 0; i < brojLjekara; ++i) {
            std::cout << "  [" << ljekari[i].getLjekarId() << "] " << ljekari[i].getImePrezime();
            if (!ljekari[i].getSpecijalnost().empty()) {
                std::cout << " (" << ljekari[i].getSpecijalnost() << ")";
            }
            std::cout << " | Pregledi: " << ljekari[i].getBrojPregleda()
                      << " | Iskoristenost: " << ljekari[i].getIskoristenostPosto() << "%"
                      << " | Propusteni: " << ljekari[i].getPropusteniTermini() << "\n";
        }

        std::cout << "\n--- Najcesce dijagnoze ---\n";
        for (int i = 0; i < brojDijagnoza; ++i) {
            std::cout << "  " << (i + 1) << ". [" << dijagnoze[i].getSifra() << "] "
                      << dijagnoze[i].getNaziv() << " - "
                      << dijagnoze[i].getBrojPojavljivanja() << " zapisa\n";
        }
    }

    bool sacuvajUTxt(const std::string& putanjaIzlaza) const {
        if (!imaPodataka) {
            return false;
        }
        std::ofstream izlaz(putanjaIzlaza.c_str());
        if (!izlaz.is_open()) {
            return false;
        }
        izlaz << std::fixed << std::setprecision(2);
        izlaz << "Mjesecni izvjestaj: " << mjesec << "/" << godina << "\n";
        izlaz << "Ukupan broj pregleda: " << ukupanBrojPregleda << "\n";
        izlaz << "Ukupno planiranih termina: " << ukupanBrojPlaniranihTermina << "\n";
        izlaz << "Aktivni termini: " << ukupanBrojAktivnihTermina << "\n";
        izlaz << "Iskoristenost termina: " << ukupnaIskoristenostPosto << "%\n";
        izlaz << "Propusteni termini: " << ukupanBrojPropustenihTermina << "\n\n";
        for (int i = 0; i < brojLjekara; ++i) {
            izlaz << ljekari[i].getLjekarId() << ";" << ljekari[i].getImePrezime() << ";"
                  << ljekari[i].getSpecijalnost() << ";" << ljekari[i].getBrojPregleda() << ";"
                  << ljekari[i].getIskoristenostPosto() << ";" << ljekari[i].getPropusteniTermini() << "\n";
        }
        izlaz.close();
        return true;
    }

    bool getImaPodataka() const { return imaPodataka; }
    const std::string& getObavjestenje() const { return obavjestenje; }
    int getUkupanBrojPregleda() const { return ukupanBrojPregleda; }
    int getUkupanBrojAktivnihTermina() const { return ukupanBrojAktivnihTermina; }
    int getUkupanBrojPropustenihTermina() const { return ukupanBrojPropustenihTermina; }
    double getUkupnaIskoristenostPosto() const { return ukupnaIskoristenostPosto; }
};

class ModulMjesecnihIzvjestaja {
private:
    PutanjeBazeDomZdravlja putanje;
    ZapisKorisnika* korisnici;
    int brojKorisnika;
    ZapisLjekara* ljekari;
    int brojLjekara;
    ZapisDijagnoze* dijagnoze;
    int brojDijagnoza;
    ZapisTermina* termini;
    int brojTermina;
    ZapisKartona* kartoni;
    int brojKartona;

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
        std::string rez = s;
        for (size_t i = 0; i < rez.size(); ++i) {
            if (rez[i] >= 'A' && rez[i] <= 'Z') {
                rez[i] = static_cast<char>(rez[i] - 'A' + 'a');
            }
        }
        return rez;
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

    static int podijeliCsvRed(const std::string& linija, std::string* kolone, int maxKolona) {
        char sep = detektujSeparator(linija);
        int brojac = 0;
        std::string trenutno;
        bool uNavodnicima = false;

        for (size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') {
                if (uNavodnicima && i + 1 < linija.size() && linija[i + 1] == '"') {
                    trenutno += '"';
                    ++i;
                } else {
                    uNavodnicima = !uNavodnicima;
                }
            } else if (c == sep && !uNavodnicima) {
                if (brojac < maxKolona) {
                    kolone[brojac++] = trim(trenutno);
                }
                trenutno.clear();
            } else {
                trenutno += c;
            }
        }
        if (brojac < maxKolona) {
            kolone[brojac++] = trim(trenutno);
        }
        return brojac;
    }

    static bool parsirajDatum(const std::string& datumVrijeme, int& godina, int& mjesec) {
        if (datumVrijeme.size() < 10) {
            return false;
        }
        try {
            if (datumVrijeme[2] == '.' && datumVrijeme[5] == '.') {
                mjesec = std::stoi(datumVrijeme.substr(3, 2));
                godina = std::stoi(datumVrijeme.substr(6, 4));
            } else if (datumVrijeme[4] == '-' && datumVrijeme[7] == '-') {
                godina = std::stoi(datumVrijeme.substr(0, 4));
                mjesec = std::stoi(datumVrijeme.substr(5, 2));
            } else {
                return false;
            }
        } catch (...) {
            return false;
        }
        return (mjesec >= 1 && mjesec <= 12 && godina >= 1900);
    }

    static int sigurnoStoi(const std::string& s, int podrazumijevano = 0) {
        if (s.empty()) return podrazumijevano;
        try {
            return std::stoi(s);
        } catch (...) {
            return podrazumijevano;
        }
    }

    static bool jeAdministrator(const std::string& uloga) {
        std::string u = naMalaSlova(trim(uloga));
        return u == "administrator" || u == "admin";
    }

    void oslobodiSve() {
        delete[] korisnici; korisnici = nullptr; brojKorisnika = 0;
        delete[] ljekari; ljekari = nullptr; brojLjekara = 0;
        delete[] dijagnoze; dijagnoze = nullptr; brojDijagnoza = 0;
        delete[] termini; termini = nullptr; brojTermina = 0;
        delete[] kartoni; kartoni = nullptr; brojKartona = 0;
    }

    void ucitajKorisnike() {
        std::ifstream f(putanje.korisniciCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prviRed = true;
        int kap = 64;
        korisnici = new ZapisKorisnika[kap];
        while (std::getline(f, linija)) {
            if (trim(linija).empty()) continue;
            if (prviRed) { prviRed = false; continue; }
            std::string kol[10];
            int n = podijeliCsvRed(linija, kol, 10);
            if (n < 3) continue;
            if (brojKorisnika == kap) {
                int nk = kap * 2;
                ZapisKorisnika* nov = new ZapisKorisnika[nk];
                for (int i = 0; i < brojKorisnika; ++i) nov[i] = korisnici[i];
                delete[] korisnici; korisnici = nov; kap = nk;
            }
            std::string uloga = (n >= 4) ? kol[3] : "";
            korisnici[brojKorisnika++] = ZapisKorisnika(kol[0], kol[1], kol[2], uloga);
        }
    }

    void ucitajLjekare() {
        std::ifstream f(putanje.ljekariCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prviRed = true;
        int kap = 32;
        ljekari = new ZapisLjekara[kap];
        while (std::getline(f, linija)) {
            if (trim(linija).empty()) continue;
            if (prviRed) { prviRed = false; continue; }
            std::string kol[6];
            int n = podijeliCsvRed(linija, kol, 6);
            if (n < 2) continue;
            if (brojLjekara == kap) {
                int nk = kap * 2;
                ZapisLjekara* nov = new ZapisLjekara[nk];
                for (int i = 0; i < brojLjekara; ++i) nov[i] = ljekari[i];
                delete[] ljekari; ljekari = nov; kap = nk;
            }
            int akt = (n >= 3) ? sigurnoStoi(kol[2], 1) : 1;
            ljekari[brojLjekara++] = ZapisLjekara(kol[0], kol[1], akt);
        }
    }

    void ucitajDijagnoze() {
        std::ifstream f(putanje.sifarnikDijagnozaCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prviRed = true;
        int kap = 64;
        dijagnoze = new ZapisDijagnoze[kap];
        while (std::getline(f, linija)) {
            if (trim(linija).empty()) continue;
            if (prviRed) { prviRed = false; continue; }
            std::string kol[6];
            int n = podijeliCsvRed(linija, kol, 6);
            if (n < 2) continue;
            if (brojDijagnoza == kap) {
                int nk = kap * 2;
                ZapisDijagnoze* nov = new ZapisDijagnoze[nk];
                for (int i = 0; i < brojDijagnoza; ++i) nov[i] = dijagnoze[i];
                delete[] dijagnoze; dijagnoze = nov; kap = nk;
            }
            int akt = (n >= 3) ? sigurnoStoi(kol[2], 1) : 1;
            dijagnoze[brojDijagnoza++] = ZapisDijagnoze(kol[0], kol[1], akt);
        }
    }

    void ucitajTermine() {
        std::ifstream f(putanje.terminiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prviRed = true;
        int kap = 128;
        termini = new ZapisTermina[kap];
        while (std::getline(f, linija)) {
            if (trim(linija).empty()) continue;
            if (prviRed) { prviRed = false; continue; }
            std::string kol[16];
            int n = podijeliCsvRed(linija, kol, 16);
            if (n < 9) continue;
            if (brojTermina == kap) {
                int nk = kap * 2;
                ZapisTermina* nov = new ZapisTermina[nk];
                for (int i = 0; i < brojTermina; ++i) nov[i] = termini[i];
                delete[] termini; termini = nov; kap = nk;
            }
            termini[brojTermina++] = ZapisTermina(kol[0], kol[1], kol[5], kol[8]);
        }
    }

    void ucitajKartone() {
        std::ifstream f(putanje.kartonZapisiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prviRed = true;
        int kap = 128;
        kartoni = new ZapisKartona[kap];
        while (std::getline(f, linija)) {
            if (trim(linija).empty()) continue;
            if (prviRed) { prviRed = false; continue; }
            std::string kol[16];
            int n = podijeliCsvRed(linija, kol, 16);
            if (n < 9) continue;
            if (brojKartona == kap) {
                int nk = kap * 2;
                ZapisKartona* nov = new ZapisKartona[nk];
                for (int i = 0; i < brojKartona; ++i) nov[i] = kartoni[i];
                delete[] kartoni; kartoni = nov; kap = nk;
            }
            kartoni[brojKartona++] = ZapisKartona(kol[0], kol[2], kol[5], kol[8]);
        }
    }

public:
    explicit ModulMjesecnihIzvjestaja(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : putanje(korijenBaze), korisnici(nullptr), brojKorisnika(0),
          ljekari(nullptr), brojLjekara(0), dijagnoze(nullptr), brojDijagnoza(0),
          termini(nullptr), brojTermina(0), kartoni(nullptr), brojKartona(0) {}

    ModulMjesecnihIzvjestaja(const ModulMjesecnihIzvjestaja&) = delete;
    ModulMjesecnihIzvjestaja& operator=(const ModulMjesecnihIzvjestaja&) = delete;

    ~ModulMjesecnihIzvjestaja() { oslobodiSve(); }

    void ucitajIzBaze() {
        oslobodiSve();
        ucitajKorisnike();
        ucitajLjekare();
        ucitajDijagnoze();
        ucitajTermine();
        ucitajKartone();
    }

    MjesecniIzvjestaj generisiIzvjestaj(int mjesec, int godina, const std::string& ulogaKorisnika) const {
        MjesecniIzvjestaj izvjestaj(mjesec, godina);

        if (!jeAdministrator(ulogaKorisnika)) {
            izvjestaj.postaviObavjestenje("Pristup odbijen: mjesecni izvjestaji su dostupni samo administratoru.");
            return izvjestaj;
        }

        if (mjesec < 1 || mjesec > 12 || godina < 1900) {
            izvjestaj.postaviObavjestenje("Neispravan izbor mjeseca ili godine.");
            return izvjestaj;
        }

        ZapisTermina* filtriraniTermini = (brojTermina > 0) ? new ZapisTermina[brojTermina] : nullptr;
        int nT = 0;
        for (int i = 0; i < brojTermina; ++i) {
            int g = 0, m = 0;
            if (parsirajDatum(termini[i].getDatumVrijeme(), g, m) && g == godina && m == mjesec) {
                filtriraniTermini[nT++] = termini[i];
            }
        }

        ZapisKartona* filtriraniKartoni = (brojKartona > 0) ? new ZapisKartona[brojKartona] : nullptr;
        int nK = 0;
        for (int i = 0; i < brojKartona; ++i) {
            int g = 0, m = 0;
            if (parsirajDatum(kartoni[i].getDatumVrijeme(), g, m) && g == godina && m == mjesec) {
                filtriraniKartoni[nK++] = kartoni[i];
            }
        }

        if (nT == 0 && nK == 0) {
            delete[] filtriraniTermini;
            delete[] filtriraniKartoni;
            izvjestaj.postaviObavjestenje(
                "Obavjestenje: Nema podataka za izabrani period (" +
                std::to_string(mjesec) + "/" + std::to_string(godina) + ")."
            );
            return izvjestaj;
        }

        izvjestaj.popuni(
            korisnici, brojKorisnika,
            ljekari, brojLjekara,
            dijagnoze, brojDijagnoza,
            filtriraniTermini, nT,
            filtriraniKartoni, nK
        );
        delete[] filtriraniTermini;
        delete[] filtriraniKartoni;
        return izvjestaj;
    }
};

#endif
