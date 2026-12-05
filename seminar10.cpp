#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include <fstream>
#include <string>
using namespace std;

class Prajitura {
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
#pragma region Constructori
	friend class Student;
	Prajitura():id(contor++) {
		this->denumire = new char[strlen("Tiramisu")+1];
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
	Prajitura(const char*denumire,float pret):id(contor++) {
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
	
	Prajitura(const Prajitura& p):id(contor++) {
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
	Prajitura(const char* denumire, float pret, int cantitate, bool dePost, int nrIngrediente, const string* ingrediente ) :id(contor++) {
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
	~Prajitura();//declarare destructor
	Prajitura& operator=(const Prajitura& P1) {
		if (this != &P1) {

			this->cantitate = P1.cantitate;
			if (this->denumire != NULL)
				delete[]this->denumire;
			this->denumire = new char[strlen(P1.denumire) + 1];
			strcpy(this->denumire, P1.denumire);
			this->dePost = P1.dePost;
			this->pret = P1.pret;
			this->nrIngrediente = P1.nrIngrediente;
			if (this->ingrediente != NULL)
				delete[]this->ingrediente;
			this->ingrediente = new string[this->nrIngrediente];
			for (int i = 0;i < P1.nrIngrediente; i++)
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
	float operator()(float TVA)
	{
		return (this->pret + (TVA * this->pret))/this->cantitate;
	}
	float operator()(int discount)
	{
		return (this->pret - (discount / 100.0)* this->pret)/this->cantitate;
	}
	bool operator==(Prajitura prajitura)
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
	Prajitura &operator-=(const Prajitura &p) {
		if (this->pret > p.pret) {
			this->pret = this->pret - p.pret;
		}
		else {
			this->pret = 0;
		}
		return *this;
	}

	Prajitura operator+=(string ingredient) {
		string* aux = new string[this->nrIngrediente + 1];
		for (int i = 0;i < this->nrIngrediente;i++) {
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
			<< "Denumire:"
			<< p.denumire << ' '
			<< p.pret << ' '
			<< p.cantitate
			<< "DE POST: " << (p.dePost ? "DA" : "NU") << ' '
			<< p.nrIngrediente << '\n';
		
		for (int i = 0; i < p.nrIngrediente; i++)
			os << p.ingrediente[i] << ' ';

		os << '\n';

		return os;
	}

	friend istream& operator>> (istream& is, Prajitura& p) {
		cout << "Introdu denumirea: ";
		char ddenumire[256];
		is >> ddenumire;

		if (p.denumire != NULL)
			delete[] p.denumire;

		p.denumire = new char[strlen(ddenumire) + 1];
		strcpy_s(p.denumire, strlen(ddenumire) + 1, ddenumire);

		cout << "pret, cantitate, de post: ";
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
			<< p.dePost  
			<< p.nrIngrediente << '\n';

		for (int i = 0; i < p.nrIngrediente; i++)
			os << p.ingrediente[i] << endl;

		os << '\n';

		return os;
	}

	friend ifstream& operator>> (ifstream& ifs, Prajitura& p)
	{
		int a;
		ifs >> a;
		char v[20];
		ifs >> v;
		if (p.denumire != NULL)
			delete[]p.denumire;
		p.denumire = new char [strlen(v)+1];
		strcpy(p.denumire, v);
		ifs >> p.pret;
		ifs >> p.cantitate;
		ifs >> p.dePost;
		ifs >> p.nrIngrediente;
		
		if (p.ingrediente != NULL)
			delete[]p.ingrediente;
		p.ingrediente = new string[p.nrIngrediente];
		for (int i = 0; i < p.nrIngrediente; i++) {
			char a[20];
			ifs >> a;
			p.ingrediente[i] = a;
		}
			
		return ifs;
	}
#pragma endregion
	void afisare()
	{
		cout << "Denumire: " << this->denumire << endl;
		cout << "Pret: " << this->pret << endl;
		cout << "Cantitate: " << this->cantitate<< endl;
		cout << "De Post: " << (this->dePost ? "DA" : "NU") << endl;
		cout << "Nr ingrediente: " << this->nrIngrediente << endl;
		cout << "Ingredientele sunt: ";
		for (int i = 0;i < this->nrIngrediente;i++)
		{
			cout << this->ingrediente[i] << "; ";
		}
		cout << endl;

	}
	float costMediuGram() {
		if (this->cantitate == 0) {
			return 0;
		}
		else {
			return this->pret / this->cantitate;
		}
	}

	void modificaDenumire(const char* denumire) {
		delete this->denumire;

		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}
	
	void scriereInFisierBinar(fstream& f)
	{
		int a = strlen(this->denumire);
		f.write((char*)&a, sizeof(a));
		for(int i=0;i<a;i++)
		{
			f.write((char*) &( this->denumire[i]), sizeof(char));
		}
		f.write((char*)&(this->pret), sizeof(this->pret));
		f.write((char*)&(this->cantitate), sizeof(this->cantitate));
		f.write((char*)&(this->dePost), sizeof(this->dePost));
		f.write((char*)&(this->nrIngrediente), sizeof(this->nrIngrediente));
		for(int i=0; i< this->nrIngrediente; i++)
		{
			const char* aux= this->ingrediente[i].c_str();
			int b = strlen(aux);
			f.write((char*)&b, sizeof(b));
			for(int j=0;j<b;j++)
			{
				f.write((char*)&aux[j], sizeof(char));
			}

		}
	}
	void citireDinFisierBinar(fstream& file)
	{
		int a = 0;
		file.read((char*)&a, sizeof(a));
		if (this->denumire != NULL) { delete[] this->denumire;}
		this->denumire = new char[a + 1];
		for (int i = 0;i < a;i++)
		{
			file.read((char*)&this->denumire[i], sizeof(char));
		}
		this->denumire[a] = '\0';
		file.read((char*)&this->pret, sizeof(this->pret));
		file.read((char*)&(this->cantitate), sizeof(this->cantitate));
		file.read((char*)&(this->dePost), sizeof(this->dePost));
		file.read((char*)&(this->nrIngrediente), sizeof(this->nrIngrediente));
		if (this->ingrediente != NULL) {
			delete[] this->ingrediente;
		}
		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0;i < this->nrIngrediente;i++)
		{
			int b = 0;
			file.read((char*)&b, sizeof(b));
			 char* aux = new char[b + 1];
			for (int j = 0;j < b;j++)
			{
				file.read((char*)&aux[j], sizeof(char));

			}
			aux[b] = '\0';
			this->ingrediente[i] = aux;
		}



	}


};
int Prajitura::contor = 100;

Prajitura::~Prajitura() {//implementare destructor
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
	Student(string nume, Prajitura p) {
		this->nume = nume;
		this->prajitura = p;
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
	void setPrajitura(Prajitura p) {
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
	PrajituraFaraZahar(): Prajitura("Prajitura fara Zahar", 10)
	{
		this->rawVegan = true;
		this->kcal = 150;
	}
	PrajituraFaraZahar(float kiloCalorii, bool rawVegan) :Prajitura()
	{
		this->rawVegan = rawVegan;
		this->kcal = kiloCalorii;
	}
	PrajituraFaraZahar(float kiloCalorii, bool rawVegan, const char* denumire, float pret, int cantitate, bool dePost, int nrIngrediente, const string* ingrediente) :Prajitura(denumire, pret, cantitate, dePost, nrIngrediente, ingrediente)
	{
		this->rawVegan = rawVegan;
		this->kcal = kiloCalorii;
	}
	PrajituraFaraZahar(const PrajituraFaraZahar& pfz): Prajitura(pfz)
	{
		this->rawVegan = pfz.rawVegan;
		this->kcal = pfz.kcal;
	}
	PrajituraFaraZahar operator=(const PrajituraFaraZahar& pfz)
	{
		if (this != &pfz)
		{
			(Prajitura)*this = (Prajitura)pfz;
			this->rawVegan = pfz.rawVegan;
			this->kcal = pfz.kcal;
		}
		return *this;
	}
	PrajituraFaraZahar operator=(const Prajitura& p)
	{
		(Prajitura)*this = (Prajitura)p;
		this->rawVegan = 0;
		this->kcal = 0;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const PrajituraFaraZahar& pfz) {
		os << (Prajitura)pfz;

		os
			<< "Raw Vegan: " << (pfz.rawVegan ? "DA " : "NU ")
			<< pfz.kcal;

		os << '\n';

		return os;
	}

	friend istream& operator>>(istream& is, PrajituraFaraZahar& pfz) {
//gresit
		operator>>(is, (Prajitura&)pfz);
				
		is >> pfz.rawVegan >> pfz.kcal;

		return is;
	}

	~PrajituraFaraZahar()
	{}

};
void scriePrajituraInFisierBinar(const char* fileName, Prajitura p)
{
	fstream file(fileName, ios::binary | ios::out);
	p.scriereInFisierBinar(file);
	file.close();
}

void main() {
	Prajitura p;	
	//Prajitura p1("savarina", 10, 200, 1, 2, new string[2]{"zahar", "frisca"});
	////fstream file("fisier.txt", ios::binary | ios::out);
	////p1.scriereInFisierBinar(file);
	//scriePrajituraInFisierBinar("fisier.txt", p1);
	////file.close();
	

	fstream file("fisier.txt", ios::binary | ios::in);
	p.citireDinFisierBinar(file);
	cout << p;
	
}