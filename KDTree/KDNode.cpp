#include "KDNode.hpp"


KDNode::KDNode() {}


KDNode::KDNode(Embedding& e, int split_axis, KDNode* left, KDNode* right, KDNode* parent) {
    this->e = e;
    this->split_axis = split_axis;
    this->left = left;
    this->right = right;
    this->parent = parent;
                
}

KDNode::KDNode(const KDNode& node) {
    this->e = Embedding(node.getEmbedding());
    this->split_axis = node.split_axis;
    this->left = nullptr;
    this->right = nullptr;
    this->parent = nullptr;
}

KDNode::~KDNode() {
}

Embedding const& KDNode::getEmbedding() const {
    return this->e;
}

int KDNode::getAxis() const {
    return split_axis;
}

KDNode* KDNode::getLeft() const {
    return this->left;
}

KDNode* KDNode::getRight() const {
    return this->right;
}

KDNode* KDNode::getParent() const {
    return this->parent;
}

void KDNode::setAxis(int axis) {
    split_axis = axis;
}

void KDNode::setLeft(KDNode *left) {
    this->left = left;
}

void KDNode::setRight(KDNode *right) {
    this->right = right;
}

void KDNode::setParent(KDNode *parent) {
    this->parent = parent;
}