#ifndef OBRADA_HITNE_UPUTNICE_I_DODJELA_DODATNOG_TERMINA_10_H_INCLUDED
#define OBRADA_HITNE_UPUTNICE_I_DODJELA_DODATNOG_TERMINA_10_H_INCLUDED

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>
#include <cstddef>
#include <cctype>

class PutanjeHitnihUputnica {
private:
    std::string korijen;

public:
    explicit PutanjeHitnihUputnica(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : korijen(korijenBaze) {}

    std::string uputniceCsv() const { return korijen + "/podaci_csv/uputnice.csv"; }
    std::string terminiCsv() const { return korijen + "/podaci_csv/termini.csv"; }
    std::string ljekariCsv() const { return korijen + "/podaci_csv/ljekari.csv"; }
    std::string konfiguracijaTxt() const { return korijen + "/konfiguracija/konfiguracija.txt"; }
};

class ZapisUputnice {
private:
    std::string id;
    std::string pacijentId;
    std::string specijalnost;
    std::string hitnost;
    std::string datumVazenjaDo;
    int iskoristena;
    int statusVazeca;

public:
    ZapisUputnice() : iskoristena(0), statusVazeca(1) {}

    ZapisUputnice(
        const std::string& idUputnice,
        const std::string& idPacijenta,
        const std::string& spec,
        const std::string& hit,
        const std::string& vaziDo,
        int isk,
        int vaz
    )
        : id(idUputnice),
          pacijentId(idPacijenta),
          specijalnost(spec),
          hitnost(hit),
          datumVazenjaDo(vaziDo),
          iskoristena(isk),
          statusVazeca(vaz) {}

    const std::string& getId() const { return id; }
    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    const std::string& getHitnost() const { return hitnost; }
    const std::string& getDatumVazenjaDo() const { return datumVazenjaDo; }
    int getIskoristena() const { return iskoristena; }
    int getStatusVazeca() const { return statusVazeca; }

    void oznaciIskoristena() { iskoristena = 1; }
};

class ZapisTerminaHitno {
private:
    std::string id;
    std::string ljekarId;
    std::string ambulantId;
    std::string pacijentId;
    std::string uputnicaId;
    std::string datumVrijeme;
    std::string trajanjeMin;
    std::string tipTermina;
    std::string status;
    std::string zakazao;
    std::string napomena;

public:
    ZapisTerminaHitno() {}

    ZapisTerminaHitno(
        const std::string& idT,
        const std::string& ljekarT,
        const std::string& ambT,
        const std::string& pacT,
        const std::string& upT,
        const std::string& dtT,
        const std::string& trajT,
        const std::string& tipT,
        const std::string& stT,
        const std::string& zakT,
        const std::string& napT
    )
        : id(idT),
          ljekarId(ljekarT),
          ambulantId(ambT),
          pacijentId(pacT),
          uputnicaId(upT),
          datumVrijeme(dtT),
          trajanjeMin(trajT),
          tipTermina(tipT),
          status(stT),
          zakazao(zakT),
          napomena(napT) {}

    const std::string& getId() const { return id; }
    const std::string& getLjekarId() const { return ljekarId; }
    const std::string& getAmbulantId() const { return ambulantId; }
    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getUputnicaId() const { return uputnicaId; }
    const std::string& getDatumVrijeme() const { return datumVrijeme; }
    const std::string& getTrajanjeMin() const { return trajanjeMin; }
    const std::string& getTipTermina() const { return tipTermina; }
    const std::string& getStatus() const { return status; }
    const std::string& getZakazao() const { return zakazao; }
    const std::string& getNapomena() const { return napomena; }

    void dodijeliPacijentu(
        const std::string& idPacijenta,
        const std::string& idUputnice,
        const std::string& noviTip,
        const std::string& noviStatus,
        const std::string& koZakazao,
        const std::string& novaNapomena
    ) {
        pacijentId = idPacijenta;
        uputnicaId = idUputnice;
        tipTermina = noviTip;
        status = noviStatus;
        zakazao = koZakazao;
        napomena = novaNapomena;
    }
};

class RezultatObradeHitneUputnice {
private:
    bool uspjeh;
    bool potrebnaRucnaDodjela;
    std::string dodijeljeniTerminId;
    std::string datumTermina;
    std::string poruka;

public:
    RezultatObradeHitneUputnice()
        : uspjeh(false), potrebnaRucnaDodjela(false) {}

