#include "dictionary.h"

Dictionary::Dictionary() {
    words.clear();
}

Dictionary::~Dictionary() {
    words.clear();
}

void Dictionary::clear() {
    words.clear();
}

unsigned int Dictionary::size() const {
    unsigned int a = words.size();
    return a;
}

bool Dictionary::empty() const {
    bool s = words.empty();
    return s;
}

bool Dictionary::exists(const string &val) {
    bool s = false;
    if (words.find(val) != words.end()) {
        s = true;
    }
    return s;
}

bool Dictionary::erase(const string &val) {
    bool puede = false;
    set<string>::iterator it = words.find(val);
    if (it != words.end()) {
        puede = true;
        words.erase(it);
    }
    return puede;
}

istream &operator>>(istream &is, Dictionary &dic) {
    string p;
    while (is >> p) {
        dic.insert(p);
    }
    return is;
}

ostream &operator<<(ostream &os, const Dictionary &dic) {
    for (Dictionary::const_iterator it = dic.begin(); it != dic.end(); ++it) {
        os << *it << endl;
    }
    return os;
}

int Dictionary::getOcurrences(const char c) const {
    int cuenta = 0;
    string s;
    s.push_back(c);

    for (set<string>::const_iterator it = words.begin(); it != words.end(); ++it) {
        for (int i = 0; i < (*it).length(); i++) {
            if ((*it)[i] == c)
                cuenta++;
        }
    }

    return cuenta;
}

int Dictionary::getTotalLetters() const {
    int total = 0;
    for (set<string>::const_iterator it = words.begin(); it != words.end(); ++it)
        total += (*it).length();

    return total;
}

vector<string> Dictionary::getWordsLength(int length) {
    vector<string> salida;
    for (set<string>::iterator it = words.begin(); it != words.end(); ++it) {
        if ((*it).length() == length)
            salida.push_back(*it);
    }

    return salida;
}

Dictionary::iterator::iterator() {
    it = set<string>::iterator();
}

bool Dictionary::iterator::operator==(const Dictionary::iterator &i) const {
    bool iguales = false;
    if (i.it == it)
        iguales = true;

    return iguales;
}

bool Dictionary::iterator::operator!=(const Dictionary::iterator &i) const {
    bool no_iguales = false;
    if (i.it != it)
        no_iguales = true;

    return no_iguales;
}

Dictionary::iterator &Dictionary::iterator::operator++() {
    ++it;
    return *this;
}

const string &Dictionary::iterator::operator*() {
    return *it;
}

Dictionary::const_iterator::const_iterator() {
    it = set<string>::const_iterator();
}

bool Dictionary::const_iterator::operator==(const Dictionary::const_iterator &i) const {
    return i.it == it;
}

bool Dictionary::const_iterator::operator!=(const Dictionary::const_iterator &i) const {
    return i.it != it;
}

Dictionary::const_iterator &Dictionary::const_iterator::operator++() {
    ++it;
    return *this;
}

const string &Dictionary::const_iterator::operator*() {
    return *it;
}

Dictionary::iterator Dictionary::find(const string &w) {
    Dictionary::iterator s;
    s.it = words.find(w);
    return s;
}

pair<Dictionary::iterator, bool> Dictionary::insert(const string &val) {
    pair<Dictionary::iterator, bool> salida;
    pair<set<string>::iterator, bool> resultado = words.insert(val);
    salida.first.it = resultado.first;
    salida.second = resultado.second;
    return salida;
}

pair<Dictionary::iterator, Dictionary::iterator> Dictionary::range_prefix(const string &val) {
    pair<Dictionary::iterator, Dictionary::iterator> salida;
    Dictionary::iterator it;
    bool primero = false;

    for (it = begin(); it != end() && !primero; ++it) {
        if ((*it).length() >= val.length() && (*it).substr(0, val.length()) == val) {
            salida.first = it;
            primero = true;
        }
    }

    if (!primero) {
        salida.first = end();
        salida.second = end();
        return salida;
    }

    Dictionary::iterator fin = salida.first;
    bool seguir = true;

    while (fin != end() && seguir) {
        if ((*fin).length() >= val.length() && (*fin).substr(0, val.length()) == val) {
            ++fin;
        }
        else {
            seguir = false;
        }
    }

    salida.second = fin;
    return salida;
}

Dictionary::iterator Dictionary::begin() {
    Dictionary::iterator salida;
    salida.it = words.begin();
    return salida;
}

Dictionary::const_iterator Dictionary::begin() const {
    Dictionary::const_iterator salida;
    salida.it = words.begin();
    return salida;
}

Dictionary::iterator Dictionary::end() {
    Dictionary::iterator salida;
    salida.it = words.end();
    return salida;
}

Dictionary::const_iterator Dictionary::end() const {
    Dictionary::const_iterator salida;
    salida.it = words.end();
    return salida;
}

