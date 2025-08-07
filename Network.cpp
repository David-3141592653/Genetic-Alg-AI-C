#include "Node.hpp"
#include "Edge.hpp"
#include "Network.hpp"

#include <vector>

using namespace std;

Network::Network(const int num_in, const int num_out, const int num_mid_lay, const int num_mid) {
    num_input_nodes = num_in;
    num_output_nodes = num_out;
    num_middle_layers = num_mid_lay;
    num_middle_nodes = num_mid;
}
