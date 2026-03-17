#include <string>
#include <iostream>

#include "Embedding.hpp"

using namespace std;



int main(int argc, char* argv[]) {
    
    string input[2] = {
        "hello,-0.77069,0.12827,0.33137,0.0050893,-0.47605,-0.50116,1.858,1.0624,-0.56511,0.13328,-0.41918,-0.14195,-2.8555,-0.57131,-0.13418,-0.44922,0.48591,-0.6479,-0.84238,0.61669,-0.19824,-0.57967,-0.65885,0.43928,-0.50473",
        "world,0.10301,0.095666,-0.14789,-0.22383,-0.14775,-0.11599,1.8513,0.24886,-0.41877,-0.20384,-0.08509,0.33246,-4.6946,0.84096,-0.46666,-0.031128,-0.19539,-0.037349,0.58949,0.13941,-0.57667,-0.44426,-0.43085,-0.52875,0.25855"
    };
    
    Embedding e1(input[0]);
    cout << "[" << e1.getWord() << "] " << endl ;
    cout << "Dimensions: " << e1.getDimensions() << endl;
    vector<double> v = e1.getVector();
    for(vector<double>::iterator it = v.begin(); it != v.end(); it++)
        cout << *it << " ";
    cout << endl;
}
