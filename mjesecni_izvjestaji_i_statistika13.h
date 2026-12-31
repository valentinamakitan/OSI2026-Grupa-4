#ifndef MJESECNI_IZVJESTAJI_I_STATISTIKA13_H_INCLUDED
#define MJESECNI_IZVJESTAJI_I_STATISTIKA13_H_INCLUDED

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


#endif
