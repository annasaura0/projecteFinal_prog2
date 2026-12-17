#include <iostream>
#include <string>
#include <vector> // afegeixo biblioteca vector per poder utilitzarlos en les classes Espectacle i Circ
using namespace std;

// CLASSE ABSTRACTA ARTISTA
// Defineix totes les dades i comportaments comuns dels artistes del circ (Pallasso i Malabarista)
class Artista {
    // Posem els atributs protected, així Pallasso i Malabarista (classes derivades d'artista) poden accedir a elles
protected:
    string nom;
    int edat;
    int id;

public:

    // CONSTRUCTOR
    Artista(string n, int e, int i) : nom(n), edat(e), id(i) {};

    // DESTRUCTOR
    virtual ~Artista() {}

    // indiquem aquest metode com a "const" perquè només llegeix dades, no les modifica.
    // = 0 impedeix que la classe Artista es pugui instanciar directament i s'hagi de programar a partir de les classes filles.
    virtual void executarActuacio() const = 0;

    // GETTERS, (const) mètodes que només llegeixen dades, no les modifica.
    string getNom() const {
        return nom;
    }

    int getEdat() const {
        return edat;
    }

    int getId() const {
        return id;
    }

    // SETTERS, per poder modificar la info de l'artista des del main
    void setNom(string n) {
        nom = n;
    }
    void setEdat(int e) {
        if (e > 0) // Comprovem que edat no sigui negativa (-)
            edat = e;
    }
};


// CLASSE DERIVADA PALLASSO
// HERÈNCIA D'ARTISTA
class Pallasso : public Artista {
private:
    // Atribut específic, per exemple: humor, terror, vagabund
    string tipusPallasso;

public:

    // CONSTRUCTOR
    Pallasso(string n, int e, int i, string tP) : Artista(n, e, i), tipusPallasso(tP) {};

    // GETTER
    string getTipusPallasso() const {
        return tipusPallasso;
    }

    // SETTER
    void setTipusPallasso(string tP) {
        tipusPallasso = tP;
    }

    // POLIMORFISME override = sobreescriu
    void executarActuacio() const override {
        string text = "Soc el pallasso " + nom + " i faig una actuacio de tipus " + tipusPallasso + "!";
        string linia = string(text.size() + 2, '-');

        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|                BENVINGUTS I BENVINGUDES AL CIRC!                 |" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        cout << "           /\\              ." << linia << "." << endl;
        cout << "          /  \\             | " << text << " |" << endl;
        cout << "        _(____)_          / '" << linia << "'" << endl;
        cout << "       (  o  o  )        / " << endl;
        cout << "      *(   ()   )*         " << endl;
        cout << "        \\ \\__/ /            " << endl;
        cout << "         '----'             " << endl;
    }
};


// CLASSE DERIVADA MALABARISTA
// HERÈNCIA D'ARTISTA
class Malabarista : public Artista {
private:
    // Atribut específic, per exemple: bitlles, anelles, pilotes
    string objectesMalabars;

public:

    // CONSTRUCTOR
    Malabarista(string n, int e, int i, string oM) : Artista(n, e, i), objectesMalabars(oM) {};

    // GETTER
    string getObjectesMalabars() const {
        return objectesMalabars;
    }

    // SETTER
    void setObjectesMalabars(string oM) {
        objectesMalabars = oM;
    }

    // POLIMORFISME override = sobreescriu
    void executarActuacio() const override {

        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|                BENVINGUTS I BENVINGUDES AL CIRC!                 |" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        cout << "           o   o   o        " << endl;
        cout << "         o           o      " << endl;
        cout << "       o      /\\       o    " << endl;
        cout << "             /  \\           " << endl;
        cout << "           _(____)_         " << endl;
        cout << "          (  o  o  )        " << endl;
        cout << "    \\    *(   ()   )*    /  " << endl;
        cout << "     \\     \\ \\__/ /     /   " << endl;
        cout << "      \\     '----'     /    " << endl;
        cout << "       '--------------'     " << endl;
        cout << "Soc el malabarista " << nom << " i faig malabars amb " << objectesMalabars << "!" << endl;
    }
};


// CLASSE ACTUACIO
class Actuacio {
private:
    string nom;

    // Utilitzem un punter a Artista perquè és una classe abstracta
    // i així podem associar qualsevol de les seves classes derivades.
    Artista* artista;

public:

    // CONSTRUCTOR
    Actuacio(string n, Artista* a) : nom(n), artista(a) {}

