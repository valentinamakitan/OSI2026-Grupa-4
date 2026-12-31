#include "promjena_ljekara.h"
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace {
    std::string trim(const std::string& s) {
        size_t a = 0;
        while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n' || s[a] == '"')) {
            ++a;
        }
        size_t b = s.size();
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n' || s[b - 1] == '"')) {
            --b;
        }
        return s.substr(a, b - a);
    }

    int splitCSV(const std::string& linija, std::string kol[], int maxKol) {
        int n = 0;
        bool uNavodnicima = false;
        std::string tren;

        for (size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') {
                uNavodnicima = !uNavodnicima;
            } else if (c == ',' && !uNavodnicima) {
                if (n < maxKol) kol[n++] = trim(tren);
                tren.clear();
            } else {
                tren.push_back(c);
            }
        }
        if (n < maxKol) kol[n++] = trim(tren);
        return n;
    }

    bool validanDMY(const std::string& d) {
        if (d.size() != 10) return false;
        if (d[2] != '.' || d[5] != '.') return false;
        for (int i = 0; i < 10; ++i) {
            if (i == 2 || i == 5) continue;
            if (d[i] < '0' || d[i] > '9') return false;
        }
        return true;
    }

    int toInt(const std::string& s) {
        return std::atoi(trim(s).c_str());
    }
}

int razlikaUGodinamaDMY(const std::string& datumOd, const std::string& datumDo) {
    if (!validanDMY(datumOd) || !validanDMY(datumDo)) return -1;

    int d1 = toInt(datumOd.substr(0, 2));
    int m1 = toInt(datumOd.substr(3, 2));
    int g1 = toInt(datumOd.substr(6, 4));

    int d2 = toInt(datumDo.substr(0, 2));
    int m2 = toInt(datumDo.substr(3, 2));
    int g2 = toInt(datumDo.substr(6, 4));

    int god = g2 - g1;
    if (m2 < m1 || (m2 == m1 && d2 < d1)) {
        god -= 1;
    }
    return god;
}

bool ucitajLjekare(
    const std::string& putanjaLjekari,
    const std::string& putanjaKorisnici,
    Ljekar ljekari[],
    int maxLjekara,
    int& brojLjekara
) {
    std::ifstream fLj(putanjaLjekari.c_str());
    if (!fLj.is_open()) return false;

    brojLjekara = 0;
    std::string linija;
    bool prvi = true;

    while (std::getline(fLj, linija)) {
        if (trim(linija).empty()) continue;
        if (prvi) { prvi = false; continue; }
        if (brojLjekara >= maxLjekara) break;

        std::string kol[8];
        int n = splitCSV(linija, kol, 8);
        if (n < 3) continue;

        Ljekar lj;
        lj.korisnikId = toInt(kol[0]);
        lj.specijalnost = kol[1];
        lj.aktivan = (toInt(kol[2]) == 1);
        lj.imePrezime = "";
        ljekari[brojLjekara++] = lj;
    }

    std::ifstream fKor(putanjaKorisnici.c_str());
    if (fKor.is_open()) {
        prvi = true;
        while (std::getline(fKor, linija)) {
            if (trim(linija).empty()) continue;
            if (prvi) { prvi = false; continue; }

            std::string kol[12];
            int n = splitCSV(linija, kol, 12);
            if (n < 6) continue;

            int id = toInt(kol[0]);
            for (int i = 0; i < brojLjekara; ++i) {
                if (ljekari[i].korisnikId == id) {
                    ljekari[i].imePrezime = kol[4] + " " + kol[5];
                }
            }
        }
    }
    return true;
}

bool ucitajPacijente(
    const std::string& putanjaPacijenti,
    Pacijent pacijenti[],
    int maxPacijenata,
    int& brojPacijenata
) {
    std::ifstream in(putanjaPacijenti.c_str());
    if (!in.is_open()) return false;

    brojPacijenata = 0;
    std::string linija;
    bool prvi = true;

    while (std::getline(in, linija)) {
        if (trim(linija).empty()) continue;
        if (prvi) { prvi = false; continue; }
        if (brojPacijenata >= maxPacijenata) break;

        std::string kol[10];
        int n = splitCSV(linija, kol, 10);
        if (n < 7) continue;

        Pacijent p;
        p.korisnikId = toInt(kol[0]);
        p.jmbg = kol[1];
        p.brojKnjizice = kol[2];
        p.izabraniLjekarId = toInt(kol[3]);
        p.zadnjaPromjenaLjekara = kol[4];
        p.brojPropustenihTermina = toInt(kol[5]);
        p.blokiranOnline = toInt(kol[6]);
        pacijenti[brojPacijenata++] = p;
    }
    return true;
}

