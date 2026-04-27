/*
Meno a priezvisko: Adrián Lutišan


POKYNY:
(1)  Implementujte funkcie tak, aby splnali popis pri ich deklaraciach.
(2)  Cela implementacia musi byt v tomto jednom subore.
(3)  Odovzdajte len tento zdrojovy subor (s vypracovanymi rieseniami).
(4)  Program musi byt kompilovatelny.
(5)  Globalne a staticke premenne su zakazane.
(6)  V ziadnom pripade nemente deklaracie funkcii, ktore mate za ulohu naprogramovat
     (nemente nazvy, navratove hodnoty, ani typ a pocet parametrov v zadanych funkciach).
     Nemente implementacie zadanych datovych typov, ani implementacie hotovych pomocnych funkcii
     (ak nie je v zadani ulohy uvedene inak).
(7)  V pripade potreby mozete kod doplnit o dalsie pomocne funkcie alebo datove typy.
(8)  Vase riesenie otestujte (vo funkcii 'main' a pomocou doplnenych pomocnych funkcii alebo datovych typov).
     Testovaci kod ale nebude hodnoteny.
(9)  Funkcia 'main' musi byt v zdrojovom kode posledna.
*/



#include <iostream>
#include <iomanip>
#include <cassert>
#include <list>
#include <map>
#include <queue>
#include <stack>
#include <set>
#include <deque>
#include <algorithm>
#include <limits>
#include <sstream>
#include <cctype>


using namespace std;


//-------------------------------------------------------------------------------------------------
// 1. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Upravte definiciu metody 'T::met()' tak, aby informovala, ze metoda nemeni stav objektu.


    Pre kontrolu odkomentujte riadok v testovacej funkcii. Odkomentovany riadok musi byt kompilovatelny.
*/


class T {
public:
    void met() const {}
};


void testUloha1() {
    cout << "----- 1. uloha (metoda nemeni stav objektu) ------------------------------------" << endl;
    const T o;
    o.met(); 
}


//-------------------------------------------------------------------------------------------------
// 2. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Upravte definiciiu konstruktora tak, aby bol konverznym konstruktorom.


    Zakomentovane riadky v testovacom kode musia byt kompilovatelne.
*/


class Number {
private:
    int number;
public:
    Number(int value) : number(value){
    }
    int getValue() const {
        return number;
    }
};


void fun(Number n) {
    cout << n.getValue() << endl;
}


void testUloha2() {
    cout << "----- 2. uloha (konverzny konstruktor) -----------------------------------------" << endl;


    Number a = 10; 
    cout << a.getValue() << endl;


    fun(20); 
}


//-------------------------------------------------------------------------------------------------
// 3. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Vytvorte triedu 'B', ktora je podtriedou triedy 'A'.
    Upravte definiciu metody 'A::met()' a definujte metodu 'B::met()' tak,
    aby bol testovaci kod po odkomentovani uspesne vykonany (aby bola vzdy volana spravna metoda).
*/


class A {
public:
    virtual char met() const {
        return 'a';
    }
    virtual ~A() {}
};


class B : public A {
public:
    char met() const override {
        return 'b';
    }
};


void testUloha3() {
    cout << "----- 3. uloha (volanie spravnej metody) ---------------------------------------" << endl;


    A a;
    B b;


    A *pa  = &a;
    A *pab = &b;
    B* pb  = &b;


    assert(pa->met()  == 'a'); 
    assert(pab->met() == 'b'); 
    assert(pb->met()  == 'b'); 
}


//-------------------------------------------------------------------------------------------------
// 4. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Upravte definicie destruktorov tried 'C' a 'D' tak, aby sa v testovacej funkcii zavolal spravny destruktor.
    Testovacia funkcia musi namiesto:
        C::~C()
    po uprave vypisat:
        D::~D()
        C::~C()
*/


class C {
public:
    virtual ~C() {
        cout << "C::~C()" << endl;
    }
};


class D : public C {
public:
    ~D() {
        cout << "D::~D()" << endl;
    }
};


void testUloha4() {
    cout << "----- 4. uloha (volanie spravneho destruktora) ---------------------------------" << endl;
    C *obj = new D;
    delete obj; 
}


