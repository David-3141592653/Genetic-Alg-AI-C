#ifndef NETWORK_H
#define NETWORK_H

#include "Node.hpp"
#include "Edge.hpp"
#include <vector>

using namespace std;

class Network {
    public:
	    Network(const int num_in, const int num_out, const int num_mid_lay, const int num_mid);
        vector<Node> get_inputs() const;
        vector<vector<Node>> get_middle() const;
        vector<Node> get_outputs() const;
    private:
        const int num_input_nodes;
        const int num_output_nodes;
	    const int num_middle_layers;
        const int num_middle_nodes;

        vector<Node> inputs;
        vector<vector<Node>> middle;
        vector<Node> outputs;
};

#endif