bool sacuvajPacijente(
    const std::string& putanjaPacijenti,
    const Pacijent pacijenti[],
    int brojPacijenata
) {
    std::ofstream out(putanjaPacijenti.c_str(), std::ios::trunc);
    if (!out.is_open()) return false;

    out << "korisnik_id,jmbg,broj_zdravstvene_knjizice,izabrani_ljekar_id,zadnja_promjena_ljekara,broj_propustenih_termina,blokiran_online\n";
    for (int i = 0; i < brojPacijenata; ++i) {
        const Pacijent& p = pacijenti[i];
        out << p.korisnikId << ","
            << p.jmbg << ","
            << p.brojKnjizice << ","
            << p.izabraniLjekarId << ","
            << p.zadnjaPromjenaLjekara << ","
            << p.brojPropustenihTermina << ","
            << p.blokiranOnline << "\n";
    }
    return true;
}

int sljedeciIdPromjene(const std::string& putanjaPromjene) {
    std::ifstream in(putanjaPromjene.c_str());
    if (!in.is_open()) return 1;

    int maxId = 0;
    std::string linija;
    bool prvi = true;
    while (std::getline(in, linija)) {
        if (trim(linija).empty()) continue;
        if (prvi) { prvi = false; continue; }

        std::string kol[8];
        int n = splitCSV(linija, kol, 8);
        if (n >= 1) {
            int id = toInt(kol[0]);
            if (id > maxId) maxId = id;
        }
    }
    return maxId + 1;
}

bool upisiPromjenuLjekara(
    const std::string& putanjaPromjene,
    int pacijentId,
    int stariLjekarId,
    int noviLjekarId,
    const std::string& datumPromjene,
    int evidentiraoKorisnikId
) {
    int noviId = sljedeciIdPromjene(putanjaPromjene);
    std::ofstream out(putanjaPromjene.c_str(), std::ios::app);
    if (!out.is_open()) return false;

    out << noviId << ","
        << pacijentId << ","
        << stariLjekarId << ","
        << noviLjekarId << ","
        << datumPromjene << ","
        << evidentiraoKorisnikId << "\n";
    return true;
}

RezultatPromjene promijeniIzabranogLjekara(
    Pacijent& pacijent,
    int noviLjekarId,
    const Ljekar ljekari[],
    int brojLjekara,
    const std::string& trenutniDatum,
    const std::string& putanjaPromjene,
    int evidentiraoKorisnikId
) {
    RezultatPromjene rez;
    rez.uspjeh = false;

    if (pacijent.izabraniLjekarId == noviLjekarId) {
        rez.poruka = "Greska: Odabrali ste vec trenutnog izabranog ljekara.";
        return rez;
    }

    const Ljekar* novi = 0;
    for (int i = 0; i < brojLjekara; ++i) {
        if (ljekari[i].korisnikId == noviLjekarId) {
            novi = &ljekari[i];
            break;
        }
    }

    if (novi == 0 || !novi->aktivan || novi->specijalnost != "Porodicna medicina") {
        rez.poruka = "Greska: Novi ljekar nije aktivan ili nije porodicne medicine.";
        return rez;
    }

    if (!pacijent.zadnjaPromjenaLjekara.empty()) {
        int god = razlikaUGodinamaDMY(pacijent.zadnjaPromjenaLjekara, trenutniDatum);
        if (god < 0) {
            rez.poruka = "Greska: Neispravan format datuma (ocekivano DD.MM.YYYY).";
            return rez;
        }
        if (god < 1) {
            rez.poruka = "Zahtjev odbijen: Nije prosla godina dana od posljednje promjene ljekara.";
            return rez;
        }
    }

    int stariId = pacijent.izabraniLjekarId;
    pacijent.izabraniLjekarId = novi->korisnikId;
    pacijent.zadnjaPromjenaLjekara = trenutniDatum;

    if (!upisiPromjenuLjekara(putanjaPromjene, pacijent.korisnikId, stariId, novi->korisnikId, trenutniDatum, evidentiraoKorisnikId)) {
        rez.poruka = "Greska: Nije moguce upisati promjenu u promjene_ljekara.csv.";
        return rez;
    }

    rez.uspjeh = true;
    rez.poruka = "Izabrani ljekar je uspjesno promijenjen.";
    rez.potvrda = "POTVRDA | Pacijent ID: " + std::to_string(pacijent.korisnikId) +
                  " | Stari ljekar ID: " + std::to_string(stariId) +
                  " | Novi ljekar ID: " + std::to_string(novi->korisnikId) +
                  " (" + novi->imePrezime + ")" +
                  " | Datum: " + trenutniDatum;
    return rez;
}