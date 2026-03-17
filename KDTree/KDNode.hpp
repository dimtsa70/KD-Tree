/*Klash KDNode.hpp*/

#include "Embedding.hpp"


#ifndef _KDNODE_HPP_
#define _KDNODE_HPP_

class KDNode {
    private:
        Embedding e;
        int split_axis;
        KDNode* left;
        KDNode* right;
        KDNode* parent;

    public:
        KDNode();
        KDNode(Embedding& e, int split_axis, KDNode* left, KDNode* right, KDNode* parent);
        KDNode(const KDNode& node);
        ~KDNode();

        Embedding const& getEmbedding() const;
        KDNode* getLeft() const;
        KDNode* getRight() const;
        KDNode* getParent() const;
        int getAxis() const;
        void setAxis(int axis);
        void setLeft(KDNode*);
        void setRight(KDNode*);
        void setParent(KDNode*);
};

#endif