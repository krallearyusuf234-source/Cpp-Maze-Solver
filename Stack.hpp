#ifndef STACK_HPP
#define STACK_HPP

#include <iostream>
using namespace std;

template <typename Object>
struct Dugum {
    Object item;
    Dugum<Object> *ileri;

    Dugum(const Object& item, Dugum<Object> *ileri = NULL) {
        this->item = item;
        this->ileri = ileri;
    }
};

template <typename Object>
class Stack {
private:
    Dugum<Object> *topOfStack;

public:
    Stack() {
        topOfStack = NULL;
    }

    bool isEmpty() const {
        return topOfStack == NULL;
    }

    void push(const Object& item) {
        topOfStack = new Dugum<Object>(item, topOfStack);
    }

    void pop() {
        if (isEmpty()) return;
        Dugum<Object> *tmp = topOfStack;
        topOfStack = topOfStack->ileri;
        delete tmp;
    }

    const Object& top() const {
        return topOfStack->item;
    }

    Object topAndPop() {
        Object topItem = top();
        pop();
        return topItem;
    }

    void makeEmpty() {
        while (!isEmpty()) {
            pop();
        }
    }

    ~Stack() {
        makeEmpty();
    }
};

#endif
