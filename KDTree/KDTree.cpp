#include "KDTree.hpp"
#include "Embedding.hpp"
#include "KDNode.hpp"
#include "InvalidDimensionsException.hpp"
#include "InvalidFileException.hpp"
#include <fstream>
#include <list>
#include <algorithm>
#include <queue>
using namespace std;

//diagrafh komvwn dendrou
void deleteTree(KDNode* node) {
    if(node == nullptr) {
        return;
    }
    deleteTree(node->getLeft());
    deleteTree(node->getRight());
    
    delete node;
}

//ektypwsh se pre-order
void printPreOrder(std::ostream& stream, KDNode* node) {
    if(node == nullptr) {
        return; 
    }

    stream << node->getEmbedding().getWord();
    stream << endl;
    printPreOrder(stream, node->getLeft());

    printPreOrder(stream, node->getRight());
}

//antigrafh dendrou. Xrisimopoieitai ston copy constructor
KDNode* copyTree(KDNode* node, KDNode* parent) {
    if(node == nullptr) {
        return nullptr;
    }
    KDNode* newNode = new KDNode(*node);
    KDNode* left;
    KDNode* right;
    newNode->setParent(parent);
    left= copyTree(node->getLeft(), newNode);
    right = copyTree(node->getRight(), newNode);
    
    newNode->setLeft(left);
    newNode->setRight(right);

    return newNode;

}

//prosthiki komvwn se lista. Xrisimopieitai stous operators

void addTrees(KDNode* node, std::vector<KDNode*>& list) {
    if(node == nullptr) {
        return;
    }
    
    addTrees(node->getLeft(), list);
    addTrees(node->getRight(), list);
    
    KDNode* newNode = new KDNode(*node);
    newNode->setLeft(nullptr);
    newNode->setRight(nullptr);
    newNode->setParent(nullptr);
    list.push_back(newNode);

}

//Synarthsh pou xtizei to dendro apo thn arxh
 KDNode* KDTree::buildKDTree(vector<KDNode*>& listNodes, int depth, KDNode* parent) {
    
    //elegxos gia to an h lista
    //einai adeia
    if(listNodes.empty()) {
        return nullptr;
    }
    KDNode* leftChild;
    KDNode* rightChild;
    
    //n = arithmos diastasewn
    int n = listNodes.front()->getEmbedding().getDimensions();
    int dimension = depth % n;
    int median;

    //xrhsimopoiw thn etoimh synarthsh sort apo to <algorithm> gia thn
    //taksinomhsh twn komvwn
    sort(listNodes.begin(), listNodes.end(), [dimension](KDNode* a, KDNode* b) {
        return a->getEmbedding().getVector()[dimension] < b->getEmbedding().getVector()[dimension];
    });

    /*for(auto node : listNodes) {
    node->setLeft(nullptr);
    node->setRight(nullptr);
    node->setParent(nullptr);
    }*/

    //ypologismos mesou stoixeiou
    median = (listNodes.size() - 1)/ 2;
    KDNode* medianNode = listNodes[median];
    
    medianNode->setAxis(dimension);
    medianNode->setParent(parent);

    //dhmiourgia ypoloistwn. left: apo arxiko-meso, right: meso + 1- teleutaio
    vector<KDNode*> leftNodes(listNodes.begin(), listNodes.begin() + median);
    vector<KDNode*> rightNodes(listNodes.begin() + median + 1, listNodes.end());

    //anadromikh klhsh ths synarthshs me auksish tou vathous
    leftChild = buildKDTree(leftNodes, depth + 1, medianNode);
    rightChild = buildKDTree(rightNodes, depth + 1, medianNode);

    medianNode->setLeft(leftChild);
    medianNode->setRight(rightChild);
    
   

    return medianNode;
}

