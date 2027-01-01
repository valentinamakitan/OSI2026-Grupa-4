#include "evidencija_blokada.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <sstream>

namespace {
std::string trenutniDatumVrijeme() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
#if defined(_WIN32)
    localtime_s(&tmBuf, &now);
#else
    localtime_r(&now, &tmBuf);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", &tmBuf);
    return std::string(buf);
}

bool upisiFajlAtomarno(const std::string& ciljniFajl, const std::string& sadrzaj) {
    const std::string tmpFajl = ciljniFajl + ".tmp";
    {
        std::ofstream out(tmpFajl, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) {
            return false;
        }
        out.write(sadrzaj.data(), static_cast<std::streamsize>(sadrzaj.size()));
        out.flush();
        if (!out.good()) {
            return false;
        }
    }

    std::ifstream backupIn(ciljniFajl, std::ios::binary);
    std::string backupSadrzaj;
    const bool postojao = backupIn.good();
    if (postojao) {
        std::ostringstream ss;
        ss << backupIn.rdbuf();
        backupSadrzaj = ss.str();
        backupIn.close();
    }

    std::remove(ciljniFajl.c_str());
    if (std::rename(tmpFajl.c_str(), ciljniFajl.c_str()) != 0) {
        std::ofstream directOut(ciljniFajl, std::ios::binary | std::ios::trunc);
        if (directOut.is_open()) {
            directOut.write(sadrzaj.data(), static_cast<std::streamsize>(sadrzaj.size()));
            directOut.flush();
            std::remove(tmpFajl.c_str());
            if (directOut.good()) {
                return true;
            }
        }
        if (postojao) {
            std::ofstream restoreOut(ciljniFajl, std::ios::binary | std::ios::trunc);
            restoreOut.write(backupSadrzaj.data(), static_cast<std::streamsize>(backupSadrzaj.size()));
        }
        std::remove(tmpFajl.c_str());
        return false;
    }
    return true;
}
} // namespace

MenadzerEvidencijeBlokada::MenadzerEvidencijeBlokada(std::string dataDir,
                                                     std::string configPath)
    : dataDir_(std::move(dataDir)), configPath_(std::move(configPath)) {}

