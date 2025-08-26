#include "fleet.h"
#include <iostream>
using namespace std;

class Tester {
public:
    bool testAVLBalance();
    bool testBSTProperty();
    bool testSplayAtRoot();
    bool testSplayHeightCorrect();
    bool testBSTRemoveNormal();
    bool testBSTRemoveEdge();
    bool testAVLAfterRemovals();
    bool testBSTAndAVLOrderAfterRemovals();
    bool testBSTHeightsAfterRemovals();
    bool testAssignmentOperator();
    bool testAssignmentEmptyToEmpty();
};

bool checkHeightsAndBalance(Ship* node, bool& isBalanced) {
    if (!node) return true;
    bool leftBalanced = true, rightBalanced = true;
    int lh = (node->getLeft()) ? node->getLeft()->getHeight() : -1;
    int rh = (node->getRight()) ? node->getRight()->getHeight() : -1;
    if (abs(lh - rh) > 1) isBalanced = false;
    int expectedHeight = max(lh, rh) + 1;
    if (node->getHeight() != expectedHeight) return false;
    return checkHeightsAndBalance(node->getLeft(), isBalanced) && checkHeightsAndBalance(node->getRight(), isBalanced);
}

bool checkBSTOrder(Ship* node, int min, int max) {
    if (!node) return true;
    if (node->getID() <= min || node->getID() >= max) return false;
    return checkBSTOrder(node->getLeft(), min, node->getID()) && checkBSTOrder(node->getRight(), node->getID(), max);
}

bool Tester::testAVLBalance() {
    Fleet f(AVL);
    for (int i = 0; i < 300; ++i) f.insert(Ship(MINID + i));
    bool balanced = true;
    return checkHeightsAndBalance(f.m_root, balanced) && balanced;
}

bool Tester::testBSTProperty() {
    Fleet f(BST);
    for (int i = 0; i < 100; ++i) f.insert(Ship(MINID + i));
    return checkBSTOrder(f.m_root, MINID - 1, MAXID + 1);
}

bool Tester::testSplayAtRoot() {
    Fleet f(SPLAY);
    f.insert(Ship(12345));
    f.insert(Ship(23456));
    f.insert(Ship(34567));
    return f.m_root && f.m_root->getID() == 34567 && checkBSTOrder(f.m_root, MINID - 1, MAXID + 1);
}

bool Tester::testSplayHeightCorrect() {
    Fleet f(SPLAY);
    f.insert(Ship(12345));
    f.insert(Ship(23456));
    f.insert(Ship(34567));
    bool dummy = true;
    return checkHeightsAndBalance(f.m_root, dummy);
}

bool Tester::testBSTRemoveNormal() {
    Fleet f(BST);
    f.insert(Ship(20000));
    f.insert(Ship(25000));
    f.insert(Ship(30000));
    f.remove(25000);
    return checkBSTOrder(f.m_root, MINID - 1, MAXID + 1);
}

bool Tester::testBSTRemoveEdge() {
    Fleet f(BST);
    f.insert(Ship(12345));
    f.remove(12345);
    return f.m_root == nullptr;
}

bool Tester::testAVLAfterRemovals() {
    Fleet f(AVL);
    for (int i = 0; i < 300; ++i) f.insert(Ship(MINID + i));
    for (int i = 0; i < 150; ++i) f.remove(MINID + i);
    bool balanced = true;
    return checkHeightsAndBalance(f.m_root, balanced) && balanced;
}

bool Tester::testBSTAndAVLOrderAfterRemovals() {
    Fleet f1(BST);
    Fleet f2(AVL);
    for (int i = 0; i < 100; ++i) {
        f1.insert(Ship(MINID + i));
        f2.insert(Ship(MINID + i));
    }
    for (int i = 0; i < 50; ++i) {
        f1.remove(MINID + i);
        f2.remove(MINID + i);
    }
    return checkBSTOrder(f1.m_root, MINID - 1, MAXID + 1) && checkBSTOrder(f2.m_root, MINID - 1, MAXID + 1);
}

bool Tester::testBSTHeightsAfterRemovals() {
    Fleet f(BST);
    for (int i = 0; i < 100; ++i) f.insert(Ship(MINID + i));
    for (int i = 0; i < 50; ++i) f.remove(MINID + i);
    bool dummy = true;
    return checkHeightsAndBalance(f.m_root, dummy);
}

bool Tester::testAssignmentOperator() {
    Fleet f1(BST);
    f1.insert(Ship(11111));
    f1.insert(Ship(22222));
    Fleet f2;
    f2 = f1;
    return checkBSTOrder(f2.m_root, MINID - 1, MAXID + 1);
}

bool Tester::testAssignmentEmptyToEmpty() {
    Fleet f1;
    Fleet f2;
    f1 = f2;
    return f1.m_root == nullptr;
}

int main() {
    Tester t;

    // For each test, print "pass" or "fail" depending on the result                                                                                                              
    cout << "testAVLBalance: ";
    if (t.testAVLBalance()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testBSTProperty: ";
    if (t.testBSTProperty()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testSplayAtRoot: ";
    if (t.testSplayAtRoot()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testSplayHeightCorrect: ";
    if (t.testSplayHeightCorrect()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testBSTRemoveNormal: ";
    if (t.testBSTRemoveNormal()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testBSTRemoveEdge: ";
    if (t.testBSTRemoveEdge()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testAVLAfterRemovals: ";
    if (t.testAVLAfterRemovals()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testBSTAndAVLOrderAfterRemovals: ";
    if (t.testBSTAndAVLOrderAfterRemovals()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testBSTHeightsAfterRemovals: ";
    if (t.testBSTHeightsAfterRemovals()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testAssignmentOperator: ";
    if (t.testAssignmentOperator()) cout << "pass" << endl;
    else cout << "fail" << endl;

    cout << "testAssignmentEmptyToEmpty: ";
    if (t.testAssignmentEmptyToEmpty()) cout << "pass" << endl;
    else cout << "fail" << endl;

    return 0;
}
