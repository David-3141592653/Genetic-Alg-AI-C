#ifndef EDGE_H
#define EDGE_H

#include "Proto_Node.hpp"

class Edge {
    public:
        // creates an edge and adds it to the from node's edges_out and the to node's edges_in
        Edge(Proto_Node *f, Proto_Node *t, double w = 0);
        Proto_Node* get_from() const;
        Proto_Node* get_to() const;
        double get_weight() const;

        void set_weight(double w);
    private:
        Proto_Node *from;
        Proto_Node *to;
        double weight;
};

#endif

