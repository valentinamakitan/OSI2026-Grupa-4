#ifndef PROMJENA_LJEKARA_H
#define PROMJENA_LJEKARA_H

#include <string>

struct Pacijent {
    int korisnikId;
    std::string jmbg;
    std::string brojKnjizice;
    int izabraniLjekarId;
    std::string zadnjaPromjenaLjekara; // DD.MM.YYYY
    int brojPropustenihTermina;
    int blokiranOnline;
};

struct Ljekar {
    int korisnikId;
    std::string imePrezime;
    std::string specijalnost;
    bool aktivan;
};

struct RezultatPromjene {
    bool uspjeh;
    std::string poruka;
    std::string potvrda;
};

int razlikaUGodinamaDMY(const std::string& datumOd, const std::string& datumDo);

bool ucitajLjekare(
    const std::string& putanjaLjekari,
    const std::string& putanjaKorisnici,
    Ljekar ljekari[],
    int maxLjekara,
    int& brojLjekara
);

bool ucitajPacijente(
    const std::string& putanjaPacijenti,
    Pacijent pacijenti[],
    int maxPacijenata,
    int& brojPacijenata
);

bool sacuvajPacijente(
    const std::string& putanjaPacijenti,
    const Pacijent pacijenti[],
    int brojPacijenata
);

int sljedeciIdPromjene(const std::string& putanjaPromjene);

bool upisiPromjenuLjekara(
    const std::string& putanjaPromjene,
    int pacijentId,
    int stariLjekarId,
    int noviLjekarId,
    const std::string& datumPromjene,
    int evidentiraoKorisnikId
);

RezultatPromjene promijeniIzabranogLjekara(
    Pacijent& pacijent,
    int noviLjekarId,
    const Ljekar ljekari[],
    int brojLjekara,
    const std::string& trenutniDatum,
    const std::string& putanjaPromjene,
    int evidentiraoKorisnikId
);

#endif