#include "fleet.h"

Fleet::Fleet() : m_root(nullptr), m_type(BST) {}

Fleet::Fleet(TREETYPE type) : m_root(nullptr), m_type(type) {}

Fleet::~Fleet() {
    clear();
}

void Fleet::clear() {
    clearHelper(m_root);
    m_root = nullptr;
}

void Fleet::insert(const Ship& ship) {
    m_root = insertHelper(m_root, ship);

    if (m_type == AVL) {
        m_root = balance(m_root);
    } else if (m_type == SPLAY) {
        m_root = splay(m_root, ship.getID());
    }
}


void Fleet::dumpAfterConversion() {
    // Dump the tree once after all insertions and AVL conversion                                                                                                                 
    cout << "Dump after converting the tree from BST to AVL:\n";
    dumpTree();
}

void Fleet::remove(int id) {
    m_root = removeHelper(m_root, id);
    // If the tree is AVL balance after removal                                                                                                                                   
    if (m_type == AVL) {
        m_root = balance(m_root);  // AVL balancing                                                                                                                               
    }

}

const Fleet & Fleet::operator=(const Fleet & rhs) {
    if (this != &rhs) {
        clear();
        m_type = rhs.m_type;
        m_root = copyHelper(rhs.m_root);
    }
    return *this;
}

TREETYPE Fleet::getType() const {
    return m_type;
}
void Fleet::setType(TREETYPE type) {
    if (type == NONE) {
        clear();
        m_type = NONE;
        return;
    }

    if ((m_type == BST || m_type == SPLAY) && type == AVL) {
        Ship* nodeArr[10000];
        int index = 0;

        fillArray(m_root, nodeArr, index);  // Fill the array with nodes from the BST                                                                                             
        m_root = nullptr;

        // Rebuild the tree as AVL                                                                                                                                                
        m_root = buildAVL(nodeArr, 0, index - 1);

        // Apply final balancing                                                                                                                                                  
        m_root = balance(m_root);

        // Recompute heights                                                                                                                                                      
        recomputeHeights(m_root);
    }

    m_type = type;
}
void Fleet::dumpTree() const {
    dump(m_root);
}

void Fleet::dump(Ship* aShip) const {
    if (aShip != nullptr) {
        cout << "(";
        dump(aShip->m_left);
        cout << aShip->m_id << ":" << aShip->m_height;
        dump(aShip->m_right);
        cout << ")";
    }
}

//Private Helper Functions                                                                                                                                                        
void Fleet::clearHelper(Ship* aShip) {
    if (aShip != nullptr) {
        clearHelper(aShip->m_left);
        clearHelper(aShip->m_right);
        delete aShip;
        aShip=nullptr;
    }
}

Ship* Fleet::insertHelper(Ship* aShip, const Ship& newShip) {
    if (aShip == nullptr) {
        return new Ship(newShip);
    }

    if (newShip.m_id < aShip->m_id) {
        aShip->m_left = insertHelper(aShip->m_left, newShip);
    } else if (newShip.m_id > aShip->m_id) {
        aShip->m_right = insertHelper(aShip->m_right, newShip);
    }

    updateHeight(aShip);

    if (m_type == AVL) {
        return balance(aShip);
    }
    return aShip;
}

Ship* Fleet::removeHelper(Ship* aShip, int id) {
    if (aShip == nullptr) {
        return nullptr;
    }

    if (id < aShip->m_id) {
        aShip->m_left = removeHelper(aShip->m_left, id);
    } else if (id > aShip->m_id) {
        aShip->m_right = removeHelper(aShip->m_right, id);
    } else {
        if (aShip->m_left == nullptr) {
            Ship* rightChild = aShip->m_right;
            delete aShip;
            return rightChild;
        } else if (aShip->m_right == nullptr) {
            Ship* leftChild = aShip->m_left;
            delete aShip;
            return leftChild;
        } else {
            Ship* minRight = findMin(aShip->m_right);
            aShip->m_id = minRight->m_id;
            aShip->m_type = minRight->m_type;
            aShip->m_right = removeHelper(aShip->m_right, minRight->m_id);
        }
    }

    updateHeight(aShip);

    if (m_type == AVL) {
        return balance(aShip);
    }

    return aShip;
}

Ship* Fleet::findMin(Ship* aShip) {
    while (aShip->m_left != nullptr) {
        aShip = aShip->m_left;
    }
    return aShip;
}

Ship* Fleet::copyHelper(Ship* aShip) {
    if (aShip == nullptr) {
        return nullptr;
    }
    Ship* newShip = new Ship(*aShip);
    newShip->m_left = copyHelper(aShip->m_left);
    newShip->m_right = copyHelper(aShip->m_right);
    return newShip;
}
void Fleet::copyToNewTree(Ship* oldRoot, Ship*& newRoot) {
    const int MAX_SIZE = 10000;
    Ship* nodeArr[MAX_SIZE];
    int index = 0;

    fillArray(oldRoot, nodeArr, index);             //fill from old BST                                                                                                           
    newRoot = buildAVL(nodeArr, 0, index - 1);      //Rebuild balanced AVL                                                                                                        
    recomputeHeights(newRoot);                      // Correct any height mismatches                                                                                              
}
void Fleet::updateHeight(Ship* aShip) {
    if (aShip != nullptr) {
        int lh;
        int rh;

        if (aShip->m_left != nullptr) {
            lh = aShip->m_left->getHeight();
        } else {
            lh = -1;
        }

        if (aShip->m_right != nullptr) {
            rh = aShip->m_right->getHeight();
        } else {
            rh = -1;
        }

        if (lh > rh) {
            aShip->setHeight(lh + 1);
        } else {
            aShip->setHeight(rh + 1);
        }
    }
}

