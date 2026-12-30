#ifndef OBRADA_HITNE_UPUTNICE_I_DODJELA_DODATNOG_TERMINA_10_H_INCLUDED
#define OBRADA_HITNE_UPUTNICE_I_DODJELA_DODATNOG_TERMINA_10_H_INCLUDED


#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>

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
        const std::string& noviStatus,
        const std::string& koZakazao,
        const std::string& novaNapomena
    ) {
        pacijentId = idPacijenta;
        uputnicaId = idUputnice;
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

    static int podijeliCsv(const std::string& linija, std::string* kolone, int maxKolona) {
        char sep = detektujSeparator(linija);
        int brojac = 0;
        std::string token;
        bool uNavodnicima = false;
        for (size_t i = 0; i < linija.size(); ++i) {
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

    static bool parsirajDatumTimeT(const std::string& tekst, std::time_t& rezultat) {
        if (tekst.size() < 10) return false;
        int d = 0, m = 0, g = 0;
        int sat = 8, min = 0;
        try {
            if (tekst[2] == '.' && tekst[5] == '.') {
                d = std::stoi(tekst.substr(0, 2));
                m = std::stoi(tekst.substr(3, 2));
                g = std::stoi(tekst.substr(6, 4));
                if (tekst.size() >= 16 && tekst[10] == ' ') {
                    sat = std::stoi(tekst.substr(11, 2));
                    min = std::stoi(tekst.substr(14, 2));
                }
            } else if (tekst[4] == '-' && tekst[7] == '-') {
                g = std::stoi(tekst.substr(0, 4));
                m = std::stoi(tekst.substr(5, 2));
                d = std::stoi(tekst.substr(8, 2));
                if (tekst.size() >= 16 && (tekst[10] == ' ' || tekst[10] == 'T')) {
                    sat = std::stoi(tekst.substr(11, 2));
                    min = std::stoi(tekst.substr(14, 2));
                }
            } else {
                return false;
            }
        } catch (...) {
            return false;
        }

        std::tm tmVrijeme = {};
        tmVrijeme.tm_year = g - 1900;
        tmVrijeme.tm_mon = m - 1;
        tmVrijeme.tm_mday = d;
        tmVrijeme.tm_hour = sat;
        tmVrijeme.tm_min = min;
        tmVrijeme.tm_sec = 0;
        tmVrijeme.tm_isdst = -1;

        rezultat = std::mktime(&tmVrijeme);
        return (rezultat != static_cast<std::time_t>(-1));
    }

    static bool jeMedicinskaSestra(const std::string& uloga) {
        return uloga == "Medicinska sestra" || uloga == "MEDICINSKA_SESTRA" || uloga == "sestra";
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
        oslobodi();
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
};

#endif
