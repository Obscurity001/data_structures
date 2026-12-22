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

class cir_doubly_clink
{
    public:
    cir_doubly_clink ()
    {
        head_=new Node ();
        head_->pre_=head_;
        head_->next_=head_;
    }

    ~cir_doubly_clink ()
    {
        Node *cur=head_->next_;
        while (cur!=nullptr)
        {
            Node *next=cur->next_;
            delete cur;
            cur=next;
        }
        delete head_;
        head_=nullptr;
    }

    void insert_head (int val)
    {
        Node *new_node=new Node (val);
        Node *cur=head_->next_;
        head_->next_=new_node;
        new_node->next_=cur;
        cur->pre_=new_node;
        new_node->pre_=head_;
    }

    void insert_tail (int val)
    {
        Node *new_node=new Node (val);
        Node *cur=head_->pre_;
        new_node->pre_=cur;
        head_->pre_=new_node;
        new_node->next_=head_;
        cur->next_=new_node;
    }

    void show ()
    {
        Node *cur=head_->next_;
        while (cur!=head_)
        {
            std::cout<<cur->val_<<" ";
            cur=cur->next_;
        }
        std::cout<<std::endl;
    }

    private:
    Node *head_;
};

int main()
{
    cir_doubly_clink a;
    a.insert_tail (1);
    a.insert_tail (2);
    a.insert_tail (3);
    a.insert_head (1);
    a.insert_head (2);
    a.insert_head (3);
    a.show ();
}