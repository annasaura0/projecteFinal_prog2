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

    //SETTERS, per poder modificar la info de l'artista des del main
    void setNom(string n) {
        nom = n;
    }
    void setEdat(int e) {
        if (e > 0)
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

    //SETTER
    void setTipusPallasso(string tP) {
        tipusPallasso = tP;
    }

    // POLIMORFISME override = sobreescriu
    void executarActuacio() const override {

        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|                BENVINGUTS I BENVINGUDES AL CIRC!                 |" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        cout << "           /\\               " << endl;
        cout << "          /  \\              " << endl;
        cout << "        _(____)_            " << endl;
        cout << "       (  o  o  )           " << endl;
        cout << "      *(   ()   )*          " << endl;
        cout << "        \\ \\__/ /            " << endl;
        cout << "         '----'             " << endl;
        cout << "Soc el pallasso " << nom << " i faig una actuacio de tipus " << tipusPallasso << "!" << endl;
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

    //SETTER
    void setObjectesMalabars(string oM) {
        objectesMalabars = oM;
    }

    // POLIMORFISME override = sobreescriu
    void executarActuacio() const override {

        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|                BENVINGUTS I BENVINGUDES AL CIRC!                 |" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        cout << "           /\\               " << endl;
        cout << "          /  \\              " << endl;
        cout << "        _(____)_            " << endl;
        cout << "       (  o  o  )           " << endl;
        cout << "      *(   ()   )*          " << endl;
        cout << "        \\ \\__/ /            " << endl;
        cout << "         '----'             " << endl;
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
    int edatComprador;
    int quantitatEntrades; 
    float preuTotal;

public:

    // CONSTRUCTOR
    Entrada(int id, int edat, int q, float p) : idEntrada(id), edatComprador(edat), quantitatEntrades(q), preuTotal(p) {

    }

    // GETTERS
    int getId() const {
        return idEntrada;
    }

    int getEdatComprador() const {
        return edatComprador;
    }

    int getQuantitatEntrades() const {
        return quantitatEntrades;
    }

    float getPreuTotal() const {
        return preuTotal;
    }

    // mètode que mostra un resum de la compra
    void mostrarEntrada() const {
        cout << " ENTRADA: " << idEntrada << endl;
        cout << " Edat del comprador: " << edatComprador << endl;
        cout << " Quantitat entrades: " << quantitatEntrades << endl;
        cout << " Preu total: " << preuTotal << " EUR" << endl;
    }

};


// CLASSE ESPECTACLE
class Espectacle {
private:

    // dedes bàsiques
    string nom;
    string descripcio;
    int durada;
    string data;

    // per controlar el preu
    // un booleà true/false, si es TRUE (cap de setmana) = 18 eur; false (entre setmana) = 15eur.
    bool esCapSetmana;

    //per al control de l'aforamnet
    int capacitatEntrades; // num de butaques totals que te la carpa
    int entradesVenudes; // quantes butaques s'han venut (comença a 0)
    int comptadorEntrades; // contador que posa numero de tiquet a cada entrada venuda. (comença amb 1)

    // COMPOSICIO 1 : n
    vector<Actuacio> actuacions; // llista de les actuacions que es fan en cada espectacle
    vector<Entrada> entrades; // llista de totes les entrades veudes en l'espectacle

public:

    // CONSTRUCTOR
    Espectacle(string n, string d, int du, string dat, bool capSetmana, int c)
        : nom(n), descripcio(d), durada(du), data(dat), esCapSetmana(capSetmana),
        capacitatEntrades(c), entradesVenudes(0), comptadorEntrades(1) {
    }

    // GETTERS
    string getNom() const {
        return nom;
    }

    string getDescripcio() const {
        return descripcio;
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

    //SETTERS per poder modificar les dades de l'espectacle 

    void setData(string dat, bool capSetmana) {
        data = dat;
        esCapSetmana = capSetmana;
    }

    void setCapacitatEntrades(int c) {
        //comporvem que abans de modificar l'aformanet, aquest no sigui inferior a les entrades ja venudes
        if (c >= entradesVenudes) {
            capacitatEntrades = c;
        }
    }

    // Calcula les entrades que encara queden disponibles.
    int entradesDisponibles() const {
        return capacitatEntrades - entradesVenudes;
    }

    // Afegeix una actuació al vector d'actuacions.
    void afegirActuacio(Actuacio a) {
        actuacions.push_back(a);
    }

    // Afegeix una entrada al vector d'entrades.
    void afegirEntrada(Entrada e) {
        entrades.push_back(e);
    }

    //Comprova si un artisat concret participa en alguna actuacio de l'espectacle
    bool teArtista(Artista* a)const {
        for (int i = 0; i < actuacions.size(); i++) {
            if (actuacions[i].getArtista() == a) {
                return true;
            }
        }
        return false;
    }

    // Calcula el preu d'una entrada segons la data i l'edat del comprador.
    float calcularPreuEntrada(int edat) {

        if (edat < 0) {
            return -1;
        }

        //Establim preu segons si es cap de setmana o no
        float preu = 15.0;
        if (esCapSetmana) {
            preu = 18.0;
        }

        //Ara apliquem descompte segons l'edat del comprador
        // menor de 10 anys, preu 0 eur
        if (edat < 10)
        {
            preu = 0.0;
        }

        // entre 10 i 20 anys , s'aplica un 25% descompte
        else if (edat <= 20)
        {
            preu = preu * 0.75;
        }
        
        //majors de 65 anys amb 50% descompte
        else if (edat >= 65)
        {
            preu = preu * 0.50;
        }

        return preu;
    }

    // Apliquem la gestio de la compra d'entrades comprovant si hi ha disponibilitat
    bool compraEntrada(int edat, int quantitat) {
        if (edat < 0 ||quantitat <= 0) {
            return false;
        }

        if (quantitat > entradesDisponibles()) {
            return false;
        }

        float preuEntrada = calcularPreuEntrada(edat);
        if (preuEntrada < 0)
        {
            return false;
        }

        float preuTotal = preuEntrada * quantitat;


        //Aquest es objecte d'Entrada que conté el comptador

        Entrada novaEntrada(comptadorEntrades, edat, quantitat, preuTotal);
        
        afegirEntrada(novaEntrada);
        entradesVenudes += quantitat;
        comptadorEntrades++;

        novaEntrada.mostrarEntrada();
        return true;

    }

    //Mostrar i executar les actuacions de l'espectacle
    void mostrarActuacions() const {
        cout << "ACTUACIONS DE: " << nom << endl;

        if (actuacions.empty()) {
            cout << "Aquest espectacle encara no te actuacions." << endl;
        }

        for (int i = 0; i < actuacions.size(); i++) {
            cout << "\n" << i + 1 << ". ";
            actuacions[i].executar();
        }
    }

    //Mostrar totes les entrades venudes
    void mostrarEntradesVenudes() const {
        cout << "\nHISTORIAL D'ENTRADES DE: " << nom << endl;

        if (entrades.empty()) {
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

    // Afegeix un artista al vector d'artistes del circ.
    void afegirArtista(Artista* a) {

        if (a != nullptr) {
            artistes.push_back(a);
        }
    }

    // Elimina un artista mitjançant el seu identificador.
    // Abans comprova que no participi en cap actuació.
    bool eliminarArtista(int id) {

        // Recorrem el vector d'artistes per trobar l'identificador.
        for (int i = 0; i < artistes.size(); i++) {

            if (artistes[i]->getId() == id) {

                Artista* artistaEliminar = artistes[i];

                // Recorrem tots els espectacles i les seves actuacions.
                for (int j = 0; j < espectacles.size(); j++) {

                    for (int k = 0; k < espectacles[j].actuacions.size(); k++) {

                        // Si trobem l'artista, no el podem eliminar.
                        if (espectacles[j].actuacions[k].getArtista() == artistaEliminar) {
                            return false;
                        }
                    }
                }

                // Si no participa en cap actuació, l'eliminem del vector.
                artistes.erase(artistes.begin() + i);

                return true;
            }
        }

        // Retorna false si no s'ha trobat l'artista.
        return false;
    }

    // Cerca un artista pel seu nom.
    Artista* cercarArtista(string nom) {

        for (int i = 0; i < artistes.size(); i++) {

            if (artistes[i]->getNom() == nom) {
                return artistes[i];
            }
        }

        return nullptr;
    }

    // Afegeix un espectacle al vector d'espectacles.
    void afegirEspectacle(Espectacle e) {
        espectacles.push_back(e);
    }

    // Elimina un espectacle mitjançant el seu nom.
    bool eliminarEspectacle(string nom) {

        for (int i = 0; i < espectacles.size(); i++) {

            if (espectacles[i].getNom() == nom) {
                espectacles.erase(espectacles.begin() + i);
                return true;
            }
        }

        return false;
    }

    // Cerca un espectacle pel seu nom.
    Espectacle* cercarEspectacle(string nom) {

        for (int i = 0; i < espectacles.size(); i++) {

            if (espectacles[i].getNom() == nom) {
                return &espectacles[i];
            }
        }

        return nullptr;
    }

    // Mostra la informació de tots els artistes del circ.
    void mostrarArtistes() const {

        cout << "\n----- ARTISTES DEL CIRC -----" << endl;

        for (int i = 0; i < artistes.size(); i++) {

            cout << "\nNom: " << artistes[i]->getNom() << endl;
            cout << "Edat: " << artistes[i]->getEdat() << endl;
            cout << "ID: " << artistes[i]->getId() << endl;
        }
    }

    // Mostra els espectacles, les dates i les entrades disponibles.
    void mostrarEspectacles() const {

        cout << "\n----- ESPECTACLES DISPONIBLES -----" << endl;

        if (espectacles.empty()) {
            cout << "No hi ha espectacles disponibles." << endl;
        }

        // Recorrem el vector per mostrar cada espectacle.
        for (int i = 0; i < espectacles.size(); i++) {

            cout << "\n" << i + 1 << ". "
                << espectacles[i].getNom() << endl;

            cout << "Data: "
                << espectacles[i].getData() << endl;

            cout << "Entrades disponibles: "
                << espectacles[i].entradesDisponibles() << endl;
        }
    }

};


// MAIN
// Inicialitzem el circ amb artistes i espectacles abans de mostrar el menú.
// L'usuari només pot consultar els espectacles i comprar entrades.
int main() {

    // Creem el circ.
    Circ circ;

    // Creem els artistes.
    Artista* artista1 = new Pallasso("Pepet", 35, 1, "Humor blanc");

    Artista* artista2 = new Malabarista("Joaquina", 28, 2, "Pilotes");

    Artista* artista3 = new Pallasso("Tonet", 42, 3, "Humor absurd");

    Artista* artista4 = new Malabarista("Popi", 32, 4, "Aros");

    // Afegim els artistes al circ.
    circ.afegirArtista(artista1);
    circ.afegirArtista(artista2);
    circ.afegirArtista(artista3);
    circ.afegirArtista(artista4);


    Espectacle espectacle1(
        "GranCirc",
        "Un espectacle ple de riures i malabars",
        90,
        "20/12/2026",
        100
   
    );

    // Afegim les actuacions del primer espectacle.
    espectacle1.afegirActuacio(
        Actuacio("HumorPepet", artista1)
    );

    espectacle1.afegirActuacio(
        Actuacio("Malabars", artista2)
    );


    Espectacle espectacle2(
        "NitEstrelles",
        "Una nit plena de sorpreses i diversio",
        75,
        "26/12/2026",
        80
    );

    // Afegim les actuacions del segon espectacle.
    espectacle2.afegirActuacio(
        Actuacio("Bromes", artista3)
    );

    espectacle2.afegirActuacio(
        Actuacio("MalabarsLlum", artista2)
    );

    // Afegim Popi a una nova actuació de malabars amb aros.
    espectacle2.afegirActuacio(
        Actuacio("Malabars amb aros", artista4)
    );


    // Afegim els espectacles al circ.
    circ.afegirEspectacle(espectacle1);
    circ.afegirEspectacle(espectacle2);


    // MENU DE L'ESPECTADOR
    int opcio;

    // El bucle do-while repeteix el menú fins que l'usuari selecciona 0.
    do {

        cout << "\n====================================" << endl;
        cout << "          CIRC FANTASIA" << endl;
        cout << "====================================" << endl;

        cout << "1. Consultar espectacles disponibles" << endl;
        cout << "2. Consultar informacio d'un espectacle" << endl;
        cout << "3. Consultar les actuacions" << endl;
        cout << "4. Comprar entrades" << endl;
        cout << "0. Sortir" << endl;

        cout << "\nSelecciona una opcio: ";
        cin >> opcio;

        // El switch executa una acció diferent segons l'opció seleccionada.
        switch (opcio) {

        case 1: {

            // Mostrem tots els espectacles disponibles.
            circ.mostrarEspectacles();

            break;
        }

        case 2: {

            string nomEspectacle;

            cout << "\nIntrodueix el nom de l'espectacle (GranCirc o NitEstrelles): ";
            cin >> nomEspectacle;

            // Cerquem l'espectacle i comprovem si existeix.
            Espectacle* e = circ.cercarEspectacle(nomEspectacle);

            if (e != nullptr) {

                cout << "\n----- INFORMACIO DE L'ESPECTACLE -----" << endl;

                cout << "Nom: " << e->getNom() << endl;
                cout << "Descripcio: " << e->getDescripcio() << endl;
                cout << "Durada: " << e->getDurada() << " minuts" << endl;
                cout << "Data: " << e->getData() << endl;

                cout << "Capacitat: "
                    << e->getCapacitatEntrades() << endl;

                cout << "Entrades venudes: "
                    << e->getEntradesVenudes() << endl;

                cout << "Entrades disponibles: "
                    << e->entradesDisponibles() << endl;
            }
            else {

                cout << "\nNo s'ha trobat aquest espectacle." << endl;
            }

            break;
        }

        case 3: {

            string nomEspectacle;

            cout << "\nIntrodueix el nom de l'espectacle (GranCirc o NitEstrelles): ";
            cin >> nomEspectacle;

            // Cerquem l'espectacle per poder mostrar les seves actuacions.
            Espectacle* e = circ.cercarEspectacle(nomEspectacle);

            if (e != nullptr) {
                e->mostrarActuacions();
            }
            else {
                cout << "\nNo s'ha trobat aquest espectacle." << endl;
            }

            break;
        }

        case 4: {

            string nomEspectacle;
            int edat;
            int quantitat;

            cout << "\nIntrodueix el nom de l'espectacle (GranCirc i NitEstrelles): ";
            cin >> nomEspectacle;

            // Cerquem l'espectacle abans de començar la compra.
            Espectacle* e = circ.cercarEspectacle(nomEspectacle);

            if (e != nullptr) {

                cout << "\nEdat del comprador: ";
                cin >> edat;

                cout << "Quantitat d'entrades: ";
                cin >> quantitat;

                // Intentem realitzar la compra.
                // Si retorna false, mostrem un missatge d'error.
                if (!e->comprarEntrada(edat, quantitat)) {

                    cout << "\nNo s'ha pogut realitzar la compra." << endl;
                    cout << "Comprova les dades o la disponibilitat." << endl;
                }
            }
            else {
                cout << "\nNo s'ha trobat aquest espectacle." << endl;
            }

            break;
        }

        case 0: {

            cout << "\nGracies per visitar el Circ Fantasia!" << endl;

            break;
        }

        default: {

            cout << "\nOpcio incorrecta. Torna-ho a provar." << endl;

            break;
        }

        }

    } while (opcio != 0);


    // Alliberem la memoria dels artistes creats amb new.
    delete artista1;
    delete artista2;
    delete artista3;
    delete artista4;

    return 0;
}