#include <iostream>
#include <string>
#include <vector> //afegeixo biblioteca vector per poder utilitzarlos en les classes Espectacle i Circ
using namespace std;

class Artista {
private:
	string nom;
	int edat;
	int id;
public:
	
	Artista(string n, int e, int i) : nom(n), edat(e), id(i) {};
	
	virtual void executarActuacio() const = 0;
	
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

class Pallasso : public Artista{
private:
	string tipusPallasso;
public:
	Pallasso(string n, int e, int i, string tP) : Artista(n, e, i), tipusPallasso(tP){};

	string getTipusPallasso() const {
		return tipusPallasso;
	}
	
	void executarActuacio() const override {
		
		//escriure l'actuacio

	}

};

class Malabarista : public Artista {
private:
	string objectesMalabars;

public:
	Malabarista(string n, int e, int i, string oM) : Artista(n, e, i), objectesMalabars(oM) {};

	string getObjectesMalabars() const {
		return objectesMalabars;
	}

	void executarActuacio() const override {

		//escriure l'actuacio

	}

};

class Actuacio {
private:
	string nom;
	Artista& artista;

public:
	Actuacio(string n, Artista& a) : nom(n), artista(a){}

	//geters?
};

class Entrada {
private:
    string dia;
    float preu;
    int edatUsuari;
    int quantitatEntrades;
    int maxEntrades;

public:
    Entrada(string d, int anys) : dia(d), edatUsuari(anys) {
		//inicialitzar preu i maxEntrades segons el dia i l'edat de l'usuari
       
    }

    void comprarEntrada(string dia, int anys, int q) {
		//comprovar si hi ha entrades disponibles i si l'edat de l'usuari és suficient per comprar-les
    }

    float getPreu() const {
        return preu;
    }

    int entradesDisponibles() const {
       //retornar entrades disponibles
        return 0;
    }

    int entradesVenudes() const {
       //retornar entrades venudes
        return quantitatEntrades;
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
