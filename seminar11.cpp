#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>   // CORECTAT: necesar pentru strlen / strcpy / strcmp
#include <stdexcept> // CORECTAT: pentru throw in operator[]
using namespace std;

class Desert
{
public:
	virtual float costMediuGram() = 0;
	virtual void afisareDescriere() = 0;
	virtual ~Desert() {} // CORECTAT: destructor virtual (stergem obiecte derivate prin pointer de baza)
};

class Prajitura : public Desert { // CORECTAT: era "Prajitur"
private:
	char* denumire;
	float pret;
	int cantitate;
	bool dePost;
	int nrIngrediente;
	string* ingrediente;
	const int id;
	static int contor;
public:
	friend class Student;
#pragma region Constructori
	Prajitura() :id(contor++) {
		this->denumire = new char[strlen("Tiramisu") + 1];
		strcpy(denumire, "Tiramisu");
		this->pret = 15;
		this->cantitate = 250;
		this->dePost = true;
		this->nrIngrediente = 3;
		this->ingrediente = new string[this->nrIngrediente];
		this->ingrediente[0] = "piscoturi";
		this->ingrediente[1] = "vanilie";
		this->ingrediente[2] = "cafea";
	}
	Prajitura(const char* denumire, float pret) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->cantitate = 250;
		this->dePost = true;
		this->nrIngrediente = 3;
		this->ingrediente = new string[this->nrIngrediente];
		this->ingrediente[0] = "piscoturi";
		this->ingrediente[1] = "vanilie";
		this->ingrediente[2] = "cafea";
	}

	Prajitura(const Prajitura& p) :id(contor++) {
		this->denumire = new char[strlen(p.denumire) + 1];
		strcpy(this->denumire, p.denumire);

		this->pret = p.pret;
		this->cantitate = p.cantitate;
		this->dePost = p.dePost;
		this->nrIngrediente = p.nrIngrediente;

		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0; i < this->nrIngrediente; i++) {
			this->ingrediente[i] = p.ingrediente[i];
		}
	}
	Prajitura(const char* denumire, float pret, int cantitate, bool dePost, int nrIngrediente, const string* ingrediente) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->cantitate = cantitate;
		this->dePost = dePost;
		this->nrIngrediente = nrIngrediente;
		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0; i < nrIngrediente; i++)
		{
			this->ingrediente[i] = ingrediente[i];
		}
	}
	~Prajitura(); // declarare destructor (e virtual automat, din Desert)

	Prajitura& operator=(const Prajitura& P1) {
		if (this != &P1) {
			this->cantitate = P1.cantitate;
			if (this->denumire != NULL)
				delete[] this->denumire;
			this->denumire = new char[strlen(P1.denumire) + 1];
			strcpy(this->denumire, P1.denumire);
			this->dePost = P1.dePost;
			this->pret = P1.pret;
			this->nrIngrediente = P1.nrIngrediente;
			if (this->ingrediente != NULL)
				delete[] this->ingrediente;
			this->ingrediente = new string[this->nrIngrediente];
			for (int i = 0; i < P1.nrIngrediente; i++)
				this->ingrediente[i] = P1.ingrediente[i];
		}
		return *this;
	}
#pragma endregion

#pragma region geteri si seteri
	int getCantitate() {
		return this->cantitate;
	}
	int getNrIngrediente() {
		return this->nrIngrediente;
	}
	float getPret() {
		return this->pret;
	}
	static int getContor() {
		return contor;
	}
#pragma endregion

