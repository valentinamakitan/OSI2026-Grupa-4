#ifndef ZAKAZIVANJE_H
#define ZAKAZIVANJE_H
#include <string>
enum class NacinZakazivanja {
    Online,
    Salter
};
enum class StatusBlokade {
    NijePronadjen,
    NijeBlokiran,
    Blokiran
};

struct Pacijent {
    int id = -1;
    int izabraniLjekarId = -1;
    int blokiran = 0;
    int brojPropustenih = 0;
};

struct Ljekar {
    int id = -1;
    std::string specijalnost;
    int aktivan = 0;
};

struct Uputnica {
    int id = -1;
    int pacijentId = -1;
    std::string specijalnost;
    std::string rokVazenja; 
    std::string status;     
    int hitna = 0;          
};

struct Termin {
    int id = -1;
    int pacijentId = -1;
    int ljekarId = -1;
    int ambulantaId = -1;
    std::string datumVrijeme; 
    int trajanjeMin = 15;
    std::string tip;          
    std::string status;       
    int uputnicaId = 0;
    std::string nacin;       
    std::string napomena;
};

struct ZahtjevZakazivanja {
    int pacijentId = -1;
    int ljekarId = -1;
    int ambulantaId = -1;
    std::string datumVrijeme; 
    int uputnicaId = 0;   
    NacinZakazivanja nacin = NacinZakazivanja::Online;
    std::string napomena;
};

struct RezultatZakazivanja {
    bool uspjeh = false;
    int terminId = -1;
    std::string poruka;
};

RezultatZakazivanja zakaziTermin(const ZahtjevZakazivanja& zahtjev,
                                 const std::string& putanjaBaze = "baza_dom_zdravlja-v2");

RezultatZakazivanja zakaziKontrolniTermin(const ZahtjevZakazivanja& zahtjev,
                                          const std::string& putanjaBaze = "baza_dom_zdravlja-v2");

#endif