//-------------------------------------------------------------------------------------------------
// 5. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Vytvorte operator +=, ktory bude sluzit pre pripocitanie druheho komplexneho cisla ku prvemu.
    Operator definujte ako clena triedy.


    Pre kontrolu odkomentujte riadky v testovacom kode, kde je priklad pouzitia operatora.
*/


class Complex {
private:
    int real;
    int imaginary;
public:
    Complex(int realPart, int imaginaryPart)
    : real(realPart)
    , imaginary(imaginaryPart) {
    }
    int getRealPart() const {
        return real;
    }
    int getImaginaryPart() const {
        return imaginary;
    }
    
    Complex& operator+=(const Complex& other) {
        real += other.real;
        imaginary += other.imaginary;
        return *this;
    }
};


void testUloha5() {
    cout << "----- 5. uloha (operator +=) ---------------------------------------------------" << endl;


    Complex a(1,2);
    Complex b(10, 20);
    Complex c(100, 200);


    c += b += a;


    assert(a.getRealPart() == 1);
    assert(a.getImaginaryPart() == 2);
    assert(b.getRealPart() == 11);
    assert(b.getImaginaryPart() == 22);
    assert(c.getRealPart() == 111);
    assert(c.getImaginaryPart() == 222);
}


//-------------------------------------------------------------------------------------------------
// 6. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Vytvorte operator <<, ktory zapise hodnotu objektu triedy 'Complex' (z predchadzajuceho prikladu)
    do textoveho prudu dat.
    Poznamka: Operator musi byt definovany ako globalny.


    Pre kontrolu odkomentujte riadky v testovacom kode.
*/


ostream& operator<<(ostream& os, const Complex& c) {
    int real = c.getRealPart();
    int imag = c.getImaginaryPart();
    
    os << real;
    if (imag >= 0) {
        os << "+" << imag << "i";
    } else {
        os << imag << "i";
    }
    return os;
}


void testUloha6() {
    cout << "----- 6. uloha (operator << ) --------------------------------------------------" << endl;


    Complex a( 1, 2);
    Complex b(-3,-4);
    cout << "a = " << a << ", b = " << b << endl;


    ostringstream stream;
    stream << a << " " << b;
    assert(stream.str() == "1+2i -3-4i");
}


//=================================================================================================
// STROM - definicia pre dalsie ulohy
//=================================================================================================



struct Node {
    char value; 
    list<Node*> children; 


    explicit Node(char value) : value(value) {}
};



struct Tree {
    Node * root; 


    explicit Tree(Node *root = nullptr) : root(root) {}
};


//-------------------------------------------------------------------------------------------------
// 7. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia vrati zoznam vsetkych hodnot uzlov v strome 'tree', ktorych hodnotou je velke pismeno.
    Pouzite algoritmus hladania DO HLBKY.
    Pouzite iterativnu implementaciu.
    Doporucenie: pre identifikaciu velkych pismen pouzite funkciu 'std::isupper'


    VSTUPNA HODNOTA:
        [in] tree - prehladavany strom


    NAVRATOVA HODNOTA:
        zoznam velkych pismen, ktore su hodnotami uzlov v strome 'tree'


    VYSTUPNA PODMIENKA:
        Poradie vo vystupnom zozname musi zodpovedat postupnosti prehladavania algoritmom DO HLBKY.


    PRIKLAD:
        na obrazku
*/


list<char> depthFirstSearchUpperCases(const Tree *tree) {
    list<char> result;
    if (tree == nullptr || tree->root == nullptr) {
        return result;
    }
    
    stack<Node*> st;
    st.push(tree->root);
    
    while (!st.empty()) {
        Node* current = st.top();
        st.pop();
        
        if (isupper(current->value)) {
            result.push_back(current->value);
        }
        
       
        for (Node* child : current->children) {
            st.push(child);
        }
    }
    
    return result;
}