int Fleet::getBalanceFactor(Ship* aShip) {
    if (aShip) {
        int leftHeight;
        int rightHeight;

        if (aShip->m_left != nullptr) {
            leftHeight = aShip->m_left->getHeight();
        } else {
            leftHeight = -1;
        }

        if (aShip->m_right != nullptr) {
            rightHeight = aShip->m_right->getHeight();
        } else {
            rightHeight = -1;
        }

        return leftHeight - rightHeight;
    }

    return 0;
}

Ship* Fleet::rotateLeft(Ship* aShip) {
    Ship* newRoot = aShip->getRight();
    aShip->setRight(newRoot->getLeft());
    newRoot->setLeft(aShip);

    //Update heights                                                                                                                                                              
    updateHeight(aShip);
    updateHeight(newRoot);

    return newRoot; // New root of the subtree                                                                                                                                    
}

Ship* Fleet::rotateRight(Ship* aShip) {
    Ship* newRoot = aShip->getLeft();
    aShip->setLeft(newRoot->getRight());
    newRoot->setRight(aShip);

    //Update heights                                                                                                                                                              
    updateHeight(aShip);
    updateHeight(newRoot);

    return newRoot; //New root of subtree                                                                                                                                         
}

Ship* Fleet::balance(Ship* aShip) {
    int balanceFactor = getBalanceFactor(aShip);

    if (balanceFactor > 1) {
        if (getBalanceFactor(aShip->getLeft()) < 0) {
            aShip->setLeft(rotateLeft(aShip->getLeft()));  // Left-Right case                                                                                                     
        }
        return rotateRight(aShip);  // Left-Left case                                                                                                                             
    } else if (balanceFactor < -1) {
        if (getBalanceFactor(aShip->getRight()) > 0) {
            aShip->setRight(rotateRight(aShip->getRight()));  // Right-Left case                                                                                                  
        }
        return rotateLeft(aShip);  // Right-Right case                                                                                                                            
    }

    return aShip;  //The node is balanced                                                                                                                                         
}

Ship* Fleet::buildAVL(Ship* arr[], int low, int high) {
    if (low > high) return nullptr;

    int mid = (low + high) / 2;

    Ship* root = arr[mid];
    root->m_left = buildAVL(arr, low, mid - 1);
    root->m_right = buildAVL(arr, mid + 1, high);

    updateHeight(root);  //Make sure this happens after both subtrees are set                                                                                                     

    return root;
}


void Fleet::fillArray(Ship* node, Ship* arr[], int& index) {
    if (node == nullptr) return;

    fillArray(node->m_left, arr, index);
    arr[index++] = node;
    fillArray(node->m_right, arr, index);

    node->m_left = nullptr;
    node->m_right = nullptr;
}

Ship* Fleet::splay(Ship* root, int id) {
    // Base case: if root is null or we have found the node                                                                                                                       
    if (!root || root->m_id == id) {
        return root;
    }

    // If the id is smaller than the root's id, splay the left subtree                                                                                                            
    if (id < root->m_id) {
        if (!root->m_left) {
            return root;  // If no left child, just return the root                                                                                                               
        }

        // Zig-Zig (left-left case)                                                                                                                                               
        if (id < root->m_left->m_id) {
            root->m_left->m_left = splay(root->m_left->m_left, id);
            root = rotateRight(root);  // Perform right rotation                                                                                                                  
        }
        // Zig-Zag (left-right case)                                                                                                                                              
        else if (id > root->m_left->m_id) {
            root->m_left->m_right = splay(root->m_left->m_right, id);
            if (root->m_left->m_right) {
                root->m_left = rotateLeft(root->m_left);  // Perform left rotation                                                                                                
            }
        }

        // If the left child exists, perform the right rotation                                                                                                                   
        if (root->m_left) {
            return rotateRight(root);
        } else {
            return root;
        }
    }
    // If the id is greater than the root's id, splay the right subtree                                                                                                           
    else {
        if (!root->m_right) {
            return root;  // If no right child, just return the root                                                                                                              
        }

        // Zig-Zig (right-right case)                                                                                                                                             
        if (id > root->m_right->m_id) {
            root->m_right->m_right = splay(root->m_right->m_right, id);
            root = rotateLeft(root);  // Perform left rotation                                                                                                                    
        }
        // Zig-Zag (right-left case)                                                                                                                                              
        else if (id < root->m_right->m_id) {
            root->m_right->m_left = splay(root->m_right->m_left, id);
            if (root->m_right->m_left) {
                root->m_right = rotateRight(root->m_right);  // Perform right rotation                                                                                            
            }
        }

        // If the right child exists, perform the left rotation                                                                                                                   
        if (root->m_right) {
            return rotateLeft(root);
        } else {
            return root;
        }
    }
}

void Fleet::recomputeHeights(Ship* node) {
    if (!node) return;
    recomputeHeights(node->m_left);
    recomputeHeights(node->m_right);
    updateHeight(node);
}









