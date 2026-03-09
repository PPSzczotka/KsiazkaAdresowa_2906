#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <string>
#include <fstream>

using namespace std;

string wczytajLinie()
{
    string wejscie;
    getline(cin, wejscie);
    return wejscie;
}
struct Adresat
{
    int id = 0;
    string imie = "", nazwisko = "", numerTelefonu = "", email = "", adres = "";
};

    int idUzytkownia ( const vector<Adresat> &adresaci)
{
    int ostatnieId = 0;
    for (const Adresat &noweId : adresaci)
    {
        if (noweId.id>ostatnieId)
        ostatnieId = noweId.id;
    }
    return ostatnieId +1;
}
void dodajAdresata(vector<Adresat> &adresaci)
{
    Adresat adresat;

    adresat.id = idUzytkownia(adresaci);

    cout << "Podaj imie: "<< endl;
    adresat.imie = wczytajLinie();

    cout << "Podaj nazwisko: "<< endl;
    adresat.nazwisko = wczytajLinie();

    cout << "Podaj numer telefonu: " << endl;
    adresat.numerTelefonu = wczytajLinie();

    cout << "Podaj adres zamieszkania: " << endl;
    adresat.adres = wczytajLinie();

    cout << "Podaj adres email: " << endl;
    adresat.email = wczytajLinie();

    adresaci.push_back(adresat);
}

void szukajAdresata (vector<Adresat> &adresaci)
{
    string szukanyAdresat;
    bool czyZnaleziono = false;
    char opcja;
    cout << "Wyszukaj znajomego po :" << endl;
    cout << "1. Imieniu" << endl;
    cout << "2. Nazwisku" << endl;
    cin>> opcja;
    cin.ignore();

    cout << "Szukany adresat: " ;
    getline (cin, szukanyAdresat);
    for ( const auto &adresat : adresaci)
    {
        if (( opcja == '1' && adresat.imie == szukanyAdresat )||
                (opcja == '2' && adresat.nazwisko == szukanyAdresat))
        {
            cout << adresat.id <<"|"<< adresat.imie <<"|"<< adresat.nazwisko<<"|" << adresat.numerTelefonu <<"|"<< adresat.adres<< "|"<<adresat.email << endl;

            czyZnaleziono = true;
        }
    }
    if (!czyZnaleziono)

        cout << " Nie znaleziono wyszukiwanej osoby"<< endl;

    system("pause");
}

void wyswietlAdresatow (vector<Adresat> &adresaci)
{
    for (Adresat &adresat : adresaci)
    {
        cout << adresat.id <<"|" << adresat.imie <<"|"<< adresat.nazwisko<<"|" << adresat.numerTelefonu <<"|"<< adresat.adres<< "|"<<adresat.email << endl;
    }
    system("pause");
}
 void edytujAdresata (vector<Adresat> &adresaci)
 {
    int id;
    cout << "Podaj ID adresata do edycji"<< endl;
    cin >> id;
    cin.ignore();

    for (Adresat &adresat : adresaci)
    {
        if(adresat.id == id)
        {
            char wybor;
            cout << "Co chcesz edytowac"<< endl;
            cout << "1. Imie"<< endl;
            cout<< "2. Nazwisko"<< endl;
            cout<< "3. Numer telefonu"<< endl;
            cout<< "4. Adres"<< endl;
            cout<< "5. Email"<< endl;
            cin>> wybor;
            cin.ignore();

            cout << "Podaj nowe dane" << endl;
            switch (wybor)
            {
            case '1':
                adresat.imie = wczytajLinie();
                break;
                case '2':
                adresat.nazwisko = wczytajLinie();
                break;
                case '3':
                adresat.numerTelefonu = wczytajLinie();
                break;
                case '4':
                adresat.adres = wczytajLinie();
                break;
                case '5':
                adresat.email = wczytajLinie();
                break;
                default:
                cout << "Nieprawidlowy wybor" << endl;

            }
            cout << "Dane zostaly zaktualizowane" << endl;
            system("pause");
            return;
        }
    }
    cout << "Nie znaleziono adresata" << endl;
    system("pause");
 }

 void usunAdresata (vector<Adresat>&adresaci)
 {
    int id;
    cout << "Podaj ID adresata do usuniecia"<< endl;
    cin >> id;
    cin.ignore();

    for (vector<Adresat> :: iterator usun = adresaci.begin(); usun != adresaci.end(); usun++)
    {
        if (usun -> id == id)
        {
            char potwierdzenie;
            cout << "Czy napewno usunac adresata? t/n : " ;
            cin>> potwierdzenie;
            cin.ignore();
            if (potwierdzenie == 't' || potwierdzenie == 'T')
            {
                adresaci.erase(usun);
                cout << "Adresat zostal usuniety" << endl;
            }
            else
            {
                cout << "Anulowano usuwanie" << endl;
            }
            system("pause");
            return;
        }
    }
    cout << "Nie znaleziono adresata!" << endl;
    system("pause");
 }
 void zapiszDoPliku (vector<Adresat> &adresaci)
{
ofstream plik("ksiazka.txt");

    for (const Adresat &adresat: adresaci)
    {
        plik << adresat.id<< "|"
        <<adresat.imie<< "|"
        <<adresat.nazwisko<< "|"
        <<adresat.numerTelefonu<< "|"
        <<adresat.adres<< "|"
       << adresat.email << endl;
    }
    plik.close();
}
void wczytajZPliku (vector<Adresat> &adresaci)
{
    fstream plik;
    plik.open("ksiazka.txt", ios::in);
    if (plik.good()== false)
    return;
    string linia;
    while (getline(plik, linia))
    {
        stringstream ss(linia);
        string pole;
        Adresat adresat;

        getline(ss, pole, '|');
        adresat.id = stoi(pole);
        getline(ss, adresat.imie, '|');
        getline(ss, adresat.nazwisko, '|');
        getline(ss, adresat.numerTelefonu, '|');
        getline(ss, adresat.adres, '|');
        getline(ss, adresat.email, '|');

        adresaci.push_back(adresat);
    }
    plik.close();
}
int main()
{
    vector<Adresat>adresaci;

    wczytajZPliku(adresaci);
    char wybor;

    while (1)
    {
        system("cls");
        cout << "1. Dodaj do ksiazki adresowej" << endl;
        cout << "2. Szukaj adresata" << endl;
        cout << "3. Wyswietl wszystkich adresatow" << endl;
        cout << "4. Edytuj adresata" << endl;
        cout << "5. Usun adresata" << endl;
        cout <<"9. Wyjdz z programu" << endl;
        cin >> wybor;
        cin.ignore();

        if ( wybor == '1')
        {
            dodajAdresata(adresaci);
            zapiszDoPliku(adresaci);
        }
        else if ( wybor == '2')
        {
            szukajAdresata(adresaci);
        }
        else if ( wybor == '3')
        {
            wyswietlAdresatow (adresaci);
        }
        else if ( wybor == '4')
        {
            edytujAdresata(adresaci);
            zapiszDoPliku(adresaci);
        }
        else if ( wybor == '5')
        {
            usunAdresata(adresaci);
            zapiszDoPliku(adresaci);
        }
        else if ( wybor == '9')
        {
            exit (0);
        }
    }
    return 0;
}