//-------------------------------------------------------------------------------------------------
// 8. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia vrati zoznam vsetkych hodnot uzlov v strome 'tree', ktorych hodnotou je velke pismeno.
    Pouzite algoritmus hladania DO SIRKY.
    Pouzite iterativnu implementaciu.
    Doporucenie: pre identifikaciu velkych pismen pouzite funkciu 'std::isupper'


    VSTUPNA HODNOTA:
        [in] tree - prehladavany strom


    NAVRATOVA HODNOTA:
        zoznam velkych pismen, ktore su hodnotami uzlov v strome 'tree'


    VYSTUPNA PODMIENKA:
        Poradie vo vystupnom zozname musi zodpovedat postupnosti prehladavania algoritmom DO SIRKY.


    PRIKLAD:
        na obrazku
*/


list<char> breadthFirstSearchUpperCases(const Tree *tree) {
    list<char> result;
    if (tree == nullptr || tree->root == nullptr) {
        return result;
    }
    
    queue<Node*> q;
    q.push(tree->root);
    
    while (!q.empty()) {
        Node* current = q.front();
        q.pop();
        
        if (isupper(current->value)) {
            result.push_back(current->value);
        }
        
        for (Node* child : current->children) {
            q.push(child);
        }
    }
    
    return result;
}


//=================================================================================================
// GRAF - definicia pre dalsie ulohy
//=================================================================================================
// Graf reprezentuje cestnu siet medzi obcami na planete.
// Uzol grafu reprezentuje obec.
// Hrana grafu reprezentuje "priame" cestne spojenie z jednej obce do druhej.
// Graf je orientovany - Hrana grafu reprezentuje moznost jazdy len jednym smerom.
//   Preto je moznost "priamej" jazdy medzi obcami oboma smermy reprezentovana dvoma hranami grafu.
// Graf je ohodnoteny - Mapa cestnej siete eviduje dlzky "priamych" cestnych spojeni medzi obcami.
// Obce nemusia byt prepojene cestnou sietou, napriklad ak sa nachadzaju na roznych pevninach.


// Forward deklaracie su potrebne, pretoze:
//  - definicie 'City' a 'RoadTo' su cyklicky zavisle:
//      - v definicii 'City' je pouzite 'RoadTo'
//      - a v definicii 'RoadTo' je pouzite 'City'
//  - definicie 'City' a 'SearchData' su cyklicky zavisle:
//      - v definicii 'City' je pouzite 'SearchData'
//      - a v definicii 'SearchData' je pouzite 'City'
struct RoadTo;
struct City;



struct SearchData {
  
    bool discovered;
    unsigned distance;
    const City *previous;
    bool foundShortestPath;


    void clear() { 
        discovered = false;
        distance = numeric_limits<unsigned>::max();
        previous = nullptr;
        foundShortestPath = false;
    }
};



struct City {
    string name; 
    list<RoadTo> roads;


    SearchData searchData;


    
    explicit City(string name) : name(move(name)) {
        searchData.clear();
    };
};



struct RoadTo {
    City *city; 
    unsigned length; 


    
    RoadTo(City *city, unsigned length)
    : city(city)
    , length(length) {
    }
};



struct Planet {
    list<City> cities; 


    void clearSearchData() {
        for(City &c : cities) {
            c.searchData.clear();
        }
    }
};



class CityNotExistsException : exception {
    string cityName; 
public:
    explicit CityNotExistsException(string name)
    : cityName(move(name)) {
    }
    const char * what() const noexcept override { 
        return cityName.c_str();
    }
};


//-------------------------------------------------------------------------------------------------
// 9. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia vrati zoznam nazvov vsetkych obci na planete 'planet',
    ktore su z obce s nazvom 'startCity' dosiahnutelne pomocou cestnej siete.
    Pouzite algoritmus hladania DO SIRKY.


    VSTUPNA HODNOTA:
        [in] planet - cestna siet na planete
        [in] startCity - nazov obce


    NAVRATOVA HODNOTA:
        zoznam nazvov vsetkych obci, dosiahnutelnych z obce 'startCity'


    VYNIMKA:
        CityNotExistsException - ak na planete 'planet' neexistuje obec s nazvom 'startCity'.
        Metoda 'CityNotExistsException::what()' vrati nazov neexistujucej obce (hodnota 'startCity').


    VYSTUPNE PODMIENKY:
        Vystupny zoznam obsahuje aj 'startCity'.
        Poradie vo vystupnom zozname musi zodpovedat postupnosti prehladavania algoritmom DO SIRKY.


    PRIKLAD:
        na obrazku


    POZNAMKA:
        Ak v implementacii pouziteje 'City::searchData',
        tak bude pravdepodobne potrebne na zaciatku zavolat 'planet->clearSearchData()',
        aj aby bolo osetrene viacnasobne volanie algoritmu s tym istym objektom 'planet'.
