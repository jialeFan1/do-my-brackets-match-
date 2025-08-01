#ifndef DsVector_H
#define DsVector_H

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

template <typename T>
class DSVector
{
private:
    vector<T> vec;

public:
    bool empty() const
    {
        return vec.empty();
    }

    int size() const
    {
        return vec.size();
    }

    void push(const T &value)
    {
        vec.push_back(value);
    }

    void pop()
    {
        vec.pop_back();
    }

    T &top()
    {
        return vec.back();
    }
};

#endif