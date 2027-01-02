#include "zakazivanje.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <sstream>
#include <vector>
namespace {

std::vector<std::string> podijeliCsv(const std::string& linija, char delimiter = ',') {
    std::vector<std::string> kolone;
    std::stringstream ss(linija);
    std::string polje;
    while (std::getline(ss, polje, delimiter)) {
        if (!polje.empty() && polje.back() == '\r') {
            polje.pop_back();
        }
        kolone.push_back(polje);
    }
    return kolone;
}

std::string ocistiTekstZaCsv(std::string tekst) {
    for (char& c : tekst) {
        if (c == ',' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return tekst;
}

std::string uVelikaSlova(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return s;
}

int uIntSigurno(const std::string& s, int podrazumijevano = 0) {
    try {
        if (s.empty()) return podrazumijevano;
        return std::stoi(s);
    } catch (...) {
        return podrazumijevano;
    }
}

bool validanDatumVrijeme(const std::string& dt) {
    if (dt.size() != 16) return false;
    if (dt[4] != '-' || dt[7] != '-' || dt[10] != ' ' || dt[13] != ':') return false;

    for (size_t i = 0; i < dt.size(); ++i) {
        if (i == 4 || i == 7 || i == 10 || i == 13) continue;
        if (!std::isdigit(static_cast<unsigned char>(dt[i]))) return false;
    }

    int godina = std::stoi(dt.substr(0, 4));
    int mjesec = std::stoi(dt.substr(5, 2));
    int dan    = std::stoi(dt.substr(8, 2));
    int sat    = std::stoi(dt.substr(11, 2));
    int min    = std::stoi(dt.substr(14, 2));

    if (mjesec < 1 || mjesec > 12) return false;
    if (dan < 1 || dan > 31) return false;
    if (sat < 0 || sat > 23) return false;
    if (min < 0 || min > 59) return false;

    std::tm tmTermin = {};
    tmTermin.tm_year = godina - 1900;
    tmTermin.tm_mon  = mjesec - 1;
    tmTermin.tm_mday = dan;
    tmTermin.tm_hour = sat;
    tmTermin.tm_min  = min;
    tmTermin.tm_isdst = -1;

    std::time_t vrijemeTermina = std::mktime(&tmTermin);
    if (vrijemeTermina == -1) return false;
    if (tmTermin.tm_mday != dan || tmTermin.tm_mon != mjesec - 1) return false;

    std::time_t sada = std::time(nullptr);
    if (vrijemeTermina < sada) return false;

    return true;
}

int ucitajPragPropustenih(const std::string& putanjaBaze) {
    std::ifstream fajl(putanjaBaze + "/konfiguracija/konfiguracija.txt");
    if (!fajl.is_open()) return 3;

    std::string linija;
    while (std::getline(fajl, linija)) {
        if (linija.find("prag_propustenih") != std::string::npos) {
            auto poz = linija.find('=');
            if (poz != std::string::npos) {
                return uIntSigurno(linija.substr(poz + 1), 3);
            }
        }
    }
    return 3;
}

bool ucitajPacijenta(const std::string& putanjaBaze, int pacijentId, Pacijent& izlaz) {
    std::ifstream fajl(putanjaBaze + "/pacijenti.csv");
    if (!fajl.is_open()) return false;

    std::string linija;
    std::getline(fajl, linija); // zaglavlje
    while (std::getline(fajl, linija)) {
        auto k = podijeliCsv(linija);
        if (k.size() < 9) continue;
        if (uIntSigurno(k[0]) == pacijentId) {
            izlaz.id = uIntSigurno(k[0]);
            izlaz.izabraniLjekarId = uIntSigurno(k[6], -1);
            izlaz.blokiran = uIntSigurno(k[7], 0);
            izlaz.brojPropustenih = uIntSigurno(k[8], 0);
            return true;
        }
    }
    return false;
}

StatusBlokade provjeriBlokadu(const Pacijent& p, int prag) {
    if (p.id == -1) return StatusBlokade::NijePronadjen;
    if (p.blokiran == 1 || p.brojPropustenih > prag) return StatusBlokade::Blokiran;
    return StatusBlokade::NijeBlokiran;
}

bool ucitajLjekara(const std::string& putanjaBaze, int ljekarId, Ljekar& izlaz) {
    std::ifstream fajl(putanjaBaze + "/ljekari.csv");
    if (!fajl.is_open()) return false;

    std::string linija;
    std::getline(fajl, linija);
    while (std::getline(fajl, linija)) {
        auto k = podijeliCsv(linija);
        if (k.size() < 4) continue;
        if (uIntSigurno(k[0]) == ljekarId) {
            izlaz.id = uIntSigurno(k[0]);
            izlaz.specijalnost = uVelikaSlova(k[2]);
            izlaz.aktivan = uIntSigurno(k[3], 0);
            return true;
        }
    }
    return false;
}

bool ucitajUputnicu(const std::string& putanjaBaze, int uputnicaId, Uputnica& izlaz) {
    std::ifstream fajl(putanjaBaze + "/uputnice.csv");
    if (!fajl.is_open()) return false;

    std::string linija;
    std::getline(fajl, linija);
    while (std::getline(fajl, linija)) {
        auto k = podijeliCsv(linija);
        if (k.size() < 6) continue;
        if (uIntSigurno(k[0]) == uputnicaId) {
            izlaz.id = uIntSigurno(k[0]);
            izlaz.pacijentId = uIntSigurno(k[1], -1);
            izlaz.specijalnost = uVelikaSlova(k[2]);
            izlaz.rokVazenja = k[3];
            izlaz.status = uVelikaSlova(k[4]);
            izlaz.hitna = uIntSigurno(k[5], 0);
            return true;
        }
    }
    return false;
}

bool ucitajTermine(const std::string& putanjaBaze, std::vector<Termin>& termini, std::string& greska) {
    std::ifstream fajl(putanjaBaze + "/termini.csv");
    if (!fajl.is_open()) {
        greska = "Greska: Nije moguce otvoriti termini.csv radi provjere.";
        return false;
    }

    termini.clear();
    std::string linija;
    std::getline(fajl, linija);
    while (std::getline(fajl, linija)) {
        auto k = podijeliCsv(linija);
        if (k.size() < 10) continue;
        Termin t;
        t.id = uIntSigurno(k[0]);
        t.pacijentId = uIntSigurno(k[1]);
        t.ljekarId = uIntSigurno(k[2]);
        t.ambulantaId = uIntSigurno(k[3]);
        t.datumVrijeme = k[4];
        t.trajanjeMin = uIntSigurno(k[5], 15);
        t.tip = uVelikaSlova(k[6]);
        t.status = uVelikaSlova(k[7]);
        t.uputnicaId = uIntSigurno(k[8], 0);
        t.nacin = uVelikaSlova(k[9]);
        if (k.size() >= 11) t.napomena = k[10];
        termini.push_back(t);
    }
    return true;
}

RezultatZakazivanja izvrsiZakazivanje(const ZahtjevZakazivanja& z,
                                      const std::string& putanjaBaze,
                                      bool jeKontrolni) {
    if (!validanDatumVrijeme(z.datumVrijeme)) {
        return {false, -1, "Neispravan format datuma/vremena, nepostojeci datum ili je termin u proslosti (koristite YYYY-MM-DD HH:MM)."};
    }

    Pacijent pacijent;
    if (!ucitajPacijenta(putanjaBaze, z.pacijentId, pacijent)) {
        return {false, -1, "Pacijent nije pronadjen u bazi."};
    }

    int prag = ucitajPragPropustenih(putanjaBaze);
    if (!jeKontrolni && z.nacin == NacinZakazivanja::Online &&
        provjeriBlokadu(pacijent, prag) == StatusBlokade::Blokiran) {
        return {false, -1, "Pacijent je blokiran za ONLINE zakazivanje. Obratite se salteru."};
    }

    Ljekar ljekar;
    if (!ucitajLjekara(putanjaBaze, z.ljekarId, ljekar) || ljekar.aktivan != 1) {
        return {false, -1, "Izabrani ljekar ne postoji ili nije aktivan."};
    }

    std::vector<Termin> termini;
    std::string greskaUcitavanja;
    if (!ucitajTermine(putanjaBaze, termini, greskaUcitavanja)) {
        return {false, -1, greskaUcitavanja};
    }

    int uputnicaZaUpis = 0;

    if (jeKontrolni || z.ljekarId != pacijent.izabraniLjekarId) {
        if (z.uputnicaId <= 0) {
            return {false, -1, "Za pregled kod specijaliste ili kontrolni pregled potrebna je vazeca uputnica."};
        }

        Uputnica uputnica;
        if (!ucitajUputnicu(putanjaBaze, z.uputnicaId, uputnica)) {
            return {false, -1, "Uputnica nije pronadjena."};
        }

        if (uputnica.pacijentId != z.pacijentId) {
            return {false, -1, "Uputnica ne pripada ovom pacijentu."};
        }

        if (uputnica.status != "OTVORENA") {
            return {false, -1, "Uputnica nije otvorena (status: " + uputnica.status + ")."};
        }

        std::string datumTermina = z.datumVrijeme.substr(0, 10);
        if (!uputnica.rokVazenja.empty() && datumTermina > uputnica.rokVazenja) {
            return {false, -1, "Uputnica je istekla (rok vazenja: " + uputnica.rokVazenja + ")."};
        }

        if (uputnica.specijalnost != ljekar.specijalnost) {
            return {false, -1, "Specijalnost uputnice (" + uputnica.specijalnost +
                               ") ne odgovara specijalnosti ljekara (" + ljekar.specijalnost + ")."};
        }

        int brojKontrola = 0;
        bool vecImaRedovan = false;
        for (const auto& t : termini) {
            if (t.uputnicaId == z.uputnicaId && t.status != "OTKAZAN") {
                if (t.tip == "KONTROLNI") {
                    brojKontrola++;
                } else {
                    vecImaRedovan = true;
                }
            }
        }

        if (jeKontrolni) {
            if (!vecImaRedovan) {
                return {false, -1, "Kontrola je moguca tek nakon prvog pregleda."};
            }
            if (brojKontrola >= 2) {
                return {false, -1, "Na ovoj uputnici su vec iskoristena maksimalna 2 kontrolna pregleda."};
            }
        } else {
            if (vecImaRedovan) {
                return {false, -1, "Ova uputnica je vec iskoristena za zakazani termin."};
            }
        }

        uputnicaZaUpis = z.uputnicaId;
    }

    int maxId = 0;
    for (const auto& t : termini) {
        if (t.id > maxId) maxId = t.id;
        if (t.status == "ZAKAZAN" && t.datumVrijeme == z.datumVrijeme) {
            if (t.ljekarId == z.ljekarId) {
                return {false, -1, "Trazeni termin je vec zauzet kod ovog ljekara."};
            }
            if (t.pacijentId == z.pacijentId) {
                return {false, -1, "Pacijent vec ima zakazan termin u ovom vremenu."};
            }
        }
    }

    int noviId = maxId + 1;
    std::string tipTermina = jeKontrolni ? "KONTROLNI" : "REDOVAN";
    std::string nacinStr = (z.nacin == NacinZakazivanja::Online) ? "ONLINE" : "SALTER";
    std::string cistaNapomena = ocistiTekstZaCsv(z.napomena);

    bool trebaNoviRed = false;
    {
        std::ifstream kraj(putanjaBaze + "/termini.csv", std::ios::binary);
        if (kraj.seekg(-1, std::ios::end)) {
            trebaNoviRed = (kraj.get() != '\n');
        }
    }

    std::ofstream izlaz(putanjaBaze + "/termini.csv", std::ios::app);
    if (!izlaz.is_open()) {
        return {false, -1, "Greska pri upisu novog termina u termini.csv."};
    }

    if (trebaNoviRed) {
        izlaz << "\n";
    }

    izlaz << noviId << ","
          << z.pacijentId << ","
          << z.ljekarId << ","
          << z.ambulantaId << ","
          << z.datumVrijeme << ","
          << 15 << ","
          << tipTermina << ","
          << "ZAKAZAN" << ","
          << uputnicaZaUpis << ","
          << nacinStr << ","
          << cistaNapomena << "\n";

    return {true, noviId, "Termin je uspjesno zakazan."};
}

} 

RezultatZakazivanja zakaziTermin(const ZahtjevZakazivanja& zahtjev,
                                 const std::string& putanjaBaze) {
    return izvrsiZakazivanje(zahtjev, putanjaBaze, false);
}

RezultatZakazivanja zakaziKontrolniTermin(const ZahtjevZakazivanja& zahtjev,
                                          const std::string& putanjaBaze) {
    return izvrsiZakazivanje(zahtjev, putanjaBaze, true);
}