#pragma region operatori
	Prajitura operator+(const Prajitura& p) {
		Prajitura result = *this;
		result.pret = this->pret + p.pret;
		result.cantitate = this->cantitate + p.cantitate;
		return result;
	}
	string& operator[](int pozitie)
	{
		if (pozitie >= 0 && pozitie < this->nrIngrediente)
			return this->ingrediente[pozitie];
		// CORECTAT: functia nu returna nimic pe ramura asta (comportament nedefinit)
		throw out_of_range("Pozitie invalida");
	}
	explicit operator float()
	{
		return this->pret;
	}
	explicit operator int()
	{
		return this->cantitate;
	}
	float operator()()
	{
		return this->costMediuGram();
	}
	// Atentie: p(0.19) ar fi ambiguu (double -> float sau int). Apeleaza cu p(0.19f) sau p(10).
	float operator()(float TVA)
	{
		return (this->pret + (TVA * this->pret)) / this->cantitate;
	}
	float operator()(int discount)
	{
		return (this->pret - (discount / 100.0f) * this->pret) / this->cantitate;
	}
	bool operator==(const Prajitura& prajitura) // CORECTAT: const& (prin valoare se crea o copie si crestea contorul)
	{
		if (strcmp(this->denumire, prajitura.denumire) != 0)
			return false;
		if (this->cantitate != prajitura.cantitate)
			return false;
		if (this->dePost != prajitura.dePost)
			return false;
		if (this->nrIngrediente != prajitura.nrIngrediente)
			return false;
		return true;
	}
	Prajitura& operator-=(const Prajitura& p) {
		if (this->pret > p.pret) {
			this->pret = this->pret - p.pret;
		}
		else {
			this->pret = 0;
		}
		return *this;
	}

	Prajitura& operator+=(const string& ingredient) { // CORECTAT: returneaza referinta, nu copie
		string* aux = new string[this->nrIngrediente + 1];
		for (int i = 0; i < this->nrIngrediente; i++) {
			aux[i] = this->ingrediente[i];
		}
		aux[this->nrIngrediente] = ingredient;
		delete[] this->ingrediente;
		this->ingrediente = aux;
		this->nrIngrediente++;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const Prajitura& p) {
		os
			<< p.id << ' '
			<< "Denumire: " << p.denumire << ' '
			<< p.pret << ' '
			<< p.cantitate << ' ' // CORECTAT: lipsea spatiul
			<< "DE POST: " << (p.dePost ? "DA" : "NU") << ' '
			<< p.nrIngrediente << '\n';

		for (int i = 0; i < p.nrIngrediente; i++)
			os << p.ingrediente[i] << ' ';

		os << '\n';
		return os;
	}

	friend istream& operator>>(istream& is, Prajitura& p) {
		cout << "Introdu denumirea: ";
		string ddenumire; // CORECTAT: string in loc de char[256] (fara depasire de buffer)
		is >> ddenumire;

		if (p.denumire != NULL)
			delete[] p.denumire;
		p.denumire = new char[ddenumire.length() + 1];
		strcpy(p.denumire, ddenumire.c_str()); // CORECTAT: strcpy_s exista doar pe Visual Studio

		cout << "pret, cantitate, de post (1/0): ";
		is >> p.pret >> p.cantitate >> p.dePost;
		cout << "nr ingrediente: ";
		is >> p.nrIngrediente;

		if (p.ingrediente != NULL)
			delete[] p.ingrediente;
		p.ingrediente = new string[p.nrIngrediente];
		cout << "lista ingredientelor: ";
		for (int i = 0; i < p.nrIngrediente; i++) {
			is >> p.ingrediente[i];
		}
		return is;
	}

	friend ofstream& operator<<(ofstream& os, const Prajitura& p) {
		os
			<< p.id << endl
			<< p.denumire << endl
			<< p.pret << endl
			<< p.cantitate << endl
			<< p.dePost << endl // CORECTAT: lipsea endl -> dePost si nrIngrediente se lipeau (ex: "13")
			<< p.nrIngrediente << endl;

		for (int i = 0; i < p.nrIngrediente; i++)
			os << p.ingrediente[i] << endl;

		return os;
	}

	friend ifstream& operator>>(ifstream& ifs, Prajitura& p)
	{
		int idCitit; // id-ul e const, il citim doar ca sa trecem peste el
		ifs >> idCitit;

		string v; // CORECTAT: char v[20] era prea mic; getline citeste si denumiri cu spatii
		ifs >> ws;
		getline(ifs, v);
		if (p.denumire != NULL)
			delete[] p.denumire;
		p.denumire = new char[v.length() + 1];
		strcpy(p.denumire, v.c_str());

		ifs >> p.pret;
		ifs >> p.cantitate;
		ifs >> p.dePost;
		ifs >> p.nrIngrediente;

		if (p.ingrediente != NULL)
			delete[] p.ingrediente;
		p.ingrediente = new string[p.nrIngrediente];
		for (int i = 0; i < p.nrIngrediente; i++) {
			ifs >> ws;
			getline(ifs, p.ingrediente[i]);
		}
		return ifs;
	}
