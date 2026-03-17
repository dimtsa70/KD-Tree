/*Klash Embedding.hpp*/


#include <bits/stdc++.h>
using namespace std;

#ifndef _EMBEDDING_HPP_
#define _EMBEDDING_HPP_

class Embedding
{
private:
    string word;
    vector<double> v;
public:

    Embedding();
    Embedding(char *line);
    Embedding(const string& line);
    Embedding(const Embedding& e);

    string getWord() const;
    vector<double> getVector() const;
    int getDimensions() const;

    Embedding& operator = (const Embedding& e);
    Embedding operator + (const Embedding& e) const;
    Embedding operator - (const Embedding& e) const;
    double operator * (const Embedding& e) const;

    double operator ! () const;

    friend std::ostream& operator<<(std::ostream &stream, const Embedding& e); 

    ~Embedding();
};

std::vector<Embedding> readVectors(string filename);

#endif