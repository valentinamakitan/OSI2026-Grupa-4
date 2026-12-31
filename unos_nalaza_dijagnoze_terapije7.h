#ifndef UNOS_NALAZA_DIJAGNOZE_TERAPIJE7_H
#define UNOS_NALAZA_DIJAGNOZE_TERAPIJE7_H

#include <string>
#include <fstream>
#include <iostream>
#include <ctime>
#include <cctype>
#include <cstddef>
#include <cstdio>

class PutanjeNalaza {
private:
    std::string korijen;

public:
    explicit PutanjeNalaza(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : korijen(korijenBaze) {}

    std::string korisniciCsv() const { return korijen + "/podaci_csv/korisnici.csv"; }
    std::string ljekariCsv() const { return korijen + "/podaci_csv/ljekari.csv"; }
    std::string pacijentiCsv() const { return korijen + "/podaci_csv/pacijenti.csv"; }
    std::string uputniceCsv() const { return korijen + "/podaci_csv/uputnice.csv"; }
    std::string sifarnikDijagnozaCsv() const { return korijen + "/podaci_csv/sifarnik_dijagnoza.csv"; }
    std::string kartonZapisiCsv() const { return korijen + "/podaci_csv/karton_zapisi.csv"; }
    std::string dnevnikPristupaTxt() const { return korijen + "/logovi_i_izvjestaji_txt/dnevnik_pristupa.txt"; }
};

class KorisnikInfo7 {
private:
    int id;
    int ulogaId; // 1=PACIJENT, 2=SESTRA, 3=PORODICNI, 4=SPECIJALISTA, 5=ADMIN
    std::string ime;
    std::string prezime;
    int aktivan;

public:
    KorisnikInfo7() : id(0), ulogaId(0), aktivan(0) {}
    KorisnikInfo7(int idK, int uloga, const std::string& imeK, const std::string& prezimeK, int akt)
        : id(idK), ulogaId(uloga), ime(imeK), prezime(prezimeK), aktivan(akt) {}

    int getId() const { return id; }
    int getUlogaId() const { return ulogaId; }
    const std::string& getIme() const { return ime; }
    const std::string& getPrezime() const { return prezime; }
    int getAktivan() const { return aktivan; }
};

class LjekarInfo7 {
private:
    int korisnikId;
    std::string specijalnost;
    int aktivan;

public:
    LjekarInfo7() : korisnikId(0), aktivan(0) {}
    LjekarInfo7(int id, const std::string& spec, int akt)
        : korisnikId(id), specijalnost(spec), aktivan(akt) {}

    int getKorisnikId() const { return korisnikId; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    int getAktivan() const { return aktivan; }
};

class PacijentInfo7 {
private:
    int korisnikId;
    int izabraniLjekarId;

public:
    PacijentInfo7() : korisnikId(0), izabraniLjekarId(0) {}
    PacijentInfo7(int id, int izabraniId)
        : korisnikId(id), izabraniLjekarId(izabraniId) {}

    int getKorisnikId() const { return korisnikId; }
    int getIzabraniLjekarId() const { return izabraniLjekarId; }
};

class UputnicaInfo7 {
private:
    int id;
    int pacijentId;
    std::string specijalnost;
    std::string status;

public:
    UputnicaInfo7() : id(0), pacijentId(0) {}
    UputnicaInfo7(int idU, int pacId, const std::string& spec, const std::string& st)
        : id(idU), pacijentId(pacId), specijalnost(spec), status(st) {}

    int getId() const { return id; }
    int getPacijentId() const { return pacijentId; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    const std::string& getStatus() const { return status; }
};

class DijagnozaInfo7 {
private:
    std::string sifra;
    std::string naziv;
    int aktivna;

public:
    DijagnozaInfo7() : aktivna(0) {}
    DijagnozaInfo7(const std::string& s, const std::string& n, int akt)
        : sifra(s), naziv(n), aktivna(akt) {}

    const std::string& getSifra() const { return sifra; }
    const std::string& getNaziv() const { return naziv; }
    int getAktivna() const { return aktivna; }
};

class KartonZapis {
private:
    int id;
    int pacijentId;
    int ljekarId;
    std::string terminId;
    std::string uputnicaId;
    std::string datumVrijeme;
    std::string nalaz;
    std::string dijagnozaSifra;
    std::string terapija;
    int zakljucano;

public:
    KartonZapis() : id(0), pacijentId(0), ljekarId(0), zakljucano(1) {}