#pragma endregion

	void afisareDescriere() override
	{
		cout << "Denumire: " << this->denumire << endl;
		cout << "Pret: " << this->pret << endl;
		cout << "Cantitate: " << this->cantitate << endl;
		cout << "De Post: " << (this->dePost ? "DA" : "NU") << endl;
		cout << "Nr ingrediente: " << this->nrIngrediente << endl;
		cout << "Ingredientele sunt: ";
		for (int i = 0; i < this->nrIngrediente; i++)
		{
			cout << this->ingrediente[i] << "; ";
		}
		cout << endl;
	}

	float costMediuGram() override {
		if (this->cantitate == 0) {
			return 0;
		}
		else {
			return this->pret / this->cantitate;
		}
	}

	void modificaDenumire(const char* denumire) {
		delete[] this->denumire; // CORECTAT: delete[] pentru vector (era delete)
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}

	void scriereInFisierBinar(fstream& f)
	{
		int a = strlen(this->denumire);
		f.write((char*)&a, sizeof(a));
		f.write(this->denumire, a);
		f.write((char*)&(this->pret), sizeof(this->pret));
		f.write((char*)&(this->cantitate), sizeof(this->cantitate));
		f.write((char*)&(this->dePost), sizeof(this->dePost));
		f.write((char*)&(this->nrIngrediente), sizeof(this->nrIngrediente));
		for (int i = 0; i < this->nrIngrediente; i++)
		{
			int b = this->ingrediente[i].length();
			f.write((char*)&b, sizeof(b));
			f.write(this->ingrediente[i].c_str(), b);
		}
	}

	void citireDinFisierBinar(fstream& file)
	{
		int a = 0;
		file.read((char*)&a, sizeof(a));
		if (this->denumire != NULL) { delete[] this->denumire; }
		this->denumire = new char[a + 1];
		file.read(this->denumire, a);
		this->denumire[a] = '\0';
		file.read((char*)&this->pret, sizeof(this->pret));
		file.read((char*)&(this->cantitate), sizeof(this->cantitate));
		file.read((char*)&(this->dePost), sizeof(this->dePost));
		file.read((char*)&(this->nrIngrediente), sizeof(this->nrIngrediente));
		if (this->ingrediente != NULL) {
			delete[] this->ingrediente;
		}
		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0; i < this->nrIngrediente; i++)
		{
			int b = 0;
			file.read((char*)&b, sizeof(b));
			char* aux = new char[b + 1];
			file.read(aux, b);
			aux[b] = '\0';
			this->ingrediente[i] = aux;
			delete[] aux; // CORECTAT: memory leak
		}
	}
};
int Prajitura::contor = 100;

Prajitura::~Prajitura() { // implementare destructor
	delete[] this->denumire;
	delete[] this->ingrediente;
}

float calculeazaCantitateTotala(Prajitura* prajituri, int nr_prajituri) {
	float greutate = 0;
	for (int p = 0; p < nr_prajituri; p++)
		greutate += prajituri[p].getCantitate();
	return greutate;
}
float calculeazaPretPerIngredient(Prajitura p) {
	if (p.getNrIngrediente() != 0)
		return p.getPret() / p.getNrIngrediente();
	return 0;
}