*/


list<string> breadthFirstSearchReachable(Planet * planet, const string & startCity) {
    list<string> result;
    
    planet->clearSearchData();
    

    City* start = nullptr;
    for (City& city : planet->cities) {
        if (city.name == startCity) {
            start = &city;
            break;
        }
    }
    
    if (start == nullptr) {
        throw CityNotExistsException(startCity);
    }
    

    queue<City*> q;
    q.push(start);
    start->searchData.discovered = true;
    
    while (!q.empty()) {
        City* current = q.front();
        q.pop();
        result.push_back(current->name);
        
        for (RoadTo& road : current->roads) {
            if (!road.city->searchData.discovered) {
                road.city->searchData.discovered = true;
                q.push(road.city);
            }
        }
    }
    
    return result;
}


//-------------------------------------------------------------------------------------------------
// 10. ULOHA (0.4 bodu)
//-------------------------------------------------------------------------------------------------
/*
    Funkcia najte dlzky najkratsich ciest z obce 'startCity' do vsetkych dosiahnutelnych obci.
    Pouzite Dijkstrov algoritmus.


    VSTUPNE HODNOTY:
        [in] planet - cestna siet na planete
        [in] startCity - nazov obce


    NAVRATOVA HODNOTA:
        Pre kazdu obec dosiahnutelnu zo 'startCity' (na planete 'planet') obsahuje dlzku najkratsej cesty zo 'startCity'.


    VYNIMKA:
        CityNotExistsException - ak na planete 'planet' neexistuje obec s nazvom 'startCity'.
        Metoda 'CityNotExistsException::what()' vrati nazov neexistujucej obce (hodnota 'startCity').


    VYSTUPNA PODMIENKA:
        Navratova hodnota obsahuje nazvy len tych miest, ktore su dosiahnutelne zo 'startCity'.
        Navratova hodnota obsahuje aj vzdialenost do 'startCity' (nula).


    PRIKLAD:
        na obrazku


    POZNAMKA:
        Ak v implementacii pouziteje 'City::searchData',
        tak bude pravdepodobne potrebne na zaciatku zavolat 'planet->clearSearchData()',
        aj aby bolo osetrene viacnasobne volanie algoritmu s tym istym objektom 'planet'.
*/


map<string, unsigned> dijkstra(Planet * planet, const string & startCity) {
    map<string, unsigned> result;
    
    planet->clearSearchData();
    

    City* start = nullptr;
    for (City& city : planet->cities) {
        if (city.name == startCity) {
            start = &city;
            break;
        }
    }
    
    if (start == nullptr) {
        throw CityNotExistsException(startCity);
    }
    
   
    start->searchData.distance = 0;
    
 
    priority_queue<pair<unsigned, City*>, vector<pair<unsigned, City*>>, greater<pair<unsigned, City*>>> pq;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [dist, current] = pq.top();
        pq.pop();
        
        if (current->searchData.foundShortestPath) {
            continue;
        }
        
        current->searchData.foundShortestPath = true;
        
        for (RoadTo& road : current->roads) {
            unsigned newDist = current->searchData.distance + road.length;
            if (newDist < road.city->searchData.distance) {
                road.city->searchData.distance = newDist;
                pq.push({newDist, road.city});
            }
        }
    }
    
 
    for (City& city : planet->cities) {
        if (city.searchData.distance != numeric_limits<unsigned>::max()) {
            result[city.name] = city.searchData.distance;
        }
    }
    
    return result;
}


//-------------------------------------------------------------------------------------------------
// TESTOVANIE
//-------------------------------------------------------------------------------------------------


// tu mozete doplnit pomocne testovacie funkcie a datove typy


int main() {
    testUloha1();
    testUloha2();
    testUloha3();
    testUloha4();
    testUloha5();
    testUloha6();


    // tu mozete doplnit testovaci kod


    return 0;
}