    KartonZapis(
        int idZ,
        int pacId,
        int ljekId,
        const std::string& termId,
        const std::string& upId,
        const std::string& dt,
        const std::string& nal,
        const std::string& dij,
        const std::string& ter,
        int zak
    )
        : id(idZ),
          pacijentId(pacId),
          ljekarId(ljekId),
          terminId(termId),
          uputnicaId(upId),
          datumVrijeme(dt),
          nalaz(nal),
          dijagnozaSifra(dij),
          terapija(ter),
          zakljucano(zak) {}

    int getId() const { return id; }
    int getPacijentId() const { return pacijentId; }
    int getLjekarId() const { return ljekarId; }
    const std::string& getTerminId() const { return terminId; }
    const std::string& getUputnicaId() const { return uputnicaId; }
    const std::string& getDatumVrijeme() const { return datumVrijeme; }
    const std::string& getNalaz() const { return nalaz; }
    const std::string& getDijagnozaSifra() const { return dijagnozaSifra; }
    const std::string& getTerapija() const { return terapija; }
    int getZakljucano() const { return zakljucano; }
};

class RezultatUnosaNalaza {
private:
    bool uspjeh;
    int noviZapisId;
    std::string poruka;

public:
    RezultatUnosaNalaza() : uspjeh(false), noviZapisId(-1) {}
    RezultatUnosaNalaza(bool ok, int idZapisa, const std::string& msg)
        : uspjeh(ok), noviZapisId(idZapisa), poruka(msg) {}

    bool jeUspjesno() const { return uspjeh; }
    int getNoviZapisId() const { return noviZapisId; }
    const std::string& getPoruka() const { return poruka; }
};

class UnosNalazaDijagnozeTerapije {
private:
    PutanjeNalaza putanje;

    KorisnikInfo7* korisnici;
    int brojKorisnika;
    int kapacitetKorisnika;

    LjekarInfo7* ljekari;
    int brojLjekara;
    int kapacitetLjekara;

    PacijentInfo7* pacijenti;
    int brojPacijenata;
    int kapacitetPacijenata;

    UputnicaInfo7* uputnice;
    int brojUputnica;
    int kapacitetUputnica;

    DijagnozaInfo7* dijagnoze;
    int brojDijagnoza;
    int kapacitetDijagnoza;

    KartonZapis* zapisi;
    int brojZapisa;
    int kapacitetZapisa;

    std::string zaglavljeKartonZapisi;

    static std::string trim(const std::string& s) {
        std::size_t start = 0;
        while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
            ++start;
        }
        std::size_t end = s.size();
        while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
            --end;
        }
        return s.substr(start, end - start);
    }

    static std::string naMalaSlova(const std::string& s) {
        std::string r = s;
        for (std::size_t i = 0; i < r.size(); ++i) {
            r[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(r[i])));
        }
        return r;
    }

    static std::string normalizujId(const std::string& s) {
        std::string t = trim(s);
        std::size_t tacka = t.find('.');
        if (tacka != std::string::npos) {
            bool sveNule = true;
            for (std::size_t i = tacka + 1; i < t.size(); ++i) {
                if (t[i] != '0') { sveNule = false; break; }
            }
            if (sveNule) {
                t = t.substr(0, tacka);
            }
        }
        return t;
    }

    static int sigurnoStoi(const std::string& s, int podrazumijevano = 0) {
        std::string t = normalizujId(s);
        if (t.empty()) return podrazumijevano;
        try {
            return std::stoi(t);
        } catch (...) {
            return podrazumijevano;
        }
    }

