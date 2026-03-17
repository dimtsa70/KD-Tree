#include "Embedding.hpp"
#include "KDNode.hpp"
#include <cstring>
#include <cstdlib>
#include <string>
#include "InvalidDimensionsException.hpp"
#include "InvalidFileException.hpp"
using namespace std;


//default constructor
Embedding::Embedding() {}


//kataskeuasths pou pairnei ws orisma
//ena c-string line
Embedding::Embedding(char* line) {
    //diaxwrismos tou csv arxeiou 
    //gia na lipthoun ta dedomena
    char* separate = strtok(line, ",");
    if(separate != nullptr) {
        word = separate;
        separate = strtok(nullptr, ",");
    
        //mexri na ftaseis to telos
        //lamvanei kathe grammh
        //kai diaxwrizei ta dedomena
        while(separate != nullptr) {
            char* endOfLine;
            double value = strtod(separate, &endOfLine);

            if(endOfLine != separate) {
                v.push_back(value);
            }
        
            separate = std::strtok(nullptr, ",");
        }
    }
}


//antistoixos kataskeuasths opoy to line
//einai string
Embedding::Embedding(const string& line) {
    stringstream strStream(line);
    string separate;
    int wordFirst = 1;

    //mexri na ftasei sto telos tou arxeiou
    //lamvanei ta dedomena
    while(getline(strStream, separate, ',')) {
        if(wordFirst) {
            word = separate;
            wordFirst = 0;
        }
        else {
            v.push_back(stod(separate));
        }
    }
}     

//copy constructor
Embedding::Embedding(const Embedding& e) {
    word = e.getWord();
    v = e.getVector();
}

//destructor
Embedding:: ~Embedding() {}


int Embedding::getDimensions() const{
    return(v.size());
}

string Embedding::getWord() const {
    return(word);
}

vector<double> Embedding::getVector() const {
    return v;
}

//arxika elegxei an exei kapoia timh o aristeros telesteos
//an exei tote diagrafei ta dedomena tou kai thetei thn timh tou
//deksiou telesteou ston aristero

Embedding& Embedding::operator = (const Embedding& e) {
    if(this != &e) {
        word.clear();
        v.clear();
    }

    this->word = e.getWord();
    this->v = e.getVector();

    return* this;    
}

//prosthetei ton deksi kai aristero telesteo kai h timh tous
//anatithetai se neo Embedding
Embedding Embedding:: operator + (const Embedding& e) const {
    Embedding newEmbedding = Embedding();
    
    if(this->getDimensions() != e.getDimensions()) {
        throw InvalidDimensionsException();
    }
    else {
        newEmbedding.word = this->word + "+" + e.word;
        newEmbedding.v.resize(v.size());
        for(size_t i = 0; i < v.size(); ++i) {
            newEmbedding.v[i] = this->v[i] + e.v[i];
        }    
    }
    return newEmbedding;
}

//antistoixa me parapanw apla afairesh
Embedding Embedding:: operator - (const Embedding& e) const {
    Embedding newEmbedding = Embedding();
    
    if(this->getDimensions() != e.getDimensions()) {
         throw InvalidDimensionsException();
    }
    else {
        newEmbedding.word = this->word + "-" + e.word;
        newEmbedding.v.resize(v.size());
        for(size_t i = 0; i < v.size(); ++i) {
            newEmbedding.v[i] = this->v[i] - e.v[i];
        }    
    }
    return newEmbedding;
}
//ypologismos cosine similarity
double Embedding:: operator * (const Embedding& e) const {
    double cosSimilarity, sum = 0;
    
    if(this->getDimensions() != e.getDimensions()) {
         throw InvalidDimensionsException();
    }

    for(size_t i = 0; i < v.size(); i++) {
        sum += this->v[i] * e.getVector()[i];
    }
    
    cosSimilarity = sum / (!(*this) * !e);

    return cosSimilarity;
}


//ypologismos megethous dianismatos
double Embedding:: operator ! () const {
    double sum = 0.0;
    for(double d : v) {
        sum += d*d;
    }
    sum = sqrt(sum);
    return sum;
}

//ektypwsh embeddings
std::ostream& operator<<(std::ostream &stream, const Embedding& e) {
    size_t i;
    
    stream << "[" << e.getWord() << "] ";
    stream << std::setprecision(6);
    for(i = 0; i < e.v.size(); i++) {
        stream << e.v[i];
        if(i + 1 < e.v.size()) {
            stream << ", ";
        }
        else {
            stream << endl;
        }
    } 
    return stream;
}

//diavasma csv arxeiou
vector<Embedding> readVectors(string filename) {
    ifstream in(filename);
    
    if(!in.is_open()) {
        throw InvalidFileException();
    }

    string line, temp;
    vector<Embedding> embeddings;
    
    while(getline(in, line)) {
        if(line.empty()) {
            continue;
        }
        embeddings.emplace_back(line);
   
    }
    in.close();
    return embeddings;
}

