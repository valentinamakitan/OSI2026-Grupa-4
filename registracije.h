#ifndef REGISTRACIJE_H
#define REGISTRACIJE_H

#include <string>
#include <vector>

struct NoviPacijent {
    std::string ime;
    std::string prezime;
    std::string jmbg;
    std::string brojKnjizice;
    std::string email;
    std::string telefon;
    int izabraniLjekarId;
};

struct RezultatRegistracije {
    bool uspjeh;
    int noviId;
    std::string poruka;
};

bool postojiDuplikat(const std::string& jmbg,
                     const std::string& brojKnjizice,
                     const std::string& putanjaPacijenti = "podaci_csv/pacijenti.csv");

bool jeValidanIzabraniLjekar(int ljekarId,
                             const std::string& putanjaLjekari = "podaci_csv/ljekari.csv");

RezultatRegistracije registrujPacijenta(
    const NoviPacijent& np,
    const std::string& putanjaKorisnici = "podaci_csv/korisnici.csv",
    const std::string& putanjaPacijenti = "podaci_csv/pacijenti.csv",
    const std::string& putanjaLjekari   = "podaci_csv/ljekari.csv"
);

#endif