#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"
#include "Generation.hpp"

#include <vector>

using namespace std;

template<typename Net>
Generation<Net>::Generation(int size) {
    networks = vector<Net>(size, Net());
}

template<typename Net>
vector<Net> Generation<Net>::get_networks() const {
    return networks;
}