    static int podijeliCsv(const std::string& linija, std::string* kolone, int maxKolona) {
        int brojac = 0;
        std::string token;
        bool uNavodnicima = false;
        for (std::size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') {
                if (uNavodnicima && i + 1 < linija.size() && linija[i + 1] == '"') {
                    token += '"';
                    ++i;
                } else {
                    uNavodnicima = !uNavodnicima;
                }
            } else if (c == ',' && !uNavodnicima) {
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

    static std::string csvEscapuj(const std::string& s) {
        bool trebaNavodnike = false;
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == ',' || s[i] == '"' || s[i] == '\n' || s[i] == '\r') {
                trebaNavodnike = true;
                break;
            }
        }
        if (!trebaNavodnike) return s;
        std::string izlaz = "\"";
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '"') izlaz += "\"\"";
            else izlaz += s[i];
        }
        izlaz += "\"";
        return izlaz;
    }

    static std::string trenutnoVrijemeDMYHM() {
        std::time_t sada = std::time(nullptr);
        std::tm* lt = std::localtime(&sada);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d %02d:%02d",
                      lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900,
                      lt->tm_hour, lt->tm_min);
        return std::string(buf);
    }

    static std::string trenutnoVrijemeLog() {
        std::time_t sada = std::time(nullptr);
        std::tm* lt = std::localtime(&sada);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
                      lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday,
                      lt->tm_hour, lt->tm_min, lt->tm_sec);
        return std::string(buf);
    }

    void oslobodi() {
        delete[] korisnici; korisnici = nullptr; brojKorisnika = 0; kapacitetKorisnika = 0;
        delete[] ljekari; ljekari = nullptr; brojLjekara = 0; kapacitetLjekara = 0;
        delete[] pacijenti; pacijenti = nullptr; brojPacijenata = 0; kapacitetPacijenata = 0;
        delete[] uputnice; uputnice = nullptr; brojUputnica = 0; kapacitetUputnica = 0;
        delete[] dijagnoze; dijagnoze = nullptr; brojDijagnoza = 0; kapacitetDijagnoza = 0;
        delete[] zapisi; zapisi = nullptr; brojZapisa = 0; kapacitetZapisa = 0;
    }

    template <typename T>
    static void osigurajKapacitet(T*& niz, int broj, int& kapacitet, int pocetni) {
        if (broj < kapacitet) return;
        int noviKap = (kapacitet == 0) ? pocetni : kapacitet * 2;
        T* novi = new T[noviKap];
        for (int i = 0; i < broj; ++i) novi[i] = niz[i];
        delete[] niz;
        niz = novi;
        kapacitet = noviKap;
    }

    void kopirajIz(const UnosNalazaDijagnozeTerapije& drugi) {
        putanje = drugi.putanje;
        zaglavljeKartonZapisi = drugi.zaglavljeKartonZapisi;

        brojKorisnika = drugi.brojKorisnika; kapacitetKorisnika = drugi.kapacitetKorisnika;
        korisnici = (kapacitetKorisnika > 0) ? new KorisnikInfo7[kapacitetKorisnika] : nullptr;
        for (int i = 0; i < brojKorisnika; ++i) korisnici[i] = drugi.korisnici[i];

        brojLjekara = drugi.brojLjekara; kapacitetLjekara = drugi.kapacitetLjekara;
        ljekari = (kapacitetLjekara > 0) ? new LjekarInfo7[kapacitetLjekara] : nullptr;
        for (int i = 0; i < brojLjekara; ++i) ljekari[i] = drugi.ljekari[i];

        brojPacijenata = drugi.brojPacijenata; kapacitetPacijenata = drugi.kapacitetPacijenata;
        pacijenti = (kapacitetPacijenata > 0) ? new PacijentInfo7[kapacitetPacijenata] : nullptr;
        for (int i = 0; i < brojPacijenata; ++i) pacijenti[i] = drugi.pacijenti[i];

        brojUputnica = drugi.brojUputnica; kapacitetUputnica = drugi.kapacitetUputnica;
        uputnice = (kapacitetUputnica > 0) ? new UputnicaInfo7[kapacitetUputnica] : nullptr;
        for (int i = 0; i < brojUputnica; ++i) uputnice[i] = drugi.uputnice[i];

        brojDijagnoza = drugi.brojDijagnoza; kapacitetDijagnoza = drugi.kapacitetDijagnoza;
        dijagnoze = (kapacitetDijagnoza > 0) ? new DijagnozaInfo7[kapacitetDijagnoza] : nullptr;
        for (int i = 0; i < brojDijagnoza; ++i) dijagnoze[i] = drugi.dijagnoze[i];

        brojZapisa = drugi.brojZapisa; kapacitetZapisa = drugi.kapacitetZapisa;
        zapisi = (kapacitetZapisa > 0) ? new KartonZapis[kapacitetZapisa] : nullptr;
        for (int i = 0; i < brojZapisa; ++i) zapisi[i] = drugi.zapisi[i];
    }

    void ucitajKorisnike() {
        std::ifstream f(putanje.korisniciCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { prvi = false; continue; }
            std::string kol[12];
            int n = podijeliCsv(linija, kol, 12);
            if (n < 9) continue;
            osigurajKapacitet(korisnici, brojKorisnika, kapacitetKorisnika, 64);
            korisnici[brojKorisnika++] = KorisnikInfo7(
                sigurnoStoi(kol[0]), sigurnoStoi(kol[1]), kol[4], kol[5], sigurnoStoi(kol[8], 0)
            );
        }
    }

    void ucitajLjekare() {
        std::ifstream f(putanje.ljekariCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { prvi = false; continue; }
            std::string kol[6];
            int n = podijeliCsv(linija, kol, 6);
            if (n < 3) continue;
            osigurajKapacitet(ljekari, brojLjekara, kapacitetLjekara, 32);
            ljekari[brojLjekara++] = LjekarInfo7(
                sigurnoStoi(kol[0]), kol[1], sigurnoStoi(kol[2], 0)
            );
        }
    }

    void ucitajPacijente() {
        std::ifstream f(putanje.pacijentiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { prvi = false; continue; }
            std::string kol[10];
            int n = podijeliCsv(linija, kol, 10);
            if (n < 4) continue;
            osigurajKapacitet(pacijenti, brojPacijenata, kapacitetPacijenata, 64);
            pacijenti[brojPacijenata++] = PacijentInfo7(
                sigurnoStoi(kol[0]), sigurnoStoi(kol[3])
            );
        }
    }

    void ucitajUputnice() {
        std::ifstream f(putanje.uputniceCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { prvi = false; continue; }
            std::string kol[14];
            int n = podijeliCsv(linija, kol, 14);
            if (n < 7) continue;
            osigurajKapacitet(uputnice, brojUputnica, kapacitetUputnica, 64);
            uputnice[brojUputnica++] = UputnicaInfo7(
                sigurnoStoi(kol[0]), sigurnoStoi(kol[2]), kol[4], kol[6]
            );
        }
    }

    void ucitajDijagnoze() {
        std::ifstream f(putanje.sifarnikDijagnozaCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { prvi = false; continue; }
            std::string kol[6];
            int n = podijeliCsv(linija, kol, 6);
            if (n < 3) continue;
            osigurajKapacitet(dijagnoze, brojDijagnoza, kapacitetDijagnoza, 64);
            dijagnoze[brojDijagnoza++] = DijagnozaInfo7(
                kol[0], kol[1], sigurnoStoi(kol[2], 0)
            );
        }
    }

    void ucitajKartonZapise() {
        zaglavljeKartonZapisi = "id,pacijent_id,ljekar_id,termin_id,uputnica_id,datum_vrijeme,nalaz,dijagnoza_sifra,terapija,zakljucano";
        std::ifstream f(putanje.kartonZapisiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeKartonZapisi = linija; prvi = false; continue; }
            std::string kol[12];
            int n = podijeliCsv(linija, kol, 12);
            if (n < 10) continue;
            osigurajKapacitet(zapisi, brojZapisa, kapacitetZapisa, 128);
            zapisi[brojZapisa++] = KartonZapis(
                sigurnoStoi(kol[0]),
                sigurnoStoi(kol[1]),
                sigurnoStoi(kol[2]),
                kol[3],
                kol[4],
                kol[5],
                kol[6],
                kol[7],
                kol[8],
                sigurnoStoi(kol[9], 1)
            );
        }
    }

    bool sacuvajKartonZapise() const {
        std::ofstream f(putanje.kartonZapisiCsv().c_str(), std::ios::trunc);
        if (!f.is_open()) return false;
        f << zaglavljeKartonZapisi << "\n";
        for (int i = 0; i < brojZapisa; ++i) {
            const KartonZapis& z = zapisi[i];
            f << z.getId() << ","
              << z.getPacijentId() << ","
              << z.getLjekarId() << ","
              << csvEscapuj(z.getTerminId()) << ","
              << csvEscapuj(z.getUputnicaId()) << ","
              << csvEscapuj(z.getDatumVrijeme()) << ","
              << csvEscapuj(z.getNalaz()) << ","
              << csvEscapuj(z.getDijagnozaSifra()) << ","
              << csvEscapuj(z.getTerapija()) << ","
              << z.getZakljucano() << "\n";
        }
        f.flush();
        bool ok = !f.fail();
        f.close();
        return ok && !f.fail();
    }

    int sljedeciIdZapisa() const {
        int maxId = 0;
        for (int i = 0; i < brojZapisa; ++i) {
            if (zapisi[i].getId() > maxId) maxId = zapisi[i].getId();
        }
        return maxId + 1;
    }

    int sljedeciIdDnevnika() const {
        std::ifstream f(putanje.dnevnikPristupaTxt().c_str());
        if (!f.is_open()) return 1;
        int maxId = 0;
        std::string linija;
        while (std::getline(f, linija)) {
            if (linija.size() > 2 && linija[0] == '[') {
                std::size_t zatv = linija.find(']');
                if (zatv != std::string::npos) {
                    int id = sigurnoStoi(linija.substr(1, zatv - 1), 0);
                    if (id > maxId) maxId = id;
                }
            }
        }
        return maxId + 1;
    }

    void upisiUDnevnik(
        int korisnikId,
        int pacijentId,
        const std::string& akcija,
        const std::string& status,
        const std::string& detalji
    ) const {
        int idLoga = sljedeciIdDnevnika();
        std::ofstream f(putanje.dnevnikPristupaTxt().c_str(), std::ios::app);
        if (!f.is_open()) return;
        char idBuf[16];
        std::snprintf(idBuf, sizeof(idBuf), "%04d", idLoga);
        f << "[" << idBuf << "] [" << trenutnoVrijemeLog() << "]"
          << " | korisnik_id=" << korisnikId
          << " | pacijent_id=" << pacijentId
          << " | " << akcija
          << " | " << status
          << " | " << detalji << "\n";
        f.close();
    }

    int pronadjiKorisnika(int id) const {
        for (int i = 0; i < brojKorisnika; ++i) {
            if (korisnici[i].getId() == id) return i;
        }
        return -1;
    }

    int pronadjiLjekara(int id) const {
        for (int i = 0; i < brojLjekara; ++i) {
            if (ljekari[i].getKorisnikId() == id) return i;
        }
        return -1;
    }

    int pronadjiPacijenta(int id) const {
        for (int i = 0; i < brojPacijenata; ++i) {
            if (pacijenti[i].getKorisnikId() == id) return i;
        }
        return -1;
    }

    int pronadjiDijagnozu(const std::string& sifra) const {
        std::string trazena = naMalaSlova(trim(sifra));
        for (int i = 0; i < brojDijagnoza; ++i) {
            if (naMalaSlova(trim(dijagnoze[i].getSifra())) == trazena) return i;
        }
        return -1;
    }

    bool provjeriPravoPristupaLjekara(int ljekarId, int pacijentId, const std::string& uputnicaIdStr, std::string& porukaGreske) const {
        int idxK = pronadjiKorisnika(ljekarId);
        if (idxK == -1 || korisnici[idxK].getAktivan() != 1) {
            porukaGreske = "Pristup odbijen: nalog ljekara ne postoji ili nije aktivan.";
            return false;
        }

        int uloga = korisnici[idxK].getUlogaId();
        if (uloga != 3 && uloga != 4) {
            porukaGreske = "Pristup odbijen: unos nalaza je dozvoljen samo ljekarima.";
            return false;
        }

        int idxLj = pronadjiLjekara(ljekarId);
        if (idxLj == -1 || ljekari[idxLj].getAktivan() != 1) {
            porukaGreske = "Pristup odbijen: ljekar nije aktivan u evidenciji ljekara.";
            return false;
        }

        int idxP = pronadjiPacijenta(pacijentId);
        if (idxP == -1) {
            porukaGreske = "Greska: pacijent sa datim ID-om ne postoji.";
            return false;
        }

        if (uloga == 3) {
            // Ljekar porodicne medicine vidi samo svoje pacijente
            if (pacijenti[idxP].getIzabraniLjekarId() != ljekarId) {
                porukaGreske = "Pristup odbijen: pacijent nije registrovan kod ovog ljekara porodicne medicine.";
                return false;
            }
            return true;
        }

        // Ljekar specijalista vidi samo pacijente sa OTVORENA uputnicom za njegovu specijalnost
        std::string specLjekara = naMalaSlova(trim(ljekari[idxLj].getSpecijalnost()));
        std::string normUpId = normalizujId(uputnicaIdStr);
        int trazeniUpId = normUpId.empty() ? -1 : sigurnoStoi(normUpId, -1);

        for (int i = 0; i < brojUputnica; ++i) {
            if (uputnice[i].getPacijentId() != pacijentId) continue;
            if (trazeniUpId != -1 && uputnice[i].getId() != trazeniUpId) continue;
            if (naMalaSlova(trim(uputnice[i].getStatus())) == "otvorena" &&
                naMalaSlova(trim(uputnice[i].getSpecijalnost())) == specLjekara) {
                return true;
            }
        }

        porukaGreske = "Pristup odbijen: pacijent nema otvorenu uputnicu za specijalnost ovog ljekara (" +
                        ljekari[idxLj].getSpecijalnost() + ").";
        return false;
    }

