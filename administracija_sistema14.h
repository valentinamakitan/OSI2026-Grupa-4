#ifndef ADMINISTRACIJA_SISTEMA14_H
#define ADMINISTRACIJA_SISTEMA14_H

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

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

#endif