    // GETTERS
    string getNom() const {
        return nom;
    }

    Artista* getArtista() const {
        return artista;
    }

    // Executa l'actuació de l'artista associat.
    // Gràcies al polimorfisme, s'executa el mètode corresponent
    // segons si l'artista és un Pallasso o un Malabarista.
    void executar() const {

        cout << "Actuacio: " << nom << endl;
        artista->executarActuacio();

    }
};


// CLASSE ENTRADA
class Entrada {
private:
    int idEntrada;
    int quantitatEntrades;
    float preuTotal;

public:

    // CONSTRUCTOR
    Entrada(int id, int q, float p) : idEntrada(id), quantitatEntrades(q), preuTotal(p) {

    }

    // GETTERS
    int getId() const {
        return idEntrada;
    }

    int getQuantitatEntrades() const {
        return quantitatEntrades;
    }

    float getPreuTotal() const {
        return preuTotal;
    }

    // mètode que mostra un resum de la venda
    void mostrarEntrada() const {
        cout << " ENTRADA: " << idEntrada << endl;
        cout << " Quantitat entrades: " << quantitatEntrades << endl;
        cout << " Preu total: " << preuTotal << " EUR" << endl;
    }

};


// CLASSE ESPECTACLE
class Espectacle {
private:

    // dades bàsiques
    string nom;
    int durada;
    string data;

    // per controlar el preu de la entrada
    // un booleà true/false, si es TRUE (cap de setmana) = 18 eur; false (entre setmana) = 15eur.
    bool esCapSetmana;

    // per al control de l'aforament
    int capacitatEntrades; // num de butaques totals que te la carpa
    int entradesVenudes; // quantes butaques s'han venut (comença a 0)
    int comptadorEntrades; // contador que posa numero de tiquet a cada entrada venuda. (comença amb 1)

    // COMPOSICIO 1 : n
    vector<Actuacio> actuacions; // llista de les actuacions que es fan en cada espectacle
    vector<Entrada> entrades; // llista de totes les entrades venudes en l'espectacle

public:

    // CONSTRUCTOR
    // Inicialitzem entradesVenudes a 0 i comptadorEntrades a 1
    Espectacle(string n, int du, string dat, bool capSetmana, int c)
        : nom(n), durada(du), data(dat), esCapSetmana(capSetmana),
        capacitatEntrades(c), entradesVenudes(0), comptadorEntrades(1) {
    }

    // GETTERS
    string getNom() const {
        return nom;
    }

    int getDurada() const {
        return durada;
    }

    string getData() const {
        return data;
    }

    bool getEsCapSetmana() const {
        return esCapSetmana;
    }

    int getCapacitatEntrades() const {
        return capacitatEntrades;
    }

    int getEntradesVenudes() const {
        return entradesVenudes;
    }

    int getComptadorEntrades() const {
        return comptadorEntrades;
    }

    // Calcula les entrades que encara queden disponibles.
    int entradesDisponibles() const {
        return capacitatEntrades - entradesVenudes;
    }

    // Afegeix una actuació al vector d'actuacions.
    void afegirActuacio(Actuacio a) {
        actuacions.push_back(a);
    }

    // Afegim entrada (la que esta creada en el main) i actualitzem els comptadors
    void afegirEntrada(Entrada e) {
        entrades.push_back(e);
        entradesVenudes += e.getQuantitatEntrades();
        comptadorEntrades++;
    }

    // Calcula el preu d'una entrada segons la data (si es cap de setmana o no)
    float calcularPreuEntrada() const {
        if (esCapSetmana) {
            return 18.0;
        }
        return 15.0;
    }

    // Mostrar i executar les actuacions de l'espectacle
    void mostrarActuacions() const {
        cout << "ACTUACIONS DE: " << nom << endl;

        if (actuacions.size() == 0) {
            cout << "Aquest espectacle encara no te actuacions." << endl;
        }

        for (int i = 0; i < actuacions.size(); i++) {
            cout << "\n" << i + 1 << ". " << actuacions[i].getNom()
                << " (a carrec de " << actuacions[i].getArtista()->getNom() << ")" << endl;
            actuacions[i].executar();
        }
    }