class Student {
private:
	string nume;
	Prajitura prajitura;
public:
	Student() {
		this->nume = "Andrei";
	}
	Student(string nume, const Prajitura& p) : prajitura(p) {
		this->nume = nume;
	}
	string getNume() {
		return this->nume;
	}
	Prajitura getPrajitura() {
		return this->prajitura;
	}
	void setNume(string nume) {
		this->nume = nume;
	}
	void setPrajitura(const Prajitura& p) {
		this->prajitura = p;
	}
	float calculeazaNrTotalCalorii(float caloriiPerGram) {
		float nrTotal = caloriiPerGram * this->prajitura.getCantitate();
		return nrTotal;
	}
	void afiseazaMasa() {
		cout << this->nume << " mananca prajitura " << this->prajitura.denumire << endl;
	}

	friend ostream& operator<<(ostream& os, const Student& stud) {
		os << stud.nume << '\n';
		os << stud.prajitura << '\n';
		return os;
	}
};

class PrajituraFaraZahar : public Prajitura {
private:
	bool rawVegan;
	float kcal;
public:
	PrajituraFaraZahar() : Prajitura("Prajitura fara Zahar", 10)
	{
		this->rawVegan = true;
		this->kcal = 150;
	}
	PrajituraFaraZahar(float kiloCalorii, bool rawVegan) :Prajitura()
	{
		this->rawVegan = rawVegan;
		this->kcal = kiloCalorii;
	}
	PrajituraFaraZahar(float kiloCalorii, bool rawVegan, const char* denumire, float pret, int cantitate, bool dePost, int nrIngrediente, const string* ingrediente)
		:Prajitura(denumire, pret, cantitate, dePost, nrIngrediente, ingrediente)
	{
		this->rawVegan = rawVegan;
		this->kcal = kiloCalorii;
	}
	PrajituraFaraZahar(const PrajituraFaraZahar& pfz) : Prajitura(pfz)
	{
		this->rawVegan = pfz.rawVegan;
		this->kcal = pfz.kcal;
	}

	float costMediuGram() override {
		if (this->getCantitate() == 0) {
			return 0;
		}
		else {
			return (this->getPret() + 0.1f * this->kcal) / this->getCantitate();
		}
	}

	// CORECTAT: "(Prajitura)*this = (Prajitura)pfz;" atribuia unei COPII temporare,
	// partea de baza a lui *this ramanea neschimbata. Se apeleaza operator= din baza.
	PrajituraFaraZahar& operator=(const PrajituraFaraZahar& pfz)
	{
		if (this != &pfz)
		{
			Prajitura::operator=(pfz);
			this->rawVegan = pfz.rawVegan;
			this->kcal = pfz.kcal;
		}
		return *this;
	}
	PrajituraFaraZahar& operator=(const Prajitura& p)
	{
		Prajitura::operator=(p);
		this->rawVegan = false;
		this->kcal = 0;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const PrajituraFaraZahar& pfz) {
		// CORECTAT: (Prajitura)pfz facea o copie (si crestea contorul); cast la referinta
		os << static_cast<const Prajitura&>(pfz);
		os << "Raw Vegan: " << (pfz.rawVegan ? "DA " : "NU ") << pfz.kcal << '\n';
		return os;
	}

	// ADAUGAT: fara aceste doua, "fisier << pfz" era ambiguu intre operatorii din Prajitura
	friend ofstream& operator<<(ofstream& ofs, const PrajituraFaraZahar& pfz) {
		ofs << static_cast<const Prajitura&>(pfz);
		ofs << pfz.rawVegan << endl << pfz.kcal << endl;
		return ofs;
	}
	friend ifstream& operator>>(ifstream& ifs, PrajituraFaraZahar& pfz) {
		ifs >> static_cast<Prajitura&>(pfz);
		ifs >> pfz.rawVegan >> pfz.kcal;
		return ifs;
	}

