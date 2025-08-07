#ifndef NODE_H
#define NODE_H

class Node {
    public:
        Node(int v = 0, Node* pt = nullptr);
        int get_val();
        Node* get_ptr();
    private:
        int value;
        Node* pointer;
};

#endif