//h idia synarthsh apla einai static outws wste na thn xrhsimopoieisei o operator +
 KDNode* KDTree::buildKDTreeStatic(vector<KDNode*>& listNodes, int depth, KDNode* parent) {
    

    if(listNodes.empty()) {
        return nullptr;
    }
    KDNode* leftChild;
    KDNode* rightChild;
    
    int n = listNodes.front()->getEmbedding().getDimensions();
    int dimension = depth % n;
    int median;

    sort(listNodes.begin(), listNodes.end(), [dimension](KDNode* a, KDNode* b) {
        return a->getEmbedding().getVector()[dimension] < b->getEmbedding().getVector()[dimension];
    });
    for(auto node : listNodes) {
    node->setLeft(nullptr);
    node->setRight(nullptr);
    node->setParent(nullptr);
    }

    median = (listNodes.size() - 1)/ 2;
    KDNode* medianNode = listNodes[median];
    
    medianNode->setAxis(dimension);
    medianNode->setParent(parent);
    vector<KDNode*> leftNodes(listNodes.begin(), listNodes.begin() + median);
    vector<KDNode*> rightNodes(listNodes.begin() + median + 1, listNodes.end());

    leftChild = buildKDTreeStatic(leftNodes, depth + 1, medianNode);
    rightChild = buildKDTreeStatic(rightNodes, depth + 1, medianNode);

    medianNode->setLeft(leftChild);
    medianNode->setRight(rightChild);
    
   

    return medianNode;
}

//default kataskeuasths
KDTree::KDTree() {}

