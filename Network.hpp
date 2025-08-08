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

        double get_fitness() const;

        void add_edge(Node& from, Node& to, double weight = 0);

        void propagate(); // propagate layer by layer: propagate all middle layers one by one,
                          // then propagate output layers
                          //
                          // input layers assumed to be correct 
                          // (depends on the interface and setting which we're applying the AI in)
        
        /*
         * The following functions will not be implemented in any specific way here,
         * as this is designed to be applicable to any program involving an AI learning
         * via Genetic Algorithm. Implementing an AI will simply involve overwriting
         * these methods to get the inputs and calculate fitness based on the specific situation,
         * be it a game, feature selection, route planning, etc.
         */

        void set_inputs();
        void set_fitness();

    private:
        const int num_input_nodes;
        const int num_output_nodes;
	    const int num_middle_layers;
        const int num_middle_nodes;

        vector<Node> inputs;
        vector<vector<Node>> middle;
        vector<Node> outputs;

        double fitness;
};

#endif