    // Mostrar totes les entrades venudes
    void mostrarEntradesVenudes() const {
        cout << "\nHISTORIAL D'ENTRADES DE: " << nom << endl;

        if (entrades.size() == 0) {
            cout << "Encara no s'ha venut cap entrada per a aquest espectacle." << endl;
            return;
        }

        float recaptacioTotal = 0.0;
        for (int i = 0; i < entrades.size(); i++) {
            entrades[i].mostrarEntrada();
            recaptacioTotal += entrades[i].getPreuTotal();
        }
        cout << "TOTAL RECAPTAT: " << recaptacioTotal << " EUR" << endl;
    }

};


// CLASSE CIRC
class Circ {
private:
    vector<Espectacle> espectacles;
    vector<Artista*> artistes;

public:
    // CONSTRUCTOR
    Circ() {}

    // 1. GESTIONEM ELS ARTISTES
    void afegirArtista(Artista* a) {
        artistes.push_back(a);
    }

    Artista* getArtista(int posicio) const {
        return artistes[posicio];
    }

    int getNumArtistes() const {
        return artistes.size();
    }

    void mostrarArtistes() const {
        cout << "Artistes del circ: " << endl;
        if (artistes.size() == 0) {
            cout << "No hi ha artistes." << endl;
        }
        else {
            for (int i = 0; i < artistes.size(); i++) {
                cout << i + 1 << ". ID: " << artistes[i]->getId()
                    << " Nom: " << artistes[i]->getNom()
                    << " Edat: " << artistes[i]->getEdat() << endl;
            }
        }
    }

    // 2. GESTIONEM ESPECTACLES
    void afegirEspectacle(Espectacle e) {
        espectacles.push_back(e);
    }

    Espectacle& getEspectacle(int posicio) {
        return espectacles[posicio];
    }

    int getNumEspectacles() const {
        return espectacles.size();
    }

    void mostrarEspectacles() const {
        cout << "Espectacles disponibles: " << endl;
        if (espectacles.size() == 0) {
            cout << "No hi ha espectacles disponibles." << endl;
        }
        else {
            for (int i = 0; i < espectacles.size(); i++) {
                cout << i + 1 << ". " << espectacles[i].getNom()
                    << " | Preu: " << espectacles[i].calcularPreuEntrada() << " EUR"
                    << " (" << (espectacles[i].getEsCapSetmana() ? "Cap de setmana" : "Entre setmana") << ")"
                    << " | Data: " << espectacles[i].getData()
                    << " | Durada: " << espectacles[i].getDurada() << " min"
                    << " | Aforament: " << espectacles[i].getEntradesVenudes() << "/" << espectacles[i].getCapacitatEntrades()
                    << " | Lliures: " << espectacles[i].entradesDisponibles() << endl;
            }
        }
    }

    void eliminarEspectacle(int posicio) {
        if (posicio < 0 || posicio >= espectacles.size()) {
            cout << "Posicio no valida." << endl;
            return;
        }
        vector<Espectacle> nousEspectacles;
        for (int i = 0; i < espectacles.size(); i++) {
            if (i != posicio) {
                nousEspectacles.push_back(espectacles[i]);
            }
        }
        espectacles = nousEspectacles;
        cout << "Espectacle eliminat correctament." << endl;
    }

    // DESTRUCTOR DE CIRC
    ~Circ() {
        for (int i = 0; i < artistes.size(); i++) {
            delete artistes[i];
        }
    }
};


