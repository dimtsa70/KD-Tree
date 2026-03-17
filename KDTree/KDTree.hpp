/*Klash KDTree.hpp plhrofories sto KDTree.cpp*/

#ifndef _KDTREE_HPP_
#define _KDTREE_HPP_
#include "KDNode.hpp"
#include "Distance.hpp"
#include <bits/stdc++.h>
using namespace std;
class KDTree {
private:
    int size;
    KDNode* root;
    
public:
    KDTree();
    KDTree(string filename);
    KDTree(const KDTree& ht);
    ~KDTree();

    KDNode* buildKDTree(vector<KDNode*>& list, int depth, KDNode* parent);
    static KDNode* buildKDTreeStatic(vector<KDNode*>& list, int depth, KDNode* parent);
    vector<Distance> KNN_search(const Embedding& e, int k);
    
    KDTree& operator=(const KDTree& tree);
    KDTree& operator += (const KDTree& tree);
    KDTree operator + (const KDTree& tree) const;



    friend std::ostream& operator <<(std::ostream& stream, const KDTree& t);
    friend KDNode* findNode(KDNode* node, vector<double> checkV);
    friend void deleteTree(KDNode* node);
    
};
KDNode* copyTree(KDNode* node, KDNode* parent);
vector<KDNode*>& addTrees(KDNode* node, std::list<KDNode*> listTree);

#endif