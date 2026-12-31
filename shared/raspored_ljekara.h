#ifndef RASPORED_LJEKARA_H
#define RASPORED_LJEKARA_H

#include <string>

struct RezultatRasporeda {
    bool uspjeh;
    std::string poruka;

    RezultatRasporeda() : uspjeh(false), poruka("") {}
    RezultatRasporeda(bool ok, const std::string& msg) : uspjeh(ok), poruka(msg) {}
};

class RasporedLjekaraZapis {
private:
    int id;
    std::string ljekarId;
    std::string ambulantaId;
    int danUSedmici;
    std::string smjenaOd;
    std::string smjenaDo;
    int trajanjeTerminaMin;
    int aktivan;

public:
    RasporedLjekaraZapis();
    RasporedLjekaraZapis(
        int idRasporeda,
        const std::string& idLjekara,
        const std::string& idAmbulante,
        int dan,
        const std::string& vrijemeOd,
        const std::string& vrijemeDo,
        int trajanjeMin,
        int akt = 1
    );

    int getId() const;
    const std::string& getLjekarId() const;
    const std::string& getAmbulantaId() const;
    int getDanUSedmici() const;
    const std::string& getSmjenaOd() const;
    const std::string& getSmjenaDo() const;
    int getTrajanjeTerminaMin() const;
    int getAktivan() const;

    void setAmbulantaId(const std::string& v);
    void setDanUSedmici(int v);
    void setSmjenaOd(const std::string& v);
    void setSmjenaDo(const std::string& v);
    void setTrajanjeTerminaMin(int v);
    void deaktiviraj();
    void aktiviraj();
};

class MenadzerRasporeda {
private:
    std::string putanjaRasporediCsv;
    std::string putanjaLjekariCsv;
    std::string putanjaAmbulanteCsv;
    std::string zaglavljeRasporedi;

    RasporedLjekaraZapis* zapisi;
    int brojZapisa;
    int kapacitet;

    static std::string trim(const std::string& s);
    static char detektujSeparator(const std::string& linija);
    static int podijeliCsv(const std::string& linija, std::string* kolone, int maxKolona);
    static std::string escapeCsv(const std::string& polje);
    static int sigurnoStoi(const std::string& s, int podrazumijevano);

    static bool parsirajVrijemeUMinute(const std::string& hhmm, int& minuti);
    static std::string formatirajMinuteUU(int minuti);
    static bool preklapajuSeIntervali(int p1, int k1, int p2, int k2);

    void oslobodi();
    void osigurajKapacitet();
    void kopirajIz(const MenadzerRasporeda& drugi);

    bool postojiAktivanEntitet(const std::string& putanjaCsv, int kolonaId, int kolonaAktivan, const std::string& trazeniId) const;
    int pronadjiIndeksPoId(int idRasporeda) const;
    int generisiNoviId() const;
    bool sacuvajRasporede() const;

public:
    explicit MenadzerRasporeda(const std::string& korijen = "baza_dom_zdravlja-v2");
    MenadzerRasporeda(const MenadzerRasporeda& drugi);
    MenadzerRasporeda& operator=(const MenadzerRasporeda& drugi);
    ~MenadzerRasporeda();

    bool ucitajRasporede();

    bool imaPreklapanje(
        const std::string& ljekarId,
        const std::string& ambulantaId,
        int danUSedmici,
        const std::string& smjenaOd,
        const std::string& smjenaDo,
        int ignorisiId = -1,
        std::string* razlog = nullptr
    ) const;

    RezultatRasporeda dodajRaspored(
        const std::string& ulogaKorisnika,
        const std::string& ljekarId,
        const std::string& ambulantaId,
        int danUSedmici,
        const std::string& smjenaOd,
        const std::string& smjenaDo,
        int trajanjeTerminaMin
    );

    RezultatRasporeda izmijeniRaspored(
        const std::string& ulogaKorisnika,
        int idRasporeda,
        const std::string& ambulantaId,
        int danUSedmici,
        const std::string& smjenaOd,
        const std::string& smjenaDo,
        int trajanjeTerminaMin
    );

    RezultatRasporeda deaktivirajRaspored(
        const std::string& ulogaKorisnika,
        int idRasporeda
    );

    int getBrojZapisa() const;
    const RasporedLjekaraZapis* getZapis(int indeks) const;
};

#endif