int main() {
    Circ circ;
    // 1. DADES INICIALS DE PROVA (carregades d'inici)
    Artista* a1 = new Pallasso("Pepet", 35, 1, "Humor blanc");
    Artista* a2 = new Malabarista("Joaquina", 28, 2, "Pilotes");
    Artista* a3 = new Pallasso("Tonet", 42, 3, "Humor absurd");
    Artista* a4 = new Malabarista("Popi", 32, 4, "Aros");

    circ.afegirArtista(a1);
    circ.afegirArtista(a2);
    circ.afegirArtista(a3);
    circ.afegirArtista(a4);

    Espectacle esp1("GranCirc", 90, "20/12/2026", true, 100);
    esp1.afegirActuacio(Actuacio("HumorPepet", a1));
    esp1.afegirActuacio(Actuacio("Malabars", a2));

    Espectacle esp2("NitEstrelles", 75, "23/12/2026", false, 80);
    esp2.afegirActuacio(Actuacio("Bromes", a3));
    esp2.afegirActuacio(Actuacio("MalabarsLlum", a2));
    esp2.afegirActuacio(Actuacio("Malabars amb aros", a4));

    circ.afegirEspectacle(esp1);
    circ.afegirEspectacle(esp2);


    // 2. MENÚ DE TAQUILLA
    int opcio;
    do {
        cout << "\n=== TAQUILLA DEL CIRC ===" << endl;
        cout << "1. Veure espectacles i actuacions" << endl;
        cout << "2. Vendre entrades" << endl;
        cout << "3. Veure entrades venudes d'un espectacle" << endl;
        cout << "4. Afegir nou artista" << endl;
        cout << "5. Modificar nom o edat d'un artista" << endl;
        cout << "6. Crear nou espectacle" << endl;
        cout << "7. Afegir actuacio a un espectacle" << endl;
        cout << "8. Eliminar espectacle" << endl;
        cout << "0. Sortir" << endl;
        cout << "Tria una opcio: ";

        cin >> opcio; cout << "\n";

        if (opcio == 1) {
            circ.mostrarEspectacles();
            if (circ.getNumEspectacles() > 0) {
                int num;
                cout << "Numero de l'espectacle per veure les actuacions (0 per tornar): ";
                cin >> num;
                if (num >= 1 && num <= circ.getNumEspectacles()) {
                    circ.getEspectacle(num - 1).mostrarActuacions();
                }
            }
        }
        else if (opcio == 2) {
            circ.mostrarEspectacles();
            if (circ.getNumEspectacles() > 0) {
                int num, quantitat;
                cout << "Numero de l'espectacle: ";
                cin >> num;
                if (num >= 1 && num <= circ.getNumEspectacles()) {
                    Espectacle& esp = circ.getEspectacle(num - 1);
                    cout << "Entrades disponibles: " << esp.entradesDisponibles() << endl;
                    cout << "Quantes entrades vol el client? ";
                    cin >> quantitat;

                    if (quantitat > 0 && quantitat <= esp.entradesDisponibles()) {
                        int ambDescompte;
                        cout << "Quantes d'aquestes entrades son per a menors d'edat o majors de 65 anys (25% dte.)? ";
                        cin >> ambDescompte;

                        if (ambDescompte >= 0 && ambDescompte <= quantitat) {
                            int normals = quantitat - ambDescompte;
                            float preuUnitari = esp.calcularPreuEntrada();
                            float preuDescompte = preuUnitari * 0.75; // 25% de descompte
                            float totalNormal = normals * preuUnitari;
                            float totalDescompte = ambDescompte * preuDescompte;
                            float preuTotal = totalNormal + totalDescompte;
                            int id = esp.getComptadorEntrades();

                            Entrada e(id, quantitat, preuTotal);
                            esp.afegirEntrada(e);

                            cout << "Venda feta! Total a cobrar: " << preuTotal << " EUR" << endl;
                            cout << "\n======================================" << endl;
                            cout << "         TIQUET DEL CIRC" << endl;
                            cout << "======================================" << endl;
                            cout << " N. Tiquet:   #" << e.getId() << endl;
                            cout << " Espectacle:  " << esp.getNom() << endl;
                            cout << " Data:        " << esp.getData() << endl;
                            cout << " Entrades:    " << quantitat << endl;
                            cout << "  - Normals:  " << normals << " x " << preuUnitari << " EUR" << endl;
                            if (ambDescompte > 0) {
                                cout << "  - Amb dte.: " << ambDescompte << " x " << preuDescompte << " EUR (-25%)" << endl;
                            }
                            cout << " Total:       " << preuTotal << " EUR" << endl;
                            cout << "--------------------------------------" << endl;
                            cout << " ||| | || ||| | || | ||| || | ||| ||" << endl;
                            cout << " ||| | || ||| | || | ||| || | ||| ||" << endl;
                            cout << "       000" << e.getId() << " 2026 " << quantitat << "001" << endl;
                            cout << "======================================" << endl;
                        }
                        else {
                            cout << "Error: el nombre d'entrades amb descompte no pot superar el total." << endl;
                        }
                    }
                    else {
                        cout << "Error: quantitat incorrecta o no queden prou entrades." << endl;
                    }
                }
                else {
                    cout << "Espectacle no valid." << endl;
                }
            }
        }
        else if (opcio == 3) {
            circ.mostrarEspectacles();
            if (circ.getNumEspectacles() > 0) {
                int num;
                cout << "Numero de l'espectacle: ";
                cin >> num;
                if (num >= 1 && num <= circ.getNumEspectacles()) {
                    circ.getEspectacle(num - 1).mostrarEntradesVenudes();
                }
                else {
                    cout << "Espectacle no valid." << endl;
                }
            }
        }
        else if (opcio == 4) {
            int tipus, id, edat;
            string nom, extra;
            cout << "Tipus (1 = Pallasso, 2 = Malabarista): ";
            cin >> tipus;
            cout << "ID numeric: ";
            cin >> id;
            cout << "Nom (sense espais): ";
            cin >> nom;
            cout << "Edat: ";
            cin >> edat;

            if (tipus == 1) {
                cout << "Tipus d'humor: ";
                cin >> extra;
                circ.afegirArtista(new Pallasso(nom, edat, id, extra));
                cout << "Pallasso afegit!" << endl;
            }
            else if (tipus == 2) {
                cout << "Objecte de malabars: ";
                cin >> extra;
                circ.afegirArtista(new Malabarista(nom, edat, id, extra));
                cout << "Malabarista afegit!" << endl;
            }
            else {
                cout << "Tipus no valid." << endl;
            }
        }
        else if (opcio == 5) {
            circ.mostrarArtistes();
            if (circ.getNumArtistes() > 0) {
                int num, camp;
                cout << "Numero de l'artista a modificar: ";
                cin >> num;
                if (num >= 1 && num <= circ.getNumArtistes()) {
                    cout << "Que vols modificar? (1 = Nom, 2 = Edat): ";
                    cin >> camp;
                    if (camp == 1) {
                        string nouNom;
                        cout << "Nou nom (sense espais): ";
                        cin >> nouNom;
                        circ.getArtista(num - 1)->setNom(nouNom);
                        cout << "Nom modificat!" << endl;
                    }
                    else if (camp == 2) {
                        int novaEdat;
                        cout << "Nova edat: ";
                        cin >> novaEdat;
                        circ.getArtista(num - 1)->setEdat(novaEdat);
                        cout << "Edat modificada!" << endl;
                    }
                    else {
                        cout << "Opcio no valida." << endl;
                    }
                }
                else {
                    cout << "Artista no valid." << endl;
                }
            }
        }
        else if (opcio == 6) {
            string nom, data;
            int durada, capacitat, capSetmana;
            cout << "Nom de l'espectacle (sense espais): ";
            cin >> nom;
            cout << "Durada (minuts): ";
            cin >> durada;
            cout << "Data (ex: 30/12/2026): ";
            cin >> data;
            cout << "Es cap de setmana? (1 = Si, 0 = No): ";
            cin >> capSetmana;
            cout << "Capacitat de la carpa: ";
            cin >> capacitat;

            Espectacle nou(nom, durada, data, (capSetmana == 1), capacitat);
            circ.afegirEspectacle(nou);
            cout << "Espectacle creat!" << endl;
        }
        else if (opcio == 7) {
            if (circ.getNumEspectacles() == 0 || circ.getNumArtistes() == 0) {
                cout << "Cal tenir com a minim un espectacle i un artista." << endl;
            }
            else {
                // 1. Triem l'espectacle
                circ.mostrarEspectacles();
                int numEsp;
                cout << "Numero de l'espectacle: ";
                cin >> numEsp;

                if (numEsp >= 1 && numEsp <= circ.getNumEspectacles()) {
                    // 2. Triem l'artista
                    circ.mostrarArtistes();
                    int numArt;
                    cout << "Numero de l'artista que fara l'actuacio: ";
                    cin >> numArt;

                    if (numArt >= 1 && numArt <= circ.getNumArtistes()) {
                        string nomAct;
                        cout << "Nom de l'actuacio (sense espais): ";
                        cin >> nomAct;

                        // 3. Creem l'actuacio amb el punter de l'artista i l'afegim a l'espectacle
                        Artista* a = circ.getArtista(numArt - 1);
                        Actuacio novaAct(nomAct, a);
                        circ.getEspectacle(numEsp - 1).afegirActuacio(novaAct);

                        cout << "Actuacio afegida correctament a l'espectacle!" << endl;
                    }
                    else {
                        cout << "Artista no valid." << endl;
                    }
                }
                else {
                    cout << "Espectacle no valid." << endl;
                }
            }
        }
        else if (opcio == 8) {
            circ.mostrarEspectacles();
            if (circ.getNumEspectacles() > 0) {
                int num;
                cout << "Numero de l'espectacle a eliminar: ";
                cin >> num;
                circ.eliminarEspectacle(num - 1);
            }
        }
        else if (opcio == 0) {
            cout << "Tancant la taquilla. Fins aviat!" << endl;
        }
        else {
            cout << "Opcio no valida." << endl;
        }

    } while (opcio != 0);

    return 0;
}