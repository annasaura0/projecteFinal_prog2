#include <iostream>
#include <string>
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

