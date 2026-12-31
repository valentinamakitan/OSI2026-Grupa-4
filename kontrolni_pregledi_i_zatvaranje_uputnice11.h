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

    void evidentirajKontrolu() {
        ++brojKontrolnihPregleda;
    }

    void zatvoriUputnicu() {
        statusUputnice = "ZATVORENA";
        statusVazeca = 0;
        iskoristena = 1;
    }
};

class ZapisTerminaKontrola {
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
    ZapisTerminaKontrola() {}

    ZapisTerminaKontrola(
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
};

class ZapisKartonaKontrola {
private:
    std::string id;
    std::string pacijentId;
    std::string ljekarId;
    std::string terminId;
    std::string uputnicaId;
    std::string datumVrijeme;
    std::string nalaz;
    std::string dijagnoza;
    std::string terapija;
    std::string zakljucano;

public:
    ZapisKartonaKontrola() {}

    ZapisKartonaKontrola(
        const std::string& idK,
        const std::string& pacK,
        const std::string& ljekK,
        const std::string& termK,
        const std::string& upK,
        const std::string& dtK,
        const std::string& nalK,
        const std::string& diagK,
        const std::string& terK,
        const std::string& zakK
    )
        : id(idK),
          pacijentId(pacK),
          ljekarId(ljekK),
          terminId(termK),
          uputnicaId(upK),
          datumVrijeme(dtK),
          nalaz(nalK),
          dijagnoza(diagK),
          terapija(terK),
          zakljucano(zakK) {}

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
    std::string pacijentId;
    std::string izabraniLjekarId;

public:
    ZapisPacijentaIzabraniLjekar() {}
    ZapisPacijentaIzabraniLjekar(const std::string& idP, const std::string& idL)
        : pacijentId(idP), izabraniLjekarId(idL) {}

    const std::string& getPacijentId() const { return pacijentId; }
    const std::string& getIzabraniLjekarId() const { return izabraniLjekarId; }
};

class RezultatKontrolnogPregleda {
private:
    bool uspjeh;
    bool blokiranaKontrola;
    bool zatvorenaUputnica;
    std::string izabraniLjekarId;
    std::string poruka;

public:
    RezultatKontrolnogPregleda()
        : uspjeh(false), blokiranaKontrola(false), zatvorenaUputnica(false) {}

    RezultatKontrolnogPregleda(
        bool ok,
        bool blok,
        bool zatv,
        const std::string& idIzabranog,
        const std::string& msg
    )
        : uspjeh(ok),
          blokiranaKontrola(blok),
          zatvorenaUputnica(zatv),
          izabraniLjekarId(idIzabranog),
          poruka(msg) {}

    bool jeUspjesno() const { return uspjeh; }
    bool jeBlokiranaKontrola() const { return blokiranaKontrola; }
    bool jeZatvorenaUputnica() const { return zatvorenaUputnica; }
    const std::string& getIzabraniLjekarId() const { return izabraniLjekarId; }
    const std::string& getPoruka() const { return poruka; }
};

#endif