//kataskeuasths pou lamvanei dedomena
//apo to arxeio "filename".csv
KDTree::KDTree(string filename) {
    KDNode* node;
    //elegxos gia to an ypaerxei to arxeio
    try{
        vector<Embedding> embeddings = readVectors(filename);
    }
    catch(const InvalidFileException& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    vector<Embedding> embeddings = readVectors(filename);
    vector<KDNode*> list;
    
    //prosthikh twn komvwn sthn lista
    for(size_t i = 0; i < embeddings.size(); i++) {
        node = new KDNode(embeddings[i], 0, nullptr, nullptr, nullptr);
        list.push_back(node);
    }
    
    //kaleitai h synarthsh pou ktizei to dendro
    //kai h timh pou epistrefei einai h riza
    //tou dendrou
    root = buildKDTree(list, 0, nullptr);
    size = list.size();
} 

//copy constructor
KDTree::KDTree(const KDTree& ht) {
    this->root = copyTree(ht.root, nullptr);
    size = ht.size;

}

//destructor
KDTree::~KDTree() {
    deleteTree(root);
}

//ektypwsh se pre-order tou dendrou
std::ostream& operator <<(std::ostream& stream, const KDTree& t) {
     printPreOrder(stream, t.root);
     stream << endl;

     return stream;
}

//o aristeros telesteos lamvanei thn timh tou
//deksiou
KDTree& KDTree::operator= (const KDTree& tree)  {
    if(this->root != nullptr) {
        deleteTree(root);
    }
    this->root = copyTree(tree.root, nullptr);
    this->size = tree.size;
    return *this;   
}

//enwsh tou aristerou kai desksiou telesteou

KDTree& KDTree::operator += (const KDTree& tree) {
    if(this->root->getEmbedding().getDimensions() != tree.root->getEmbedding().getDimensions()) {
        throw InvalidDimensionsException();
    }
    vector<KDNode*> listTree, listTree2;
    addTrees(this->root, listTree);
    addTrees(tree.root, listTree2);
    
    
    //enwsh twn dyo listwn
    listTree.insert(listTree.end(), listTree2.begin(), listTree2.end());

    deleteTree(this->root);
    this->root = nullptr;
    
    //elegxos diplwn eggrafwn
    for(size_t i = 0; i < listTree.size(); i++) {
        for(size_t j = i + 1; j < listTree.size(); j++) {
            if(listTree[i]->getEmbedding().getWord() == listTree[j]->getEmbedding().getWord()) {
                delete listTree[j];
                listTree.erase(listTree.begin() + j);
            }
        }
    }

    this->root = buildKDTree(listTree, 0, nullptr);
    size = listTree.size();

    listTree.clear();
    return *this;
}

//prosthesi aristerou kai deskiou kai anathesi ths timhs tous
//se neo dendro
KDTree KDTree::operator + (const KDTree& tree) const {
    if(this->root->getEmbedding().getDimensions() != tree.root->getEmbedding().getDimensions()) {
        throw InvalidDimensionsException();
    }
    
    vector<KDNode*> listTree1, listTree2, merged;
    addTrees(this->root, listTree1);
    addTrees(tree.root, listTree2);

    merged.insert(merged.end(), listTree1.begin(), listTree1.end());
    merged.insert(merged.end(), listTree2.begin(), listTree2.end());
    
    for(size_t i = 0; i < merged.size(); i++) {
        for(size_t j = i + 1; j < merged.size(); j++) {
            if(merged[i]->getEmbedding().getWord() == merged[j]->getEmbedding().getWord()) {
                delete merged[j];
                merged.erase(merged.begin() + j);
            }
        }
    }
    KDTree newTree;
    newTree.root = buildKDTreeStatic(merged, 0, nullptr);

    return newTree;
}

//euklideia apostash
double euclideanDistance(const vector<double>& p, const vector<double>& q) {
    double sum = 0;
    double difference;
    for(size_t i = 0; i < p.size(); i++) {
        difference = p[i] - q[i];
        sum += difference * difference;
    }
    return sqrt(sum);
}

//voithitikh synarthsh pou kalei h KNN_search
void KNN_helper(KDNode* node, const Embedding& e, int k, int depth, priority_queue<Distance>& pq) {
    if(node == nullptr) {
        return;
    }
    //n = arithmos diastsewn
    int n = e.getVector().size();
    
    //thesi parametrou pou tha
    //elegxoume
    int dimension = depth % n;
    
    double distance;
    distance = euclideanDistance(node->getEmbedding().getVector(), e.getVector());

    //vec einai to trexon dianysma
    //pou lamvanoume apo to dendro
    Distance vec, removingVec;
    KDNode* nextNode;
    KDNode* otherNode;
    
    vec.distance = distance;
    
    vec.word = node->getEmbedding().getWord();
    
    //ektypwsh, prosthiki kai diagrafh tyxon
    //dianysmatwn
    cout << setprecision(5);
    
    //an yparxei xwros sthn oura tote
    //apla prostetoume to vec
    if(pq.size() < (size_t) k) {
        pq.push(vec);
        cout << "Adding: " << vec.distance << " [" << vec.word << "]" << endl;
    }

    //alliws elegxoume thn apostash tou vec
    //me to xeirotero dianysma kai an true
    //tote diagrafh tou xeiroterou (removingVec)
    else if(vec.distance < pq.top().distance) {
        removingVec = pq.top();
        pq.pop();
        cout << "Removing: " << removingVec.distance << " [" << removingVec.word << "]" << endl;
        pq.push(vec);
        cout << "Adding: " << vec.distance << " [" << vec.word << "]" << endl;
    }

    //an diastash tou dothentos dianysmatos >/< tou trexontos dianysmatos tote
    //tote pame deksia/aristera. epishs apothikeuoume kai to allo ypodendro
    //se periptwsh pou aksizei na to diatreksoume
    if(e.getVector()[dimension] > node->getEmbedding().getVector()[dimension]) {
        nextNode = node->getRight();
        otherNode = node->getLeft();
    }
    else {
        nextNode = node->getLeft();
        otherNode = node->getRight();
    }
    
    //anadromikh klhsh
    KNN_helper(nextNode, e, k, depth + 1, pq);

    //ypologismos apolyths apostasths tou dothentos kai tou trexontos kai elexgxos gia to an aksizei
    //na diatreksoume kai to allo ypodenro
    double diff = fabs(e.getVector()[dimension] - node->getEmbedding().getVector()[dimension]);
    if(diff < pq.top().distance) {
        KNN_helper(otherNode, e, k, depth + 1, pq);
    }
}


//Kyria synarthsh pou epistrefei ta k kontinotera dianysmata
vector<Distance> KDTree::KNN_search(const Embedding& e, int k) {
    priority_queue<Distance> pq;
    vector<Distance> result;
    KDNode* node = root;
    
    KNN_helper(node, e, k, 0, pq);
    while(!pq.empty()) {
        result.push_back(pq.top());
        pq.pop();
    }
    return result;
}




