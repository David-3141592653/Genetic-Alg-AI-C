#ifndef NETWORK_H
#define NETWORK_H

class Network {
public:
	Network(int num_in, int num_out, int num_mid_lay, int num_mid);
private:
	int num_input_nodes;
	int num_output_nodes;
	int num_middle_layers;
	int num_middle_nodes;
};

#endif
