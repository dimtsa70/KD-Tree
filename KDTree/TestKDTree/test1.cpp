#include <string>
#include <iostream>

#include "Embedding.hpp"
#include "KDTree.hpp"

using namespace std;


int main(int argc, char* argv[]) {
    
    KDTree tree1(string("glove-twitter-25-embeddings-39.csv"));
    cout << tree1;
}
