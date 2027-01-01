#ifndef KONTROLNI_PREGLEDI_I_ZATVARANJE_UPUTNICE11_H_INCLUDED
#define KONTROLNI_PREGLEDI_I_ZATVARANJE_UPUTNICE11_H_INCLUDED

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class PutanjeKontrolnihPregleda {
private:
    std::string korijen;

public:
    explicit PutanjeKontrolnihPregleda(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : korijen(korijenBaze) {}

    std::string uputniceCsv() const { return korijen + "/podaci_csv/uputnice.csv"; }
    std::string terminiCsv() const { return korijen + "/podaci_csv/termini.csv"; }
    std::string kartonZapisiCsv() const { return korijen + "/podaci_csv/karton_zapisi.csv"; }
    std::string pacijentiCsv() const { return korijen + "/podaci_csv/pacijenti.csv"; }
    std::string dnevnikPristupaTxt() const { return korijen + "/logovi_i_izvjestaji_txt/dnevnik_pristupa.txt"; }
};

class ZapisUputniceKontrola {
private:
    std::string id;
    std::string pacijentId;
    std::string specijalnost;
    std::string hitnost;
    std::string datumVazenjaDo;
    int iskoristena;
    int statusVazeca;
    int brojKontrolnihPregleda;
    std::string statusUputnice;

public:
    ZapisUputniceKontrola()
        : iskoristena(0), statusVazeca(1), brojKontrolnihPregleda(0), statusUputnice("OTVORENA") {}

    ZapisUputniceKontrola(
        const std::string& idUputnice,
        const std::string& idPacijenta,
        const std::string& spec,
        const std::string& hit,
        const std::string& vaziDo,
        int isk,
        int vaz,
        int kontrole,
        const std::string& stUp
    )
        : id(idUputnice),
          pacijentId(idPacijenta),
          specijalnost(spec),
          hitnost(hit),
          datumVazenjaDo(vaziDo),
          iskoristena(isk),
          statusVazeca(vaz),
          brojKontrolnihPregleda(kontrole),
          statusUputnice(stUp) {}

    const std::string& getId() const { return id; }
    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getSpecijalnost() const { return specijalnost; }
    const std::string& getHitnost() const { return hitnost; }
    const std::string& getDatumVazenjaDo() const { return datumVazenjaDo; }
    int getIskoristena() const { return iskoristena; }
    int getStatusVazeca() const { return statusVazeca; }
    int getBrojKontrolnihPregleda() const { return brojKontrolnihPregleda; }
    const std::string& getStatusUputnice() const { return statusUputnice; }

    bool mozeZakazatiKontrolu(int maksimumKontrola = 2) const {
        if (statusVazeca == 0 || statusUputnice == "ZATVORENA") return false;
        return brojKontrolnihPregleda < maksimumKontrola;
    }

    void evidentirajKontrolu() { ++brojKontrolnihPregleda; }

    void zatvoriUputnicu() {
        statusUputnice = "ZATVORENA";
        statusVazeca = 0;
        iskoristena = 1;
    }
};

class ZapisTerminaKontrola {
private:
    std::string id, ljekarId, ambulantId, pacijentId, uputnicaId;
    std::string datumVrijeme, trajanjeMin, tipTermina, status, zakazao, napomena;

public:
    ZapisTerminaKontrola() {}
    ZapisTerminaKontrola(
        const std::string& idT, const std::string& ljekarT, const std::string& ambT,
        const std::string& pacT, const std::string& upT, const std::string& dtT,
        const std::string& trajT, const std::string& tipT, const std::string& stT,
        const std::string& zakT, const std::string& napT
    )
        : id(idT), ljekarId(ljekarT), ambulantId(ambT), pacijentId(pacT), uputnicaId(upT),
          datumVrijeme(dtT), trajanjeMin(trajT), tipTermina(tipT), status(stT),
          zakazao(zakT), napomena(napT) {}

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
};

class ZapisKartonaKontrola {
private:
    std::string id, pacijentId, ljekarId, terminId, uputnicaId;
    std::string datumVrijeme, nalaz, dijagnoza, terapija, zakljucano;

public:
    ZapisKartonaKontrola() {}
    ZapisKartonaKontrola(
        const std::string& idK, const std::string& pacK, const std::string& ljekK,
        const std::string& termK, const std::string& upK, const std::string& dtK,
        const std::string& nalK, const std::string& diagK, const std::string& terK,
        const std::string& zakK
    )
        : id(idK), pacijentId(pacK), ljekarId(ljekK), terminId(termK), uputnicaId(upK),
          datumVrijeme(dtK), nalaz(nalK), dijagnoza(diagK), terapija(terK), zakljucano(zakK) {}

    const std::string& getId() const { return id; }
    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getLjekarId() const { return ljekarId; }
    const std::string& getTerminId() const { return terminId; }
    const std::string& getUputnicaId() const { return uputnicaId; }
    const std::string& getDatumVrijeme() const { return datumVrijeme; }
    const std::string& getNalaz() const { return nalaz; }
    const std::string& getDijagnoza() const { return dijagnoza; }
    const std::string& getTerapija() const { return terapija; }
    const std::string& getZakljucano() const { return zakljucano; }
};

class ZapisPacijentaIzabraniLjekar {
private:
    std::string pacijentId, izabraniLjekarId;

public:
    ZapisPacijentaIzabraniLjekar() {}
    ZapisPacijentaIzabraniLjekar(const std::string& idP, const std::string& idL)
        : pacijentId(idP), izabraniLjekarId(idL) {}

    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getIzabraniLjekarId() const { return izabraniLjekarId; }
};

class RezultatKontrolnogPregleda {
private:
    bool uspjeh, blokiranaKontrola, zatvorenaUputnica;
    std::string izabraniLjekarId, poruka;

public:
    RezultatKontrolnogPregleda()
        : uspjeh(false), blokiranaKontrola(false), zatvorenaUputnica(false) {}

    RezultatKontrolnogPregleda(
        bool ok, bool blok, bool zatv,
        const std::string& idIzabranog, const std::string& msg
    )
        : uspjeh(ok), blokiranaKontrola(blok), zatvorenaUputnica(zatv),
          izabraniLjekarId(idIzabranog), poruka(msg) {}

    bool jeUspjesno() const { return uspjeh; }
    bool jeBlokiranaKontrola() const { return blokiranaKontrola; }
    bool jeZatvorenaUputnica() const { return zatvorenaUputnica; }
    const std::string& getIzabraniLjekarId() const { return izabraniLjekarId; }
    const std::string& getPoruka() const { return poruka; }
};

class KontrolniPreglediIUputnica {
private:
    static const int MAKSIMUM_KONTROLA = 2;
    PutanjeKontrolnihPregleda putanje;

    ZapisUputniceKontrola* uputnice;
    int brojUputnica, kapacitetUputnica;

    ZapisTerminaKontrola* termini;
    int brojTermina, kapacitetTermina;

    ZapisKartonaKontrola* kartoni;
    int brojKartona, kapacitetKartona;

    ZapisPacijentaIzabraniLjekar* pacijenti;
    int brojPacijenata, kapacitetPacijenata;

    std::string zaglavljeUputnice, zaglavljeTermini, zaglavljeKartoni;

    static std::string trim(const std::string& s) {
        size_t start = 0;
        while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) ++start;
        size_t end = s.size();
        while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) --end;
        return s.substr(start, end - start);
    }

    static std::string csvEscape(const std::string& s) {
        bool trebaNavodnike = false;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == ',' || s[i] == ';' || s[i] == '"' || s[i] == '\n' || s[i] == '\r') {
                trebaNavodnike = true;
                break;
            }
        }
        if (!trebaNavodnike) return s;
        std::string out = "\"";
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] == '"') out += "\"\"";
            else if (s[i] == '\n' || s[i] == '\r') out += ' ';
            else out += s[i];
        }
        out += "\"";
        return out;
    }

    static char detektujSeparator(const std::string& linija) {
        int tackaZarez = 0, zarez = 0;
        bool uNavodnicima = false;
        for (size_t i = 0; i < linija.size(); ++i) {
            char c = linija[i];
            if (c == '"') uNavodnicima = !uNavodnicima;
            else if (!uNavodnicima) {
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
                if (brojac < maxKolona) kolone[brojac++] = trim(token);
                token.clear();
            } else {
                token += c;
            }
        }
        if (brojac < maxKolona) kolone[brojac++] = trim(token);
        return brojac;
    }

    static int sigurnoStoi(const std::string& s, int podrazumijevano = 0) {
        if (s.empty()) return podrazumijevano;
        try { return std::stoi(s); } catch (...) { return podrazumijevano; }
    }

    static bool jeSpecijalista(const std::string& uloga) {
        return uloga == "Ljekar specijalista" || uloga == "Specijalista" || uloga == "SPECIJALISTA";
    }

    void oslobodi() {
        delete[] uputnice; uputnice = nullptr; brojUputnica = 0; kapacitetUputnica = 0;
        delete[] termini; termini = nullptr; brojTermina = 0; kapacitetTermina = 0;
        delete[] kartoni; kartoni = nullptr; brojKartona = 0; kapacitetKartona = 0;
        delete[] pacijenti; pacijenti = nullptr; brojPacijenata = 0; kapacitetPacijenata = 0;
    }

    void osigurajKapacitetUputnice() {
        if (brojUputnica < kapacitetUputnica) return;
        int nk = (kapacitetUputnica == 0) ? 64 : kapacitetUputnica * 2;
        ZapisUputniceKontrola* nov = new ZapisUputniceKontrola[nk];
        for (int i = 0; i < brojUputnica; ++i) nov[i] = uputnice[i];
        delete[] uputnice; uputnice = nov; kapacitetUputnica = nk;
    }

    void osigurajKapacitetTermini() {
        if (brojTermina < kapacitetTermina) return;
        int nk = (kapacitetTermina == 0) ? 128 : kapacitetTermina * 2;
        ZapisTerminaKontrola* nov = new ZapisTerminaKontrola[nk];
        for (int i = 0; i < brojTermina; ++i) nov[i] = termini[i];
        delete[] termini; termini = nov; kapacitetTermina = nk;
    }

    void osigurajKapacitetKartoni() {
        if (brojKartona < kapacitetKartona) return;
        int nk = (kapacitetKartona == 0) ? 128 : kapacitetKartona * 2;
        ZapisKartonaKontrola* nov = new ZapisKartonaKontrola[nk];
        for (int i = 0; i < brojKartona; ++i) nov[i] = kartoni[i];
        delete[] kartoni; kartoni = nov; kapacitetKartona = nk;
    }

    void osigurajKapacitetPacijenti() {
        if (brojPacijenata < kapacitetPacijenata) return;
        int nk = (kapacitetPacijenata == 0) ? 64 : kapacitetPacijenata * 2;
        ZapisPacijentaIzabraniLjekar* nov = new ZapisPacijentaIzabraniLjekar[nk];
        for (int i = 0; i < brojPacijenata; ++i) nov[i] = pacijenti[i];
        delete[] pacijenti; pacijenti = nov; kapacitetPacijenata = nk;
    }

    void kopirajIz(const KontrolniPreglediIUputnica& drugi) {
        putanje = drugi.putanje;
        zaglavljeUputnice = drugi.zaglavljeUputnice;
        zaglavljeTermini = drugi.zaglavljeTermini;
        zaglavljeKartoni = drugi.zaglavljeKartoni;

        brojUputnica = drugi.brojUputnica;
        kapacitetUputnica = drugi.kapacitetUputnica;
        uputnice = (kapacitetUputnica > 0) ? new ZapisUputniceKontrola[kapacitetUputnica] : nullptr;
        for (int i = 0; i < brojUputnica; ++i) uputnice[i] = drugi.uputnice[i];

        brojTermina = drugi.brojTermina;
        kapacitetTermina = drugi.kapacitetTermina;
        termini = (kapacitetTermina > 0) ? new ZapisTerminaKontrola[kapacitetTermina] : nullptr;
        for (int i = 0; i < brojTermina; ++i) termini[i] = drugi.termini[i];

        brojKartona = drugi.brojKartona;
        kapacitetKartona = drugi.kapacitetKartona;
        kartoni = (kapacitetKartona > 0) ? new ZapisKartonaKontrola[kapacitetKartona] : nullptr;
        for (int i = 0; i < brojKartona; ++i) kartoni[i] = drugi.kartoni[i];

        brojPacijenata = drugi.brojPacijenata;
        kapacitetPacijenata = drugi.kapacitetPacijenata;
        pacijenti = (kapacitetPacijenata > 0) ? new ZapisPacijentaIzabraniLjekar[kapacitetPacijenata] : nullptr;
        for (int i = 0; i < brojPacijenata; ++i) pacijenti[i] = drugi.pacijenti[i];
    }

    void ucitajUputnice() {
        zaglavljeUputnice = "id,pacijent_id,specijalnost,hitnost,datum_vazenja_do,iskoristena,vazeca,broj_kontrola,status";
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
            int kont = (n >= 8) ? sigurnoStoi(kol[7], 0) : 0;
            std::string stUp = (n >= 9 && !kol[8].empty()) ? kol[8] : (vaz == 0 ? "ZATVORENA" : "OTVORENA");
            osigurajKapacitetUputnice();
            uputnice[brojUputnica++] = ZapisUputniceKontrola(kol[0], kol[1], kol[2], kol[3], vaziDo, isk, vaz, kont, stUp);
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
            osigurajKapacitetTermini();
            termini[brojTermina++] = ZapisTerminaKontrola(
                kol[0], kol[1], kol[2], kol[3], kol[4], kol[5], kol[6], kol[7], kol[8],
                (n >= 10) ? kol[9] : "", (n >= 11) ? kol[10] : ""
            );
        }
    }

    void ucitajKartone() {
        zaglavljeKartoni = "id,pacijent_id,ljekar_id,termin_id,uputnica_id,datum_vrijeme,nalaz,dijagnoza,terapija,zakljucano";
        std::ifstream f(putanje.kartonZapisiCsv().c_str());
        if (!f.is_open()) return;
        std::string linija;
        bool prvi = true;
        while (std::getline(f, linija)) {
            linija = trim(linija);
            if (linija.empty()) continue;
            if (prvi) { zaglavljeKartoni = linija; prvi = false; continue; }
            std::string kol[14];
            int n = podijeliCsv(linija, kol, 14);
            if (n < 8) continue;
            osigurajKapacitetKartoni();
            kartoni[brojKartona++] = ZapisKartonaKontrola(
                kol[0], kol[1], kol[2], kol[3], kol[4], kol[5], kol[6], kol[7],
                (n >= 9) ? kol[8] : "", (n >= 10) ? kol[9] : "1"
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
            std::string kol[12];
            int n = podijeliCsv(linija, kol, 12);
            if (n < 2) continue;
            std::string idLjek = (n >= 5 && !kol[4].empty()) ? kol[4] : kol[n - 1];
            osigurajKapacitetPacijenti();
            pacijenti[brojPacijenata++] = ZapisPacijentaIzabraniLjekar(kol[0], idLjek);
        }
    }

    bool sacuvajUputnice() const {
        std::ofstream f(putanje.uputniceCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeUputnice << "\n";
        for (int i = 0; i < brojUputnica; ++i) {
            f << csvEscape(uputnice[i].getId()) << ","
              << csvEscape(uputnice[i].getPacijentId()) << ","
              << csvEscape(uputnice[i].getSpecijalnost()) << ","
              << csvEscape(uputnice[i].getHitnost()) << ","
              << csvEscape(uputnice[i].getDatumVazenjaDo()) << ","
              << uputnice[i].getIskoristena() << ","
              << uputnice[i].getStatusVazeca() << ","
              << uputnice[i].getBrojKontrolnihPregleda() << ","
              << csvEscape(uputnice[i].getStatusUputnice()) << "\n";
        }
        return true;
    }

    bool sacuvajTermine() const {
        std::ofstream f(putanje.terminiCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeTermini << "\n";
        for (int i = 0; i < brojTermina; ++i) {
            f << csvEscape(termini[i].getId()) << ","
              << csvEscape(termini[i].getLjekarId()) << ","
              << csvEscape(termini[i].getAmbulantId()) << ","
              << csvEscape(termini[i].getPacijentId()) << ","
              << csvEscape(termini[i].getUputnicaId()) << ","
              << csvEscape(termini[i].getDatumVrijeme()) << ","
              << csvEscape(termini[i].getTrajanjeMin()) << ","
              << csvEscape(termini[i].getTipTermina()) << ","
              << csvEscape(termini[i].getStatus()) << ","
              << csvEscape(termini[i].getZakazao()) << ","
              << csvEscape(termini[i].getNapomena()) << "\n";
        }
        return true;
    }

    bool sacuvajKartone() const {
        std::ofstream f(putanje.kartonZapisiCsv().c_str());
        if (!f.is_open()) return false;
        f << zaglavljeKartoni << "\n";
        for (int i = 0; i < brojKartona; ++i) {
            f << csvEscape(kartoni[i].getId()) << ","
              << csvEscape(kartoni[i].getPacijentId()) << ","
              << csvEscape(kartoni[i].getLjekarId()) << ","
              << csvEscape(kartoni[i].getTerminId()) << ","
              << csvEscape(kartoni[i].getUputnicaId()) << ","
              << csvEscape(kartoni[i].getDatumVrijeme()) << ","
              << csvEscape(kartoni[i].getNalaz()) << ","
              << csvEscape(kartoni[i].getDijagnoza()) << ","
              << csvEscape(kartoni[i].getTerapija()) << ","
              << csvEscape(kartoni[i].getZakljucano()) << "\n";
        }
        return true;
    }

    void evidentirajPristup(const std::string& korisnik, const std::string& datumVrijeme, const std::string& kartonId, const std::string& akcija) const {
        std::ofstream f(putanje.dnevnikPristupaTxt().c_str(), std::ios::app);
        if (!f.is_open()) return;
        f << datumVrijeme << " | korisnik=" << korisnik << " | karton=" << kartonId << " | " << akcija << "\n";
    }

    int pronadjiUputnicu(const std::string& idUputnice) const {
        for (int i = 0; i < brojUputnica; ++i) {
            if (uputnice[i].getId() == idUputnice) return i;
        }
        return -1;
    }

    std::string pronadjiIzabranogLjekara(const std::string& pacijentId) const {
        for (int i = 0; i < brojPacijenata; ++i) {
            if (pacijenti[i].getPacijentId() == pacijentId) return pacijenti[i].getIzabraniLjekarId();
        }
        return "";
    }

    std::string generisiJedinstveniKartonId(const std::string& prefiks) const {
        int maxBroj = brojKartona;
        for (int i = 0; i < brojKartona; ++i) {
            const std::string& idK = kartoni[i].getId();
            size_t pos = idK.find_last_of('_');
            if (pos != std::string::npos) {
                int v = sigurnoStoi(idK.substr(pos + 1), 0);
                if (v > maxBroj) maxBroj = v;
            }
        }
        return prefiks + "_" + std::to_string(maxBroj + 1);
    }

public:
    explicit KontrolniPreglediIUputnica(const std::string& korijenBaze = "baza_dom_zdravlja-v2")
        : putanje(korijenBaze),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          termini(nullptr), brojTermina(0), kapacitetTermina(0),
          kartoni(nullptr), brojKartona(0), kapacitetKartona(0),
          pacijenti(nullptr), brojPacijenata(0), kapacitetPacijenata(0) {}

    KontrolniPreglediIUputnica(const KontrolniPreglediIUputnica& drugi)
        : putanje(drugi.putanje),
          uputnice(nullptr), brojUputnica(0), kapacitetUputnica(0),
          termini(nullptr), brojTermina(0), kapacitetTermina(0),
          kartoni(nullptr), brojKartona(0), kapacitetKartona(0),
          pacijenti(nullptr), brojPacijenata(0), kapacitetPacijenata(0) {
        kopirajIz(drugi);
    }

    KontrolniPreglediIUputnica& operator=(const KontrolniPreglediIUputnica& drugi) {
        if (this != &drugi) { oslobodi(); kopirajIz(drugi); }
        return *this;
    }

    ~KontrolniPreglediIUputnica() { oslobodi(); }

    void ucitajIzBaze() {
        oslobodi();
        ucitajUputnice();
        ucitajTermine();
        ucitajKartone();
        ucitajPacijente();
    }

    int getBrojUputnica() const { return brojUputnica; }
    int getBrojTermina() const { return brojTermina; }
    int getBrojKartona() const { return brojKartona; }

    const ZapisUputniceKontrola* getUputnica(int idx) const {
        if (idx < 0 || idx >= brojUputnica) return nullptr;
        return &uputnice[idx];
    }

    RezultatKontrolnogPregleda obradiSpecijalistickiPregled(
        const std::string& ulogaKorisnika, const std::string& idSpecijaliste,
        const std::string& idUputnice, const std::string& datumVrijeme,
        const std::string& nalaz, const std::string& misljenje,
        const std::string& dijagnoza, const std::string& terapija,
        bool zakaziKontrolniPregled, const std::string& noviTerminId,
        const std::string& noviTerminDatum, const std::string& ambulantId,
        const std::string& trajanjeMin, bool zavrsiObradu
    ) {
        if (!jeSpecijalista(ulogaKorisnika)) {
            evidentirajPristup(idSpecijaliste, datumVrijeme, idUputnice, "ODBIJEN_PRISTUP_NIJE_SPECIJALISTA");
            return RezultatKontrolnogPregleda(false, false, false, "", "Pristup odbijen: akcija je dozvoljena samo ljekaru specijalisti.");
        }

        int idxU = pronadjiUputnicu(idUputnice);
        if (idxU == -1) return RezultatKontrolnogPregleda(false, false, false, "", "Uputnica ne postoji.");

        if (uputnice[idxU].getStatusVazeca() == 0 || uputnice[idxU].getStatusUputnice() == "ZATVORENA") {
            return RezultatKontrolnogPregleda(false, false, true, "", "Uputnica je vec zatvorena i ne moze se koristiti.");
        }

        if (trim(nalaz).empty() && trim(misljenje).empty()) {
            return RezultatKontrolnogPregleda(false, false, false, "", "Upozorenje: obavezan je unos nalaza i misljenja.");
        }

        if (zakaziKontrolniPregled && (trim(noviTerminId).empty() || trim(noviTerminDatum).empty())) {
            return RezultatKontrolnogPregleda(false, false, false, "", "Greska: za kontrolni pregled su obavezni ID i datum termina.");
        }

        std::string objedinjeniNalaz = nalaz;
        if (!misljenje.empty()) {
            if (!objedinjeniNalaz.empty()) objedinjeniNalaz += " | ";
            objedinjeniNalaz += "Misljenje: " + misljenje;
        }

        std::string noviKartonId = generisiJedinstveniKartonId("KART");
        osigurajKapacitetKartoni();
        kartoni[brojKartona++] = ZapisKartonaKontrola(
            noviKartonId, uputnice[idxU].getPacijentId(), idSpecijaliste, "",
            uputnice[idxU].getId(), datumVrijeme, objedinjeniNalaz, dijagnoza, terapija, "1"
        );
        evidentirajPristup(idSpecijaliste, datumVrijeme, noviKartonId, "UNOS_NALAZA_SPECIJALISTA");

        bool blokirano = false;
        if (zakaziKontrolniPregled) {
            if (!uputnice[idxU].mozeZakazatiKontrolu(MAKSIMUM_KONTROLA)) {
                blokirano = true;
                if (!zavrsiObradu) {
                    if (!sacuvajKartone()) return RezultatKontrolnogPregleda(false, true, false, "", "Greska pri cuvanju kartona.");
                    return RezultatKontrolnogPregleda(false, true, false, "", "Blokada nove kontrole: dostignut maksimum od 2 kontrolna pregleda po uputnici.");
                }
            } else {
                uputnice[idxU].evidentirajKontrolu();
                osigurajKapacitetTermini();
                termini[brojTermina++] = ZapisTerminaKontrola(
                    noviTerminId, idSpecijaliste, ambulantId, uputnice[idxU].getPacijentId(),
                    uputnice[idxU].getId(), noviTerminDatum, trajanjeMin, "KONTROLNI", "ZAKAZAN",
                    "SPECIJALISTA", "Kontrolni pregled na istu uputnicu"
                );
            }
        }

        std::string izabraniLjekar = pronadjiIzabranogLjekara(uputnice[idxU].getPacijentId());
        bool zatvoreno = false;

        if (zavrsiObradu) {
            uputnice[idxU].zatvoriUputnicu();
            zatvoreno = true;
            std::string dostId = generisiJedinstveniKartonId("DOST");
            osigurajKapacitetKartoni();
            kartoni[brojKartona++] = ZapisKartonaKontrola(
                dostId, uputnice[idxU].getPacijentId(),
                izabraniLjekar.empty() ? idSpecijaliste : izabraniLjekar, "",
                uputnice[idxU].getId(), datumVrijeme,
                "Automatski dostavljen nalaz specijaliste (" + idSpecijaliste + "): " + objedinjeniNalaz,
                dijagnoza, terapija, "1"
            );
            evidentirajPristup(idSpecijaliste, datumVrijeme, dostId, "DOSTAVA_NALAZA_IZABRANOM_LJEKARU_I_ZATVARANJE");
        }

        if (!sacuvajKartone() || !sacuvajUputnice() || !sacuvajTermine()) {
            return RezultatKontrolnogPregleda(false, blokirano, zatvoreno, izabraniLjekar, "Greska pri cuvanju izmjena u bazi.");
        }

        std::string poruka = "Nalaz i misljenje su sacuvani.";
        if (blokirano) poruka += " Blokada nove kontrole (max 2).";
        if (zatvoreno) poruka += " Nalaz je automatski dostavljen izabranom ljekaru i uputnica je zatvorena.";
        return RezultatKontrolnogPregleda(true, blokirano, zatvoreno, izabraniLjekar, poruka);
    }
};

#endif


