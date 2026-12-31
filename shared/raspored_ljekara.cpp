#include "raspored_ljekara.h"
#include <fstream>

RasporedLjekaraZapis::RasporedLjekaraZapis()
    : id(0), ljekarId(""), ambulantaId(""), danUSedmici(1),
      smjenaOd(""), smjenaDo(""), trajanjeTerminaMin(15), aktivan(1) {}

RasporedLjekaraZapis::RasporedLjekaraZapis(
    int idRasporeda,
    const std::string& idLjekara,
    const std::string& idAmbulante,
    int dan,
    const std::string& vrijemeOd,
    const std::string& vrijemeDo,
    int trajanjeMin,
    int akt
)
    : id(idRasporeda),
      ljekarId(idLjekara),
      ambulantaId(idAmbulante),
      danUSedmici(dan),
      smjenaOd(vrijemeOd),
      smjenaDo(vrijemeDo),
      trajanjeTerminaMin(trajanjeMin),
      aktivan(akt) {}

int RasporedLjekaraZapis::getId() const { return id; }
const std::string& RasporedLjekaraZapis::getLjekarId() const { return ljekarId; }
const std::string& RasporedLjekaraZapis::getAmbulantaId() const { return ambulantaId; }
int RasporedLjekaraZapis::getDanUSedmici() const { return danUSedmici; }
const std::string& RasporedLjekaraZapis::getSmjenaOd() const { return smjenaOd; }
const std::string& RasporedLjekaraZapis::getSmjenaDo() const { return smjenaDo; }
int RasporedLjekaraZapis::getTrajanjeTerminaMin() const { return trajanjeTerminaMin; }
int RasporedLjekaraZapis::getAktivan() const { return aktivan; }

void RasporedLjekaraZapis::setAmbulantaId(const std::string& v) { ambulantaId = v; }
void RasporedLjekaraZapis::setDanUSedmici(int v) { danUSedmici = v; }
void RasporedLjekaraZapis::setSmjenaOd(const std::string& v) { smjenaOd = v; }
void RasporedLjekaraZapis::setSmjenaDo(const std::string& v) { smjenaDo = v; }
void RasporedLjekaraZapis::setTrajanjeTerminaMin(int v) { trajanjeTerminaMin = v; }
void RasporedLjekaraZapis::deaktiviraj() { aktivan = 0; }
void RasporedLjekaraZapis::aktiviraj() { aktivan = 1; }

