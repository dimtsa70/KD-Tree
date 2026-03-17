#include <string>
#include <iostream>

#include "Embedding.hpp"
#include "KDTree.hpp"

using namespace std;


int main(int argc, char* argv[]) {
    
    KDTree tree1("glove-twitter-25-embeddings-3000.csv");
    Embedding e = string( "projection,-0.16781,-0.6475,0.44101,0.074576,0.45802,-0.076564,-0.51196,-1.2755,1.839,-0.094475,-0.082509,0.77277,-1.5998,0.46367,0.46671,1.1764,0.1304,1.3017,0.29049,0.86389,-1.0143,-0.91148,0.71175,-0.58322,-0.74396");
    cout << endl;
    vector<Distance> vectors = tree1.KNN_search(e, 5);
    for(int i=0; i<(int)vectors.size(); i++)
        cout << vectors[i] << endl;
}