public:
    explicit UnosNalazaDijagnozeTerapije(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : putanje(korijenBaze),
          korisnici(nullptr), brojKorisnika(0), kapacitetKorisnika(0),
          ljekari(nullptr), brojLjekara(0), kapacitetLjekara(0),
          pacijenti(nullptr), brojPacijenata(0), kapacitetPacijenata(0),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          dijagnoze(nullptr), brojDijagnoza(0), kapacitetDijagnoza(0),
          zapisi(nullptr), brojZapisa(0), kapacitetZapisa(0),
          zaglavljeKartonZapisi("id,pacijent_id,ljekar_id,termin_id,uputnica_id,datum_vrijeme,nalaz,dijagnoza_sifra,terapija,zakljucano") {}

    UnosNalazaDijagnozeTerapije(const UnosNalazaDijagnozeTerapije& drugi)
        : putanje(drugi.putanje),
          korisnici(nullptr), brojKorisnika(0), kapacitetKorisnika(0),
          ljekari(nullptr), brojLjekara(0), kapacitetLjekara(0),
          pacijenti(nullptr), brojPacijenata(0), kapacitetPacijenata(0),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          dijagnoze(nullptr), brojDijagnoza(0), kapacitetDijagnoza(0),
          zapisi(nullptr), brojZapisa(0), kapacitetZapisa(0) {
        kopirajIz(drugi);
    }

    UnosNalazaDijagnozeTerapije& operator=(const UnosNalazaDijagnozeTerapije& drugi) {
        if (this != &drugi) {
            oslobodi();
            kopirajIz(drugi);
        }
        return *this;
    }

    ~UnosNalazaDijagnozeTerapije() { oslobodi(); }

    void ucitajIzBaze() {
        oslobodi();
        ucitajKorisnike();
        ucitajLjekare();
        ucitajPacijente();
        ucitajUputnice();
        ucitajDijagnoze();
        ucitajKartonZapise();
    }

    bool jeValidnaAktivnaDijagnoza(const std::string& sifra) const {
        int idx = pronadjiDijagnozu(sifra);
        return idx != -1 && dijagnoze[idx].getAktivna() == 1;
    }

    RezultatUnosaNalaza unesiNalazDijagnozuTerapiju(
        int ljekarId,
        int pacijentId,
        const std::string& terminId,
        const std::string& uputnicaId,
        const std::string& nalaz,
        const std::string& dijagnozaSifra,
        const std::string& terapija,
        const std::string& datumVrijeme = ""
    ) {
        std::string greskaPristupa;
        if (!provjeriPravoPristupaLjekara(ljekarId, pacijentId, uputnicaId, greskaPristupa)) {
            upisiUDnevnik(ljekarId, pacijentId, "POKUSAJ_NEOVLASTENOG_PRISTUPA", "ODBIJENO", greskaPristupa);
            return RezultatUnosaNalaza(false, -1, greskaPristupa);
        }

        std::string cistNalaz = trim(nalaz);
        std::string cistaSifra = trim(dijagnozaSifra);
        std::string cistaTerapija = trim(terapija);

        if (cistNalaz.empty()) {
            return RezultatUnosaNalaza(false, -1, "Greska: tekst nalaza ne smije biti prazan.");
        }
        if (cistaSifra.empty()) {
            return RezultatUnosaNalaza(false, -1, "Greska: sifra dijagnoze mora biti unesena.");
        }
        if (cistaTerapija.empty()) {
            return RezultatUnosaNalaza(false, -1, "Greska: terapija ne smije biti prazna.");
        }

        // <<include>> validacija sifarnika dijagnoza
        int idxDij = pronadjiDijagnozu(cistaSifra);
        if (idxDij == -1) {
            return RezultatUnosaNalaza(
                false, -1, "Unos odbijen: sifra dijagnoze '" + cistaSifra + "' ne postoji u sifarniku dijagnoza."
            );
        }
        if (dijagnoze[idxDij].getAktivna() != 1) {
            return RezultatUnosaNalaza(
                false, -1, "Unos odbijen: dijagnoza '" + dijagnoze[idxDij].getSifra() + "' nije aktivna u sifarniku."
            );
        }

        std::string konacniDatum = trim(datumVrijeme).empty() ? trenutnoVrijemeDMYHM() : trim(datumVrijeme);
        int noviId = sljedeciIdZapisa();

        KartonZapis novi(
            noviId,
            pacijentId,
            ljekarId,
            normalizujId(terminId),
            normalizujId(uputnicaId),
            konacniDatum,
            cistNalaz,
            dijagnoze[idxDij].getSifra(),
            cistaTerapija,
            1
        );

        osigurajKapacitet(zapisi, brojZapisa, kapacitetZapisa, 128);
        zapisi[brojZapisa++] = novi;

        if (!sacuvajKartonZapise()) {
            --brojZapisa; // rollback u memoriji
            return RezultatUnosaNalaza(false, -1, "Greska pri cuvanju zapisa u karton_zapisi.csv.");
        }

        upisiUDnevnik(ljekarId, pacijentId, "UNOS_NALAZA", "DOZVOLJENO",
                      "Dodat zapis #" + std::to_string(noviId) + " (dijagnoza=" + dijagnoze[idxDij].getSifra() + ")");

        return RezultatUnosaNalaza(
            true,
            noviId,
            "Nalaz, dijagnoza (" + dijagnoze[idxDij].getSifra() + " - " + dijagnoze[idxDij].getNaziv() +
                ") i terapija su uspjesno sacuvani u kartonu (zapis #" + std::to_string(noviId) + ")."
        );
    }

    void pretraziDijagnoze(const std::string& kljuc, int maxRezultata = 15) const {
        std::string k = naMalaSlova(trim(kljuc));
        int prikazano = 0;
        std::cout << "\n--- Pretraga aktivnih dijagnoza ('" << kljuc << "') ---\n";
        for (int i = 0; i < brojDijagnoza && prikazano < maxRezultata; ++i) {
            if (dijagnoze[i].getAktivna() != 1) continue;
            if (k.empty() ||
                naMalaSlova(dijagnoze[i].getSifra()).find(k) != std::string::npos ||
                naMalaSlova(dijagnoze[i].getNaziv()).find(k) != std::string::npos) {
                std::cout << dijagnoze[i].getSifra() << " | " << dijagnoze[i].getNaziv() << "\n";
                ++prikazano;
            }
        }
        if (prikazano == 0) {
            std::cout << "Nema pronadjenih aktivnih dijagnoza.\n";
        }
    }

    void prikaziKartonPacijenta(int ljekarId, int pacijentId) const {
        std::string greska;
        if (!provjeriPravoPristupaLjekara(ljekarId, pacijentId, "", greska)) {
            upisiUDnevnik(ljekarId, pacijentId, "POKUSAJ_NEOVLASTENOG_PRISTUPA", "ODBIJENO", greska);
            std::cout << greska << "\n";
            return;
        }
        upisiUDnevnik(ljekarId, pacijentId, "PREGLED_KARTONA", "DOZVOLJENO", "Uvid ljekara u karton pacijenta");
        std::cout << "\n--- Karton pacijenta ID=" << pacijentId << " ---\n";
        int brojac = 0;
        for (int i = 0; i < brojZapisa; ++i) {
            if (zapisi[i].getPacijentId() != pacijentId) continue;
            std::cout << "#" << zapisi[i].getId()
                      << " | " << zapisi[i].getDatumVrijeme()
                      << " | Ljekar=" << zapisi[i].getLjekarId()
                      << " | Dijagnoza=" << zapisi[i].getDijagnozaSifra()
                      << " | Nalaz: " << zapisi[i].getNalaz()
                      << " | Terapija: " << zapisi[i].getTerapija() << "\n";
            ++brojac;
        }
        if (brojac == 0) {
            std::cout << "Nema zapisa u kartonu.\n";
        }
    }

    int getBrojZapisa() const { return brojZapisa; }
    int getBrojDijagnoza() const { return brojDijagnoza; }
};

#endif