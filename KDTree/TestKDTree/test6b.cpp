#include <string>
#include <iostream>

#include "Embedding.hpp"
#include "KDTree.hpp"
#include "InvalidDimensionsException.hpp"

using namespace std;


int main(int argc, char* argv[]) {
    
    KDTree tree1("glove-twitter-25-embeddings-39.csv");
    KDTree tree2("glove-twitter-25-embeddings-100.csv");
    try {
        KDTree tree3 = tree1 + tree2;
        cout << tree3;
    } 
    catch(InvalidDimensionsException& ex) {
        cout << "Attempting to += embeddings with different dimensions" << endl;
    }
    
}
