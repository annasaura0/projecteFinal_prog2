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
	virtual ~Artista(){}
	
	// indiquem aquest metode com a "const" perquè només llegeix dades, no les modifica.
	// = 0 impedeix que la classe Artista es pugui instanciar directament i s'hagi de programar a partir de les classes filles.
	virtual void executarActuacio() const = 0;
	
	// GETTERS, mètodes que només llegeixen dades, no les modifica.
	string getNom() const {
		return nom;
	}
	
	int getEdat() const {
		return edat;
	}
	
	int getId() const {
		return id;
	}

};


// CLASSE DERIVADA PALLASSO
// HERÈNCIA D'ARTISTA
class Pallasso : public Artista{
private:
	// Atribut específic, per exemple: humor, terror, vagabund
	string tipusPallasso;
public:
	//CONSTRUCTOR
	Pallasso(string n, int e, int i, string tP) : Artista(n, e, i), tipusPallasso(tP){};

	//GETTER
	string getTipusPallasso() const {
		return tipusPallasso;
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
	//CONSTRUCTOR
	Malabarista(string n, int e, int i, string oM) : Artista(n, e, i), objectesMalabars(oM) {};

	//Getter
	string getObjectesMalabars() const {
		return objectesMalabars;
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

class Actuacio {
private:
	string nom;
	//EXPLICAR PQ PUNTER!!!!!!!!!!!!!!!!!!!!!
	Artista* artista;

public:
	Actuacio(string n, Artista* a) : nom(n), artista(a){}

	//Getter
	string getNom() const {
		return nom;
	}
	Artista* getArtista() const {
		return artista;
	}

	void executar() const {
		cout << "Actuacio: " << nom << endl;
	}
};

class Entrada {
private:
	int idEntrada;
	int edatComprador;
	int quantitatEntrades;
	float preuTotal;

public:
   // CONSTRUCTOR
	Entrada(int id, int edat, int q, float p) : idEntrada(id), edatComprador(edat), quantitatEntrades(q), preuTotal(p){
	
    }

	//GETTERS
	int getId() const{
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
	//mètode que mostra un resum de la compra
	void mostrarEntrada() const {
		cout << " ENTRADA: " << idEntrada << endl;
		cout << " Edat del comprador: " << edatComprador << endl;
		cout << " Quantitat entrades" << quantitatEntrades << endl;
		cout << "Preu total: " << preuTotal << " €" << endl;

	}

};

class Espectacle {
private:
    string nom;
    vector<Actuacio> actuacions; 
    bool disponible;

public:
    Espectacle(string n) : nom(n), disponible(true) {}
	
	//geters
    string getNom() const {
        return nom;
    }

    bool getDisponibilitat() const {
        return disponible;
		//retornar si l'espectacle està disponible o no
    }

    void comprarEntrada(Entrada e) {
       //afegir l'entrada a l'espectacle
    }
};

class Circ {
private:
    string nom;
    vector<Espectacle> espectacles; // Composició 1 : n
	vector<Artista*> artistes;      // Agregació 1 : n (punters perquè Artista és abstracta i externa al Circ)

public:
    Circ(string n) : nom(n) {}

    string getNom() const {
        return nom;
    }
};