    RezultatObradeHitneUputnice(
        bool ok,
        bool rucno,
        const std::string& terminId,
        const std::string& datum,
        const std::string& msg
    )
        : uspjeh(ok),
          potrebnaRucnaDodjela(rucno),
          dodijeljeniTerminId(terminId),
          datumTermina(datum),
          poruka(msg) {}

    bool jeUspjesno() const { return uspjeh; }
    bool jePotrebnaRucnaDodjela() const { return potrebnaRucnaDodjela; }
    const std::string& getDodijeljeniTerminId() const { return dodijeljeniTerminId; }
    const std::string& getDatumTermina() const { return datumTermina; }
    const std::string& getPoruka() const { return poruka; }
};

class ObradaHitneUputnice {
private:
    PutanjeHitnihUputnica putanje;
    int pragDanaN;

    ZapisUputnice* uputnice;
    int brojUputnica;
    int kapacitetUputnica;

    ZapisTerminaHitno* termini;
    int brojTermina;
    int kapacitetTermina;

    std::string zaglavljeUputnice;
    std::string zaglavljeTermini;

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

    static std::string naMala(const std::string& s) {
        std::string out = s;
        for (std::size_t i = 0; i < out.size(); ++i) {
            out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
        }
        return out;
    }

    static std::string csvEscapuj(const std::string& s) {
        bool trebaNavodnike = false;
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == ',' || s[i] == ';' || s[i] == '"' || s[i] == '\n' || s[i] == '\r') {
                trebaNavodnike = true;
                break;
            }
        }
        if (!trebaNavodnike) return s;
        std::string izlaz = "\"";
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '"') izlaz += "\"\"";
            else if (s[i] == '\n' || s[i] == '\r') izlaz += ' ';
            else izlaz += s[i];
        }
        izlaz += "\"";
        return izlaz;
    }

    static char detektujSeparator(const std::string& linija) {
        int tackaZarez = 0;
        int zarez = 0;
        bool uNavodnicima = false;
        for (std::size_t i = 0; i < linija.size(); ++i) {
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
        for (std::size_t i = 0; i < linija.size(); ++i) {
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

    static int sigurnoStoi(const std::string& s, int podrazumijevano = 0) {
        if (s.empty()) return podrazumijevano;
        try {
            return std::stoi(s);
        } catch (...) {
            return podrazumijevano;
        }
    }

    static bool parsirajDatumTimeT(const std::string& tekst, std::time_t& rezultat, bool krajDanaAkoNemaVremena = false) {
        std::string t = trim(tekst);
        if (t.size() < 10) return false;
        int d = 0, m = 0, g = 0;
        int sat = krajDanaAkoNemaVremena ? 23 : 0;
        int min = krajDanaAkoNemaVremena ? 59 : 0;
        int sek = krajDanaAkoNemaVremena ? 59 : 0;
        bool imaVrijeme = false;

        try {
            if (t[2] == '.' && t[5] == '.') {
                d = std::stoi(t.substr(0, 2));
                m = std::stoi(t.substr(3, 2));
                g = std::stoi(t.substr(6, 4));
                if (t.size() >= 16 && t[10] == ' ') {
                    sat = std::stoi(t.substr(11, 2));
                    min = std::stoi(t.substr(14, 2));
                    sek = 0;
                    imaVrijeme = true;
                }
            } else if (t[4] == '-' && t[7] == '-') {
                g = std::stoi(t.substr(0, 4));
                m = std::stoi(t.substr(5, 2));
                d = std::stoi(t.substr(8, 2));
                if (t.size() >= 16 && (t[10] == ' ' || t[10] == 'T')) {
                    sat = std::stoi(t.substr(11, 2));
                    min = std::stoi(t.substr(14, 2));
                    sek = 0;
                    imaVrijeme = true;
                }
            } else {
                return false;
            }
        } catch (...) {
            return false;
        }

        if (imaVrijeme) {
            sek = 0;
        }

        std::tm tmVrijeme = {};
        tmVrijeme.tm_year = g - 1900;
        tmVrijeme.tm_mon = m - 1;
        tmVrijeme.tm_mday = d;
        tmVrijeme.tm_hour = sat;
        tmVrijeme.tm_min = min;
        tmVrijeme.tm_sec = sek;
        tmVrijeme.tm_isdst = -1;

        rezultat = std::mktime(&tmVrijeme);
        return (rezultat != static_cast<std::time_t>(-1));
    }

    static bool jeMedicinskaSestra(const std::string& uloga) {
        std::string u = naMala(trim(uloga));
        return u == "medicinska sestra" || u == "medicinska_sestra" || u == "sestra";
    }

    void oslobodi() {
        delete[] uputnice; uputnice = nullptr; brojUputnica = 0; kapacitetUputnica = 0;
        delete[] termini; termini = nullptr; brojTermina = 0; kapacitetTermina = 0;
    }

    void osigurajKapacitetUputnice() {
        if (brojUputnica < kapacitetUputnica) return;
        int nk = (kapacitetUputnica == 0) ? 64 : kapacitetUputnica * 2;
        ZapisUputnice* nov = new ZapisUputnice[nk];
        for (int i = 0; i < brojUputnica; ++i) nov[i] = uputnice[i];
        delete[] uputnice;
        uputnice = nov;
        kapacitetUputnica = nk;
    }

    void osigurajKapacitetTermini() {
        if (brojTermina < kapacitetTermina) return;
        int nk = (kapacitetTermina == 0) ? 128 : kapacitetTermina * 2;
        ZapisTerminaHitno* nov = new ZapisTerminaHitno[nk];
        for (int i = 0; i < brojTermina; ++i) nov[i] = termini[i];
        delete[] termini;
        termini = nov;
        kapacitetTermina = nk;
    }

    void kopirajIz(const ObradaHitneUputnice& drugi) {
        putanje = drugi.putanje;
        pragDanaN = drugi.pragDanaN;
        zaglavljeUputnice = drugi.zaglavljeUputnice;
        zaglavljeTermini = drugi.zaglavljeTermini;

        brojUputnica = drugi.brojUputnica;
        kapacitetUputnica = drugi.kapacitetUputnica;
        uputnice = (kapacitetUputnica > 0) ? new ZapisUputnice[kapacitetUputnica] : nullptr;
        for (int i = 0; i < brojUputnica; ++i) uputnice[i] = drugi.uputnice[i];

        brojTermina = drugi.brojTermina;
        kapacitetTermina = drugi.kapacitetTermina;
        termini = (kapacitetTermina > 0) ? new ZapisTerminaHitno[kapacitetTermina] : nullptr;
        for (int i = 0; i < brojTermina; ++i) termini[i] = drugi.termini[i];
    }

    void ucitajKonfiguraciju() {
        pragDanaN = 7;
        std::ifstream f(putanje.konfiguracijaTxt().c_str());
        if (!f.is_open()) return;
        std::string linija;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty() || linija[0] == '#') continue;
            std::size_t pos = linija.find('=');
            if (pos == std::string::npos) continue;
            std::string kljuc = naMala(trim(linija.substr(0, pos)));
            std::string vrijednost = trim(linija.substr(pos + 1));
            if (kljuc == "n" || kljuc == "prag_hitni_dani" || kljuc == "rok_hitne_uputnice_dani") {
                int v = sigurnoStoi(vrijednost, 7);
                if (v > 0) pragDanaN = v;
            }
        }
    }

    void ucitajUputnice() {
        zaglavljeUputnice = "id,pacijent_id,specijalnost,hitnost,datum_vazenja_do,iskoristena,vazeca";
        std::ifstream f(putanje.uputniceCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeUputnice = linija; prvi = false; continue; }
            std::string kol[12];
            int n = podijeliCsv(linija, kol, 12);
            if (n < 4) continue;
            std::string vaziDo = (n >= 5) ? kol[4] : "";
            int isk = (n >= 6) ? sigurnoStoi(kol[5], 0) : 0;
            int vaz = (n >= 7) ? sigurnoStoi(kol[6], 1) : 1;
            osigurajKapacitetUputnice();
            uputnice[brojUputnica++] = ZapisUputnice(kol[0], kol[1], kol[2], kol[3], vaziDo, isk, vaz);
        }
    }

    void ucitajTermine() {
        zaglavljeTermini = "id,ljekar_id,ambulant_id,pacijent_id,uputnica_id,datum_vrijeme,trajanje_min,tip_termina,status,zakazao,napomena";
        std::ifstream f(putanje.terminiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeTermini = linija; prvi = false; continue; }
            std::string kol[14];
            int n = podijeliCsv(linija, kol, 14);
            if (n < 9) continue;
            std::string zak = (n >= 10) ? kol[9] : "";
            std::string nap = (n >= 11) ? kol[10] : "";
            osigurajKapacitetTermini();
            termini[brojTermina++] = ZapisTerminaHitno(
                kol[0], kol[1], kol[2], kol[3], kol[4], kol[5], kol[6], kol[7], kol[8], zak, nap
            );
        }
    }

    bool sacuvajUputnice() const {
        std::ofstream f(putanje.uputniceCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeUputnice << "\n";
        for (int i = 0; i < brojUputnica; ++i) {
            f << csvEscapuj(uputnice[i].getId()) << ","
              << csvEscapuj(uputnice[i].getPacijentId()) << ","
              << csvEscapuj(uputnice[i].getSpecijalnost()) << ","
              << csvEscapuj(uputnice[i].getHitnost()) << ","
              << csvEscapuj(uputnice[i].getDatumVazenjaDo()) << ","
              << uputnice[i].getIskoristena() << ","
              << uputnice[i].getStatusVazeca() << "\n";
        }
        f.flush();
        bool ok = !f.fail();
        f.close();
        return ok;
    }

    bool sacuvajTermine() const {
        std::ofstream f(putanje.terminiCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeTermini << "\n";
        for (int i = 0; i < brojTermina; ++i) {
            f << csvEscapuj(termini[i].getId()) << ","
              << csvEscapuj(termini[i].getLjekarId()) << ","
              << csvEscapuj(termini[i].getAmbulantId()) << ","
              << csvEscapuj(termini[i].getPacijentId()) << ","
              << csvEscapuj(termini[i].getUputnicaId()) << ","
              << csvEscapuj(termini[i].getDatumVrijeme()) << ","
              << csvEscapuj(termini[i].getTrajanjeMin()) << ","
              << csvEscapuj(termini[i].getTipTermina()) << ","
              << csvEscapuj(termini[i].getStatus()) << ","
              << csvEscapuj(termini[i].getZakazao()) << ","
              << csvEscapuj(termini[i].getNapomena()) << "\n";
        }
        f.flush();
        bool ok = !f.fail();
        f.close();
        return ok;
    }

    int pronadjiUputnicu(const std::string& idUputnice) const {
        for (int i = 0; i < brojUputnica; ++i) {
            if (uputnice[i].getId() == idUputnice) return i;
        }
        return -1;
    }

    bool postojiTerminId(const std::string& idTermina) const {
        for (int i = 0; i < brojTermina; ++i) {
            if (termini[i].getId() == idTermina) return true;
        }
        return false;
    }

    bool provjeriVazenjeINeiskoristenost(const ZapisUputnice& u, const std::string& referentniDatum) const {
        if (u.getStatusVazeca() == 0 || u.getIskoristena() != 0) {
            return false;
        }
        std::string hit = naMala(trim(u.getHitnost()));
        if (hit != "hitna" && hit != "hitno") {
            return false;
        }
        std::time_t refT = 0;
        std::time_t rokT = 0;
        if (parsirajDatumTimeT(referentniDatum, refT, false) &&
            parsirajDatumTimeT(u.getDatumVazenjaDo(), rokT, true)) {
            if (rokT < refT) return false;
        }
        return true;
    }

    int pronadjiSlobodanTerminUNarednihNDana(const std::string& referentniDatum) const {
        std::time_t refT = 0;
        if (!parsirajDatumTimeT(referentniDatum, refT, false)) {
            return -1;
        }
        double maxSekundi = static_cast<double>(pragDanaN) * 86400.0;
        for (int i = 0; i < brojTermina; ++i) {
            if (naMala(trim(termini[i].getStatus())) != "slobodan") continue;
            std::time_t tTermin = 0;
            if (!parsirajDatumTimeT(termini[i].getDatumVrijeme(), tTermin, false)) continue;
            double razlika = std::difftime(tTermin, refT);
            if (razlika >= 0.0 && razlika <= maxSekundi) {
                return i;
            }
        }
        return -1;
    }

public:
    explicit ObradaHitneUputnice(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : putanje(korijenBaze),
          pragDanaN(7),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          termini(nullptr), brojTermina(0), kapacitetTermina(0) {}

    ObradaHitneUputnice(const ObradaHitneUputnice& drugi)
        : putanje(drugi.putanje),
          pragDanaN(drugi.pragDanaN),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          termini(nullptr), brojTermina(0), kapacitetTermina(0) {
        kopirajIz(drugi);
    }

    ObradaHitneUputnice& operator=(const ObradaHitneUputnice& drugi) {
        if (this != &drugi) {
            oslobodi();
            kopirajIz(drugi);
        }
        return *this;
    }

    ~ObradaHitneUputnice() { oslobodi(); }

    void ucitajIzBaze() {
        oslobodi();
        ucitajKonfiguraciju();
        ucitajUputnice();
        ucitajTermine();
    }

    int getPragDanaN() const { return pragDanaN; }
    int getBrojUputnica() const { return brojUputnica; }
    int getBrojTermina() const { return brojTermina; }

    RezultatObradeHitneUputnice obradiHitnuUputnicu(
        const std::string& idUputnice,
        const std::string& referentniDatum
    ) {
        int idxU = pronadjiUputnicu(idUputnice);
        if (idxU == -1) {
            return RezultatObradeHitneUputnice(false, false, "", "", "Zahtjev odbijen: uputnica ne postoji.");
        }

        if (!provjeriVazenjeINeiskoristenost(uputnice[idxU], referentniDatum)) {
            return RezultatObradeHitneUputnice(
                false, false, "", "", "Zahtjev odbijen: uputnica je nevazeca, iskoristena ili nije hitna."
            );
        }

        int idxT = pronadjiSlobodanTerminUNarednihNDana(referentniDatum);
        if (idxT == -1) {
            return RezultatObradeHitneUputnice(
                false,
                true,
                "",
                "",
                "Nema slobodnih termina u narednih n dana. Zahtjev je proslijedjen medicinskoj sestri za rucnu dodjelu."
            );
        }

        termini[idxT].dodijeliPacijentu(
            uputnice[idxU].getPacijentId(),
            uputnice[idxU].getId(),
            "HITNI",
            "ZAKAZAN",
            "SISTEM",
            "Hitna uputnica"
        );
        uputnice[idxU].oznaciIskoristena();

        if (!sacuvajTermine() || !sacuvajUputnice()) {
            return RezultatObradeHitneUputnice(false, false, "", "", "Greska pri cuvanju izmjena u bazi.");
        }

        return RezultatObradeHitneUputnice(
            true,
            false,
            termini[idxT].getId(),
            termini[idxT].getDatumVrijeme(),
            "Dodijeljen je termin za hitnu uputnicu."
        );
    }

    RezultatObradeHitneUputnice rucnoDodijeliDodatniTermin(
        const std::string& ulogaKorisnika,
        const std::string& idUputnice,
        const std::string& idLjekara,
        const std::string& idAmbulante,
        const std::string& datumVrijeme,
        const std::string& trajanjeMin
    ) {
        if (!jeMedicinskaSestra(ulogaKorisnika)) {
            return RezultatObradeHitneUputnice(
                false, true, "", "", "Pristup odbijen: rucnu dodjelu dodatnog termina vrsi medicinska sestra."
            );
        }

        int idxU = pronadjiUputnicu(idUputnice);
        if (idxU == -1) {
            return RezultatObradeHitneUputnice(false, true, "", "", "Uputnica ne postoji.");
        }

        if (uputnice[idxU].getStatusVazeca() == 0 || uputnice[idxU].getIskoristena() != 0) {
            return RezultatObradeHitneUputnice(
                false, true, "", "", "Uputnica je nevazeca ili vec iskoristena."
            );
        }

        int noviBroj = brojTermina + 1;
        std::string noviId = "HIT_" + std::to_string(noviBroj);
        while (postojiTerminId(noviId)) {
            ++noviBroj;
            noviId = "HIT_" + std::to_string(noviBroj);
        }

        ZapisTerminaHitno noviTermin(
            noviId,
            idLjekara,
            idAmbulante,
            uputnice[idxU].getPacijentId(),
            uputnice[idxU].getId(),
            datumVrijeme,
            trajanjeMin,
            "HITNI",
            "ZAKAZAN",
            "MEDICINSKA_SESTRA",
            "Rucno dodijeljen dodatni termin"
        );

        osigurajKapacitetTermini();
        termini[brojTermina++] = noviTermin;
        uputnice[idxU].oznaciIskoristena();

        if (!sacuvajTermine() || !sacuvajUputnice()) {
            return RezultatObradeHitneUputnice(false, true, "", "", "Greska pri cuvanju dodatnog termina.");
        }

        return RezultatObradeHitneUputnice(
            true,
            false,
            noviId,
            datumVrijeme,
            "Medicinska sestra je rucno dodijelila dodatni termin za hitnu uputnicu."
        );
    }
};

#endif
