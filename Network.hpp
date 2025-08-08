#ifndef NETWORK_H
#define NETWORK_H

#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"

#include <vector>

using namespace std;

class Network {
    public:
	    Network(int num_in, int num_out, int num_mid_lay, int num_mid);
        vector<Node> get_inputs() const;
        vector<vector<Node>> get_middle() const;
        vector<Node> get_middle_col_index(int i) const;
        vector<Node> get_outputs() const;

        void add_edge(Node& from, Node& to, double weight = 0);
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
