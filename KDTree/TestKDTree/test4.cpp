#include <string>
#include <iostream>

#include "Embedding.hpp"
#include "KDTree.hpp"

using namespace std;


int main(int argc, char* argv[]) {
    
    KDTree tree1("glove-twitter-25-embeddings-39.csv");
    KDTree tree2("glove-twitter-100-embeddings-55.csv");
    tree1 = tree2;
    cout << tree2;
}