std::string MenadzerRasporeda::trim(const std::string& s) {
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

char MenadzerRasporeda::detektujSeparator(const std::string& linija) {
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

int MenadzerRasporeda::podijeliCsv(const std::string& linija, std::string* kolone, int maxKolona) {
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

std::string MenadzerRasporeda::escapeCsv(const std::string& polje) {
    bool trebaNavodnike = false;
    for (size_t i = 0; i < polje.size(); ++i) {
        char c = polje[i];
        if (c == ',' || c == ';' || c == '"' || c == '\n' || c == '\r') {
            trebaNavodnike = true;
            break;
        }
    }
    if (!trebaNavodnike) return polje;

    std::string out = "\"";
    for (size_t i = 0; i < polje.size(); ++i) {
        if (polje[i] == '"') out += "\"\"";
        else out += polje[i];
    }
    out += "\"";
    return out;
}

int MenadzerRasporeda::sigurnoStoi(const std::string& s, int podrazumijevano) {
    std::string t = trim(s);
    if (t.empty()) return podrazumijevano;
    int val = 0;
    for (size_t i = 0; i < t.size(); ++i) {
        if (t[i] < '0' || t[i] > '9') return podrazumijevano;
        val = val * 10 + (t[i] - '0');
    }
    return val;
}

bool MenadzerRasporeda::parsirajVrijemeUMinute(const std::string& hhmm, int& minuti) {
    std::string t = trim(hhmm);
    size_t dvotacka = t.find(':');
    if (dvotacka == std::string::npos) return false;

    std::string sSat = t.substr(0, dvotacka);
    std::string sMin = t.substr(dvotacka + 1);
    if (sSat.empty() || sMin.size() != 2) return false;

    int sat = sigurnoStoi(sSat, -1);
    int min = sigurnoStoi(sMin, -1);
    if (sat < 0 || sat > 23 || min < 0 || min > 59) return false;

    minuti = sat * 60 + min;
    return true;
}

std::string MenadzerRasporeda::formatirajMinuteUU(int minuti) {
    int sat = minuti / 60;
    int min = minuti % 60;
    std::string sSat = (sat < 10 ? "0" : "") + std::to_string(sat);
    std::string sMin = (min < 10 ? "0" : "") + std::to_string(min);
    return sSat + ":" + sMin;
}

bool MenadzerRasporeda::preklapajuSeIntervali(int p1, int k1, int p2, int k2) {
    return (p1 < k2) && (p2 < k1);
}

void MenadzerRasporeda::oslobodi() {
    delete[] zapisi;
    zapisi = nullptr;
    brojZapisa = 0;
    kapacitet = 0;
}

void MenadzerRasporeda::osigurajKapacitet() {
    if (brojZapisa < kapacitet) return;
    int nk = (kapacitet == 0) ? 16 : kapacitet * 2;
    RasporedLjekaraZapis* nov = new RasporedLjekaraZapis[nk];
    for (int i = 0; i < brojZapisa; ++i) {
        nov[i] = zapisi[i];
    }
    delete[] zapisi;
    zapisi = nov;
    kapacitet = nk;
}

void MenadzerRasporeda::kopirajIz(const MenadzerRasporeda& drugi) {
    putanjaRasporediCsv = drugi.putanjaRasporediCsv;
    putanjaLjekariCsv = drugi.putanjaLjekariCsv;
    putanjaAmbulanteCsv = drugi.putanjaAmbulanteCsv;
    zaglavljeRasporedi = drugi.zaglavljeRasporedi;

    brojZapisa = drugi.brojZapisa;
    kapacitet = drugi.kapacitet;
    zapisi = (kapacitet > 0) ? new RasporedLjekaraZapis[kapacitet] : nullptr;
    for (int i = 0; i < brojZapisa; ++i) {
        zapisi[i] = drugi.zapisi[i];
    }
}

bool MenadzerRasporeda::postojiAktivanEntitet(
    const std::string& putanjaCsv,
    int kolonaId,
    int kolonaAktivan,
    const std::string& trazeniId
) const {
    std::ifstream f(putanjaCsv.c_str());
    if (!f.is_open()) return false;

    std::string linija;
    bool prvi = true;
    std::string trazeni = trim(trazeniId);

    while (std::getline(f, linija)) {
        linija = trim(linija);
        if (linija.empty()) continue;
        if (prvi) { prvi = false; continue; }

        std::string kol[10];
        int n = podijeliCsv(linija, kol, 10);
        if (kolonaId >= n) continue;

        if (trim(kol[kolonaId]) == trazeni) {
            if (kolonaAktivan < 0 || kolonaAktivan >= n) return true;
            return sigurnoStoi(kol[kolonaAktivan], 0) == 1;
        }
    }
    return false;
}

int MenadzerRasporeda::pronadjiIndeksPoId(int idRasporeda) const {
    for (int i = 0; i < brojZapisa; ++i) {
        if (zapisi[i].getId() == idRasporeda) return i;
    }
    return -1;
}

int MenadzerRasporeda::generisiNoviId() const {
    int maxId = 0;
    for (int i = 0; i < brojZapisa; ++i) {
        if (zapisi[i].getId() > maxId) maxId = zapisi[i].getId();
    }
    return maxId + 1;
}

bool MenadzerRasporeda::sacuvajRasporede() const {
    std::ofstream f(putanjaRasporediCsv.c_str());
    if (!f.is_open()) return false;

    f << zaglavljeRasporedi << "\n";
    for (int i = 0; i < brojZapisa; ++i) {
        f << zapisi[i].getId() << ","
          << escapeCsv(zapisi[i].getLjekarId()) << ","
          << escapeCsv(zapisi[i].getAmbulantaId()) << ","
          << zapisi[i].getDanUSedmici() << ","
          << escapeCsv(zapisi[i].getSmjenaOd()) << ","
          << escapeCsv(zapisi[i].getSmjenaDo()) << ","
          << zapisi[i].getTrajanjeTerminaMin() << ","
          << zapisi[i].getAktivan() << "\n";
    }
    return true;
}

MenadzerRasporeda::MenadzerRasporeda(const std::string& korijen)
    : putanjaRasporediCsv(korijen + "/podaci_csv/rasporedi_ljekara.csv"),
      putanjaLjekariCsv(korijen + "/podaci_csv/ljekari.csv"),
      putanjaAmbulanteCsv(korijen + "/podaci_csv/ambulante.csv"),
      zaglavljeRasporedi("id,ljekar_id,ambulanta_id,dan_u_sedmici,smjena_od,smjena_do,trajanje_termina_min,aktivan"),
      zapisi(nullptr),
      brojZapisa(0),
      kapacitet(0) {}

MenadzerRasporeda::MenadzerRasporeda(const MenadzerRasporeda& drugi)
    : zapisi(nullptr), brojZapisa(0), kapacitet(0) {
    kopirajIz(drugi);
}

MenadzerRasporeda& MenadzerRasporeda::operator=(const MenadzerRasporeda& drugi) {
    if (this != &drugi) {
        oslobodi();
        kopirajIz(drugi);
    }
    return *this;
}

MenadzerRasporeda::~MenadzerRasporeda() {
    oslobodi();
}

bool MenadzerRasporeda::ucitajRasporede() {
    oslobodi();
    std::ifstream f(putanjaRasporediCsv.c_str());
    if (!f.is_open()) return false;

    std::string linija;
    bool prvi = true;
    while (std::getline(f, linija)) {
        linija = trim(linija);
        if (linija.empty()) continue;
        if (prvi) {
            zaglavljeRasporedi = linija;
            prvi = false;
            continue;
        }
        std::string kol[10];
        int n = podijeliCsv(linija, kol, 10);
        if (n < 8) continue;

        int id = sigurnoStoi(kol[0], 0);
        int dan = sigurnoStoi(kol[3], 1);
        int trajanje = sigurnoStoi(kol[6], 15);
        int akt = sigurnoStoi(kol[7], 1);

        osigurajKapacitet();
        zapisi[brojZapisa++] = RasporedLjekaraZapis(
            id, kol[1], kol[2], dan, kol[4], kol[5], trajanje, akt
        );
    }
    return true;
}

bool MenadzerRasporeda::imaPreklapanje(
    const std::string& ljekarId,
    const std::string& ambulantaId,
    int danUSedmici,
    const std::string& smjenaOd,
    const std::string& smjenaDo,
    int ignorisiId,
    std::string* razlog
) const {
    int pNov = 0, kNov = 0;
    if (!parsirajVrijemeUMinute(smjenaOd, pNov) || !parsirajVrijemeUMinute(smjenaDo, kNov)) {
        if (razlog) *razlog = "Neispravan format vremena (ocekivano HH:MM).";
        return true;
    }

    std::string lNov = trim(ljekarId);
    std::string aNov = trim(ambulantaId);

    for (int i = 0; i < brojZapisa; ++i) {
        if (zapisi[i].getAktivan() == 0) continue;
        if (ignorisiId != -1 && zapisi[i].getId() == ignorisiId) continue;
        if (zapisi[i].getDanUSedmici() != danUSedmici) continue;

        int pStari = 0, kStari = 0;
        if (!parsirajVrijemeUMinute(zapisi[i].getSmjenaOd(), pStari) ||
            !parsirajVrijemeUMinute(zapisi[i].getSmjenaDo(), kStari)) {
            continue;
        }

        if (preklapajuSeIntervali(pNov, kNov, pStari, kStari)) {
            if (trim(zapisi[i].getLjekarId()) == lNov) {
                if (razlog) *razlog = "Preklapanje smjena za odabranog ljekara.";
                return true;
            }
            if (trim(zapisi[i].getAmbulantaId()) == aNov) {
                if (razlog) *razlog = "Ambulanta je vec zauzeta u odabranom terminu.";
                return true;
            }
        }
    }
    return false;
}

RezultatRasporeda MenadzerRasporeda::dodajRaspored(
    const std::string& ulogaKorisnika,
    const std::string& ljekarId,
    const std::string& ambulantaId,
    int danUSedmici,
    const std::string& smjenaOd,
    const std::string& smjenaDo,
    int trajanjeTerminaMin
) {
    if (ulogaKorisnika != "Administrator" && ulogaKorisnika != "Medicinska sestra") {
        return RezultatRasporeda(false, "Nemate ovlastenje za definisanje rasporeda.");
    }
    if (!postojiAktivanEntitet(putanjaLjekariCsv, 0, 2, ljekarId)) {
        return RezultatRasporeda(false, "Ljekar ne postoji ili nije aktivan.");
    }
    if (!postojiAktivanEntitet(putanjaAmbulanteCsv, 0, 3, ambulantaId)) {
        return RezultatRasporeda(false, "Ambulanta ne postoji ili nije aktivna.");
    }
    if (danUSedmici < 1 || danUSedmici > 7) {
        return RezultatRasporeda(false, "Dan u sedmici mora biti izmedju 1 i 7.");
    }

    int pMin = 0, kMin = 0;
    if (!parsirajVrijemeUMinute(smjenaOd, pMin) || !parsirajVrijemeUMinute(smjenaDo, kMin) || pMin >= kMin) {
        return RezultatRasporeda(false, "Neispravno radno vrijeme.");
    }
    if (trajanjeTerminaMin <= 0 || (kMin - pMin) % trajanjeTerminaMin != 0) {
        return RezultatRasporeda(false, "Neispravno trajanje termina u odnosu na smjenu.");
    }

    std::string razlog;
    if (imaPreklapanje(ljekarId, ambulantaId, danUSedmici, smjenaOd, smjenaDo, -1, &razlog)) {
        return RezultatRasporeda(false, "Upozorenje: " + razlog);
    }

    int noviId = generisiNoviId();
    osigurajKapacitet();
    zapisi[brojZapisa++] = RasporedLjekaraZapis(
        noviId, trim(ljekarId), trim(ambulantaId), danUSedmici,
        formatirajMinuteUU(pMin), formatirajMinuteUU(kMin), trajanjeTerminaMin, 1
    );

    if (!sacuvajRasporede()) {
        brojZapisa--;
        return RezultatRasporeda(false, "Greska pri cuvanju rasporeda u CSV.");
    }
    return RezultatRasporeda(true, "Raspored ljekara je sacuvan (ID: " + std::to_string(noviId) + ").");
}

RezultatRasporeda MenadzerRasporeda::izmijeniRaspored(
    const std::string& ulogaKorisnika,
    int idRasporeda,
    const std::string& ambulantaId,
    int danUSedmici,
    const std::string& smjenaOd,
    const std::string& smjenaDo,
    int trajanjeTerminaMin
) {
    if (ulogaKorisnika != "Administrator" && ulogaKorisnika != "Medicinska sestra") {
        return RezultatRasporeda(false, "Nemate ovlastenje za izmjenu rasporeda.");
    }
    int idx = pronadjiIndeksPoId(idRasporeda);
    if (idx == -1) {
        return RezultatRasporeda(false, "Raspored nije pronadjen.");
    }
    if (!postojiAktivanEntitet(putanjaAmbulanteCsv, 0, 3, ambulantaId)) {
        return RezultatRasporeda(false, "Ambulanta ne postoji ili nije aktivna.");
    }
    if (danUSedmici < 1 || danUSedmici > 7) {
        return RezultatRasporeda(false, "Dan u sedmici mora biti izmedju 1 i 7.");
    }

    int pMin = 0, kMin = 0;
    if (!parsirajVrijemeUMinute(smjenaOd, pMin) || !parsirajVrijemeUMinute(smjenaDo, kMin) || pMin >= kMin) {
        return RezultatRasporeda(false, "Neispravno radno vrijeme.");
    }
    if (trajanjeTerminaMin <= 0 || (kMin - pMin) % trajanjeTerminaMin != 0) {
        return RezultatRasporeda(false, "Neispravno trajanje termina u odnosu na smjenu.");
    }

    std::string razlog;
    if (imaPreklapanje(zapisi[idx].getLjekarId(), ambulantaId, danUSedmici, smjenaOd, smjenaDo, idRasporeda, &razlog)) {
        return RezultatRasporeda(false, "Upozorenje: " + razlog);
    }

    RasporedLjekaraZapis stari = zapisi[idx];
    zapisi[idx].setAmbulantaId(trim(ambulantaId));
    zapisi[idx].setDanUSedmici(danUSedmici);
    zapisi[idx].setSmjenaOd(formatirajMinuteUU(pMin));
    zapisi[idx].setSmjenaDo(formatirajMinuteUU(kMin));
    zapisi[idx].setTrajanjeTerminaMin(trajanjeTerminaMin);

    if (!sacuvajRasporede()) {
        zapisi[idx] = stari;
        return RezultatRasporeda(false, "Greska pri cuvanju izmjena rasporeda.");
    }
    return RezultatRasporeda(true, "Raspored je azuriran.");
}

RezultatRasporeda MenadzerRasporeda::deaktivirajRaspored(
    const std::string& ulogaKorisnika,
    int idRasporeda
) {
    if (ulogaKorisnika != "Administrator" && ulogaKorisnika != "Medicinska sestra") {
        return RezultatRasporeda(false, "Nemate ovlastenje za deaktivaciju rasporeda.");
    }
    int idx = pronadjiIndeksPoId(idRasporeda);
    if (idx == -1) {
        return RezultatRasporeda(false, "Raspored nije pronadjen.");
    }

    zapisi[idx].deaktiviraj();
    if (!sacuvajRasporede()) {
        zapisi[idx].aktiviraj();
        return RezultatRasporeda(false, "Greska pri cuvanju deaktivacije.");
    }
    return RezultatRasporeda(true, "Raspored je deaktiviran.");
}

int MenadzerRasporeda::getBrojZapisa() const { return brojZapisa; }

const RasporedLjekaraZapis* MenadzerRasporeda::getZapis(int indeks) const {
    if (indeks < 0 || indeks >= brojZapisa) return nullptr;
    return &zapisi[indeks];
}