std::string MenadzerEvidencijeBlokada::trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string MenadzerEvidencijeBlokada::toLower(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

char MenadzerEvidencijeBlokada::detektujSeparator(const std::string& linija) {
    int semi = 0;
    int comma = 0;
    bool uNavodnicima = false;
    for (char c : linija) {
        if (c == '"') {
            uNavodnicima = !uNavodnicima;
        } else if (!uNavodnicima) {
            if (c == ';') ++semi;
            else if (c == ',') ++comma;
        }
    }
    return (semi >= comma) ? ';' : ',';
}

std::vector<std::string> MenadzerEvidencijeBlokada::podijeliCsv(const std::string& linija, char sep) {
    std::vector<std::string> kolone;
    std::string trenutno;
    bool uNavodnicima = false;

    for (size_t i = 0; i < linija.size(); ++i) {
        char c = linija[i];
        if (c == '"') {
            if (uNavodnicima && i + 1 < linija.size() && linija[i + 1] == '"') {
                trenutno.push_back('"');
                ++i;
            } else {
                uNavodnicima = !uNavodnicima;
            }
        } else if (c == sep && !uNavodnicima) {
            kolone.push_back(trim(trenutno));
            trenutno.clear();
        } else {
            trenutno.push_back(c);
        }
    }
    kolone.push_back(trim(trenutno));
    return kolone;
}

std::string MenadzerEvidencijeBlokada::escapeCsv(const std::string& polje, char sep) {
    bool trebaNavodnike = false;
    for (char c : polje) {
        if (c == sep || c == '"' || c == '\n' || c == '\r') {
            trebaNavodnike = true;
            break;
        }
    }
    if (!trebaNavodnike) {
        return polje;
    }
    std::string out = "\"";
    for (char c : polje) {
        if (c == '"') out += "\"\"";
        else out.push_back(c);
    }
    out += "\"";
    return out;
}

bool MenadzerEvidencijeBlokada::dozvoljenaUlogaZaEvidenciju(const std::string& uloga) {
    const std::string u = toLower(trim(uloga));
    return u == "medicinska_sestra" || u == "medicinska sestra" ||
           u == "ljekar" || u == "ljekar_porodicne_medicine" ||
           u == "ljekar_specijalista" || u == "administrator";
}

bool MenadzerEvidencijeBlokada::dozvoljenaUlogaZaDeblokadu(const std::string& uloga) {
    const std::string u = toLower(trim(uloga));
    return u == "administrator" || u == "medicinska_sestra" || u == "medicinska sestra";
}

bool MenadzerEvidencijeBlokada::ucitajKonfiguraciju(std::string& greska) {
    std::ifstream in(configPath_);
    if (!in.is_open()) {
        greska = "Konfiguracioni fajl nije pronadjen, koristi se podrazumijevani prag n=3.";
        return false;
    }

    std::string linija;
    while (std::getline(in, linija)) {
        std::string cista = trim(linija);
        if (cista.empty() || cista[0] == '#') continue;

        auto eq = cista.find('=');
        if (eq == std::string::npos) continue;

        std::string kljuc = toLower(trim(cista.substr(0, eq)));
        std::string vrijednost = trim(cista.substr(eq + 1));

        try {
            int val = std::stoi(vrijednost);
            if (kljuc == "prag_propustenih_termina" && val >= 0) {
                config_.pragPropustenihTermina = val;
            } else if (kljuc == "rok_hitna_uputnica_dani" && val > 0) {
                config_.rokHitnaUputnicaDani = val;
            }
        } catch (...) {
            // Ignorisi neispravan red, zadrzi postojecu vrijednost
        }
    }
    return true;
}

bool MenadzerEvidencijeBlokada::ucitajPodatke(std::string& greska) {
    std::string cfgGreska;
    ucitajKonfiguraciju(cfgGreska);

    evidencija_.clear();
    blokade_.clear();

    const std::string evidFajl = dataDir_ + "/propusteni_termini.csv";
    std::ifstream inEvid(evidFajl);
    if (inEvid.is_open()) {
        std::string linija;
        bool prviRed = true;
        char sep = ';';
        while (std::getline(inEvid, linija)) {
            std::string cista = trim(linija);
            if (cista.empty()) continue;
            if (prviRed) {
                prviRed = false;
                sep = detektujSeparator(cista);
                if (toLower(cista).rfind("id;", 0) == 0 || toLower(cista).rfind("id,", 0) == 0) {
                    continue;
                }
            }
            auto k = podijeliCsv(cista, sep);
            if (k.size() >= 8) {
                PropusteniTerminZapis z{k[0], k[1], k[2], k[3], k[4], k[5], k[6], k[7]};
                evidencija_.push_back(z);
            }
        }
    }

    const std::string blokFajl = dataDir_ + "/blokade_pacijenata.csv";
    std::ifstream inBlok(blokFajl);
    if (inBlok.is_open()) {
        std::string linija;
        bool prviRed = true;
        char sep = ';';
        while (std::getline(inBlok, linija)) {
            std::string cista = trim(linija);
            if (cista.empty()) continue;
            if (prviRed) {
                prviRed = false;
                sep = detektujSeparator(cista);
                if (toLower(cista).rfind("pacijent_jmbg", 0) == 0) {
                    continue;
                }
            }
            auto k = podijeliCsv(cista, sep);
            if (k.size() >= 6) {
                BlokadaPacijentaZapis b;
                b.pacijentJmbg = k[0];
                try { b.brojPropustenih = std::stoi(k[1]); } catch (...) { b.brojPropustenih = 0; }
                try { b.pragN = std::stoi(k[2]); } catch (...) { b.pragN = config_.pragPropustenihTermina; }
                b.blokiranoOnline = (toLower(k[3]) == "1" || toLower(k[3]) == "true" || toLower(k[3]) == "da");
                b.datumBlokade = k[4];
                b.poruka = k[5];
                blokade_.push_back(b);
            }
        }
    }

    greska.clear();
    return true;
}

std::string MenadzerEvidencijeBlokada::generisiSljedeciId() const {
    int maxNum = 0;
    for (const auto& z : evidencija_) {
        if (z.id.rfind("PT-", 0) == 0) {
            try {
                int n = std::stoi(z.id.substr(3));
                if (n > maxNum) maxNum = n;
            } catch (...) {
            }
        }
    }
    std::ostringstream oss;
    oss << "PT-" << (maxNum + 1);
    return oss.str();
}

int MenadzerEvidencijeBlokada::pronadjiIndeksBlokade(const std::string& pacijentJmbg) const {
    for (size_t i = 0; i < blokade_.size(); ++i) {
        if (blokade_[i].pacijentJmbg == pacijentJmbg) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool MenadzerEvidencijeBlokada::sacuvajSaRollbackom(std::string& greska) const {
    std::ostringstream evidOut;
    evidOut << "id,termin_id,pacijent_jmbg,ljekar_id,datum_vrijeme,evidentirao,uloga,razlog\n";
    for (const auto& z : evidencija_) {
        evidOut << escapeCsv(z.id) << ','
                << escapeCsv(z.terminId) << ','
                << escapeCsv(z.pacijentJmbg) << ','
                << escapeCsv(z.ljekarId) << ','
                << escapeCsv(z.datumVrijeme) << ','
                << escapeCsv(z.evidentiraoKorisnik) << ','
                << escapeCsv(z.uloga) << ','
                << escapeCsv(z.razlog) << '\n';
    }

    std::ostringstream blokOut;
    blokOut << "pacijent_jmbg,broj_propustenih,prag_n,blokirano_online,datum_blokade,poruka\n";
    for (const auto& b : blokade_) {
        blokOut << escapeCsv(b.pacijentJmbg) << ','
                << b.brojPropustenih << ','
                << b.pragN << ','
                << (b.blokiranoOnline ? "1" : "0") << ','
                << escapeCsv(b.datumBlokade) << ','
                << escapeCsv(b.poruka) << '\n';
    }

    const std::string evidFajl = dataDir_ + "/propusteni_termini.csv";
    const std::string blokFajl = dataDir_ + "/blokade_pacijenata.csv";

    std::ifstream prevEvid(evidFajl, std::ios::binary);
    std::string stariEvid;
    const bool imaoEvid = prevEvid.good();
    if (imaoEvid) {
        std::ostringstream ss;
        ss << prevEvid.rdbuf();
        stariEvid = ss.str();
    }

    std::ifstream prevBlok(blokFajl, std::ios::binary);
    std::string stariBlok;
    const bool imaoBlok = prevBlok.good();
    if (imaoBlok) {
        std::ostringstream ss;
        ss << prevBlok.rdbuf();
        stariBlok = ss.str();
    }

    if (!upisiFajlAtomarno(evidFajl, evidOut.str())) {
        greska = "Greska pri upisu propusteni_termini.csv.";
        return false;
    }

    if (!upisiFajlAtomarno(blokFajl, blokOut.str())) {
        if (imaoEvid) {
            upisiFajlAtomarno(evidFajl, stariEvid);
        }
        if (imaoBlok) {
            upisiFajlAtomarno(blokFajl, stariBlok);
        }
        greska = "Greska pri upisu blokade_pacijenata.csv; izvrsen rollback.";
        return false;
    }

    return true;
}

void MenadzerEvidencijeBlokada::azurirajStatusTerminaAkoPostoji(const std::string& terminId) {
    if (terminId.empty()) return;
    const std::string terminiFajl = dataDir_ + "/termini.csv";
    std::ifstream in(terminiFajl);
    if (!in.is_open()) return;

    std::vector<std::string> redovi;
    std::string linija;
    char sep = ';';
    bool prvi = true;
    bool izmijenjeno = false;

    while (std::getline(in, linija)) {
        std::string cista = trim(linija);
        if (cista.empty()) continue;
        if (prvi) {
            prvi = false;
            sep = detektujSeparator(cista);
            redovi.push_back(linija);
            continue;
        }
        auto kol = podijeliCsv(cista, sep);
        if (!kol.empty() && kol[0] == terminId) {
            if (kol.size() >= 4) {
                kol[kol.size() - 1] = "PROPUSTEN";
            } else {
                kol.push_back("PROPUSTEN");
            }
            std::ostringstream oss;
            for (size_t i = 0; i < kol.size(); ++i) {
                if (i > 0) oss << sep;
                oss << escapeCsv(kol[i], sep);
            }
            redovi.push_back(oss.str());
            izmijenjeno = true;
        } else {
            redovi.push_back(linija);
        }
    }
    in.close();

    if (izmijenjeno) {
        std::ostringstream out;
        for (const auto& r : redovi) {
            out << r << '\n';
        }
        upisiFajlAtomarno(terminiFajl, out.str());
    }
}

RezultatEvidencije MenadzerEvidencijeBlokada::evidentirajPropusteniTermin(
    const std::string& terminId,
    const std::string& pacijentJmbg,
    const std::string& ljekarId,
    const std::string& datumVrijeme,
    const std::string& evidentiraoKorisnik,
    const std::string& uloga,
    const std::string& razlog) {
    RezultatEvidencije rez;
    rez.pragN = config_.pragPropustenihTermina;

    if (!dozvoljenaUlogaZaEvidenciju(uloga)) {
        rez.poruka = "Nemate ovlastenje za evidentiranje propustenog termina.";
        return rez;
    }
    if (trim(pacijentJmbg).empty()) {
        rez.poruka = "JMBG pacijenta je obavezan.";
        return rez;
    }

    auto backupEvid = evidencija_;
    auto backupBlok = blokade_;

    PropusteniTerminZapis zapis;
    zapis.id = generisiSljedeciId();
    zapis.terminId = trim(terminId);
    zapis.pacijentJmbg = trim(pacijentJmbg);
    zapis.ljekarId = trim(ljekarId);
    zapis.datumVrijeme = trim(datumVrijeme).empty() ? trenutniDatumVrijeme() : trim(datumVrijeme);
    zapis.evidentiraoKorisnik = trim(evidentiraoKorisnik);
    zapis.uloga = trim(uloga);
    zapis.razlog = trim(razlog).empty() ? "Neobavljen zakazani termin" : trim(razlog);

    evidencija_.push_back(zapis);

    int idx = pronadjiIndeksBlokade(zapis.pacijentJmbg);
    BlokadaPacijentaZapis blok;
    if (idx >= 0) {
        blok = blokade_[static_cast<size_t>(idx)];
    } else {
        blok.pacijentJmbg = zapis.pacijentJmbg;
    }

    blok.brojPropustenih += 1;
    blok.pragN = config_.pragPropustenihTermina;

    if (blok.brojPropustenih > blok.pragN) {
        blok.blokiranoOnline = true;
        if (blok.datumBlokade.empty()) {
            blok.datumBlokade = trenutniDatumVrijeme();
        }
        blok.poruka = "Online zakazivanje blokirano (vise od n propustenih termina). Zakazivanje preko saltera.";
    } else {
        blok.blokiranoOnline = false;
        blok.poruka = "Bez blokade online zakazivanja.";
    }

    if (idx >= 0) {
        blokade_[static_cast<size_t>(idx)] = blok;
    } else {
        blokade_.push_back(blok);
    }

    std::string greska;
    if (!sacuvajSaRollbackom(greska)) {
        evidencija_ = std::move(backupEvid);
        blokade_ = std::move(backupBlok);
        rez.poruka = greska;
        return rez;
    }

    azurirajStatusTerminaAkoPostoji(zapis.terminId);

    rez.uspjeh = true;
    rez.blokiranOnline = blok.blokiranoOnline;
    rez.brojPropustenih = blok.brojPropustenih;
    rez.pragN = blok.pragN;
    rez.zapis = zapis;
    rez.poruka = blok.blokiranoOnline
                     ? "Termin evidentiran. Pacijent je blokiran za online zakazivanje (zakazivanje samo preko saltera)."
                     : "Termin evidentiran. Broj propustenih termina je unutar dozvoljenog praga.";
    return rez;
}

bool MenadzerEvidencijeBlokada::mozeZakazivatiOnline(const std::string& pacijentJmbg,
                                                     int* trenutniBroj,
                                                     int* pragN) const {
    const int idx = pronadjiIndeksBlokade(trim(pacijentJmbg));
    if (pragN) *pragN = config_.pragPropustenihTermina;
    if (idx < 0) {
        if (trenutniBroj) *trenutniBroj = 0;
        return true;
    }
    const auto& blok = blokade_[static_cast<size_t>(idx)];
    if (trenutniBroj) *trenutniBroj = blok.brojPropustenih;
    return !blok.blokiranoOnline;
}

bool MenadzerEvidencijeBlokada::ukloniBlokadu(const std::string& pacijentJmbg,
                                              const std::string& uloga,
                                              std::string& poruka) {
    if (!dozvoljenaUlogaZaDeblokadu(uloga)) {
        poruka = "Samo administrator ili medicinska sestra mogu ukloniti blokadu.";
        return false;
    }
    const int idx = pronadjiIndeksBlokade(trim(pacijentJmbg));
    if (idx < 0) {
        poruka = "Pacijent nema evidenciju blokade.";
        return false;
    }

    auto backupBlok = blokade_;
    blokade_[static_cast<size_t>(idx)].blokiranoOnline = false;
    blokade_[static_cast<size_t>(idx)].poruka = "Blokada uklonjena rucno.";

    std::string greska;
    if (!sacuvajSaRollbackom(greska)) {
        blokade_ = std::move(backupBlok);
        poruka = greska;
        return false;
    }
    poruka = "Blokada online zakazivanja je uklonjena.";
    return true;
}