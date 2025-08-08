#ifndef GENERATION_H
#define GENERATION_H

#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"

#include <vector>

using namespace std;

// template: the Generation can have whatever subtype of Network the user wishes to implement

template<typename Net>

class Generation {
    public:
        Generation(int size = 1000);
        vector<Net> get_networks() const;
    private:
        vector<Net> networks;
};

#endif

