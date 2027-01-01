#ifndef EVIDENCIJA_BLOKADA_H
#define EVIDENCIJA_BLOKADA_H

#include <string>
#include <vector>

struct KonfiguracijaBlokada {
    int pragPropustenihTermina = 3;
    int rokHitnaUputnicaDani = 7;
};

struct PropusteniTerminZapis {
    std::string id;
    std::string terminId;
    std::string pacijentJmbg;
    std::string ljekarId;
    std::string datumVrijeme;
    std::string evidentiraoKorisnik;
    std::string uloga;
    std::string razlog;
};

struct BlokadaPacijentaZapis {
    std::string pacijentJmbg;
    int brojPropustenih = 0;
    int pragN = 3;
    bool blokiranoOnline = false;
    std::string datumBlokade;
    std::string poruka;
};

struct RezultatEvidencije {
    bool uspjeh = false;
    bool blokiranOnline = false;
    int brojPropustenih = 0;
    int pragN = 3;
    std::string poruka;
    PropusteniTerminZapis zapis;
};

class MenadzerEvidencijeBlokada {
public:
    explicit MenadzerEvidencijeBlokada(std::string dataDir = "data",
                                       std::string configPath = "konfiguracija.txt");

    bool ucitajKonfiguraciju(std::string& greska);
    int getPragN() const { return config_.pragPropustenihTermina; }

    bool ucitajPodatke(std::string& greska);

    RezultatEvidencije evidentirajPropusteniTermin(
        const std::string& terminId,
        const std::string& pacijentJmbg,
        const std::string& ljekarId,
        const std::string& datumVrijeme,
        const std::string& evidentiraoKorisnik,
        const std::string& uloga,
        const std::string& razlog = "Neobavljen zakazani termin");

    bool mozeZakazivatiOnline(const std::string& pacijentJmbg,
                              int* trenutniBroj = nullptr,
                              int* pragN = nullptr) const;

    bool ukloniBlokadu(const std::string& pacijentJmbg,
                        const std::string& uloga,
                        std::string& poruka);

    const std::vector<PropusteniTerminZapis>& getEvidencija() const { return evidencija_; }
    const std::vector<BlokadaPacijentaZapis>& getBlokade() const { return blokade_; }

private:
    std::string dataDir_;
    std::string configPath_;
    KonfiguracijaBlokada config_;

    std::vector<PropusteniTerminZapis> evidencija_;
    std::vector<BlokadaPacijentaZapis> blokade_;

    static bool dozvoljenaUlogaZaEvidenciju(const std::string& uloga);
    static bool dozvoljenaUlogaZaDeblokadu(const std::string& uloga);
    static std::string trim(const std::string& s);
    static std::string toLower(const std::string& s);
    static char detektujSeparator(const std::string& linija);
    static std::vector<std::string> podijeliCsv(const std::string& linija, char sep);
    static std::string escapeCsv(const std::string& polje, char sep = ',');

    std::string generisiSljedeciId() const;
    int pronadjiIndeksBlokade(const std::string& pacijentJmbg) const;
    bool sacuvajSaRollbackom(std::string& greska) const;
    void azurirajStatusTerminaAkoPostoji(const std::string& terminId);
};

#endif