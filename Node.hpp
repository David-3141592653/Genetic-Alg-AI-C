#ifndef NODE_H
#define NODE_H

class Node {
    public:
        Node(int v = 0, Node* pt = nullptr);
        int get_val() const;
        Node* get_ptr() const;
    private:
        int value;
        Node* pointer;
};

#endif
