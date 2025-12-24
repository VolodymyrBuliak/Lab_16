#ifndef NODES_H
#define NODES_H

#include <memory>
#include <iostream>
#include "Capacitor.h"

struct ChildB; 

struct ChildA {
    std::shared_ptr<ChildB> ptrB;
    ~ChildA();
};

struct ChildB {
    std::weak_ptr<ChildA> ptrA;
    ~ChildB();
};

inline ChildA::~ChildA() { std::cout << "  [ChildA] Знищено\n"; }
inline ChildB::~ChildB() { std::cout << "  [ChildB] Знищено\n"; }

class ListNode {
public:
    std::shared_ptr<Capacitor> data;
    std::shared_ptr<ListNode> next;
    std::weak_ptr<ListNode> prev;

    ListNode(std::shared_ptr<Capacitor> cap) : data(cap) {}
    ~ListNode() { std::cout << "  [ListNode] Вузол списку видалено.\n"; }
};

#endif