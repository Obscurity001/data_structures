#include <iostream>
#include <stdexcept>
class Node
{
    public:
    int val_;
    Node *pre_;
    Node *next_;

    Node (int val=0):val_(val),pre_(nullptr),next_(nullptr) {};
};

class doubly_clink
{
    public:
    doubly_clink ()
    {
        head_=new Node ();
        tail_=new Node ();
        head_->next_=tail_;
        tail_->pre_=head_;
    }

    ~doubly_clink ()
    {
        Node *cur=head_->next_;
        while (cur!=tail_)
        {
            Node *next=cur->next_;
            delete cur;
            cur=next;
        }

        delete head_;
        delete tail_;
        head_=nullptr;
        tail_=nullptr;
    }

    void insert_head (int val)
    {
        Node *new_node=new Node (val);
        Node *next=head_->next_;
        head_->next_=new_node;
        new_node->next_=next;
        new_node->pre_=head_;
        next->pre_=new_node;
    }

    void insert_tail (int val)
    {
        Node *new_node=new Node (val);
        Node *cur=tail_->pre_;
        cur->next_=new_node;
        new_node->next_=tail_;
        tail_->pre_=new_node;
        new_node->pre_=cur;
    }

    void show () const
    {
        Node *cur=head_->next_;
        while (cur!=tail_)
        {
            std::cout<<cur->val_<<" ";
            cur=cur->next_;
        }
        std::cout<<std::endl;
    }

    private:
    Node *head_;
    Node *tail_;
};

int main()
{
    doubly_clink a;
    a.insert_tail (1);
    a.insert_tail (2);
    a.insert_tail (3);
    a.insert_head (1);
    a.insert_head (2);
    a.insert_head (3);
    a.show ();
}