#include "iostream"
#pragma once
#include "vector"

using namespace std;

struct Verticie {
    public:
    string value;
    vector<Aresta*> incidents;

    Verticie(string v) {
        this->value = v;
    }
};