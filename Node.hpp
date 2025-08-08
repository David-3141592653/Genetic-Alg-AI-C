#ifndef NODE_H
#define NODE_H

#include "Proto_Node.hpp"
#include "Edge.hpp"

#include <memory>
#include <vector>

using namespace std;

class Node {
    public:
        Node(Proto_Node n = Proto_Node());

        Proto_Node& get_node();
        const Proto_Node& get_node() const;
        
        double get_value() const;
        vector<shared_ptr<Edge>> get_edges_in() const;
        vector<shared_ptr<Edge>> get_edges_out() const;

        void propagate(); // turns value into weighted sum of nodes pointing in
    private:
        Proto_Node node;
        vector<shared_ptr<Edge>> edges_in;
        vector<shared_ptr<Edge>> edges_out;

};

#endif
