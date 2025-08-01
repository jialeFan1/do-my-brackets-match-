// Implement a stack based on an array.
#ifndef DSSTACK_H
#define DSSTACK_H

#include <iostream>
#include <fstream>
#include <map>
#include "DSList.h"

using namespace std;

template <typename T>
class DSStack
{
private:
    DSList<T> list;

public:
    bool empty() const
    {
        return list.empty();
    }

    int size() const
    {
        return list.size();
    }

    void push(const T &value)
    {
        list.push_front(value);
    }

    void pop()
    {
        list.pop_front();
    }

    T &top()
    {
        return list.front();
    }


};

#endif