	friend istream& operator>>(istream& is, PrajituraFaraZahar& pfz) {
		is >> static_cast<Prajitura&>(pfz); // CORECTAT: citeste partea de baza
		cout << "raw vegan (1/0), kcal: ";
		is >> pfz.rawVegan >> pfz.kcal;
		return is;
	}

	~PrajituraFaraZahar() {}
};

void scriePrajituraInFisierBinar(const char* fileName, Prajitura& p)
{
	fstream file(fileName, ios::binary | ios::out);
	p.scriereInFisierBinar(file);
	file.close();
}

void afisarePret(Prajitura* p)
{
	cout << p->costMediuGram() << endl;
}

class PrajituraVegana : public Prajitura // CORECTAT: lipsea "public" (mostenirea era privata)
{
private:
	float reducere;
public:
	PrajituraVegana(float r) : Prajitura(), reducere(r) // CORECTAT: ordinea din lista de initializare
	{
	}
	float costMediuGram() override {
		if (this->getCantitate() > 0) {
			return this->getPret();
		}
		else {
			return 0;
		}
	}
};

class Cofetarie {
	int nrPrajituri;
	Desert** prajituri;

public:
	Cofetarie()
	{
		this->nrPrajituri = 0;
		this->prajituri = NULL;
	}
	Cofetarie(int nr, Desert** prajituri)
	{
		this->nrPrajituri = nr;
		this->prajituri = new Desert * [nr];
		for (int i = 0; i < nr; i++)
		{
			this->prajituri[i] = prajituri[i];
		}
	}
	// CORECTAT: regula celor 3 (vectorul de pointeri e alocat dinamic)
	Cofetarie(const Cofetarie& c)
	{
		this->nrPrajituri = c.nrPrajituri;
		this->prajituri = NULL;
		if (c.prajituri != NULL) {
			this->prajituri = new Desert * [c.nrPrajituri];
			for (int i = 0; i < c.nrPrajituri; i++)
				this->prajituri[i] = c.prajituri[i];
		}
	}
	Cofetarie& operator=(const Cofetarie& c)
	{
		if (this != &c) {
			delete[] this->prajituri;
			this->nrPrajituri = c.nrPrajituri;
			this->prajituri = NULL;
			if (c.prajituri != NULL) {
				this->prajituri = new Desert * [c.nrPrajituri];
				for (int i = 0; i < c.nrPrajituri; i++)
					this->prajituri[i] = c.prajituri[i];
			}
		}
		return *this;
	}
	~Cofetarie()
	{
		delete[] this->prajituri; // stergem doar vectorul; obiectele sunt sterse in main
	}

	void listaPrajituri()
	{
		cout << this->nrPrajituri << endl;
		for (int i = 0; i < this->nrPrajituri; i++)
		{
			this->prajituri[i]->afisareDescriere();
		}
	}
};

int main() { // CORECTAT: main trebuie sa returneze int
	// CORECTAT: "new string[2]{...}" nu era sters niciodata (constructorul face copie) -> vectori locali
	string ingr1[] = { "faina", "apa" };
	string ingr2[] = { "faina", "apa", "ou" };

	Prajitura* p1 = new Prajitura("ecler", 40, 100, true, 2, ingr1);
	Prajitura* p2 = new PrajituraFaraZahar(400, true, "savarina", 40, 100, false, 3, ingr2);

	cout << "pret per gram: " << p1->costMediuGram() << endl;
	cout << "pret per gram: " << p2->costMediuGram() << endl; // apel virtual -> varianta din PrajituraFaraZahar

	Desert* p = new Prajitura; // CORECTAT: lipsea "="

	Desert* lista[] = { p1, p2, p };
	Cofetarie c(3, lista);
	c.listaPrajituri();

	delete p1;
	delete p2;
	delete p;
	return 0;
}
