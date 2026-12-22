#include <iostream>
#include <stdexcept>
class Node 
{
    public:
    int val_;
    Node *next_;

    Node (int num=0):val_(num),next_(nullptr) {};
};

class cir_clink
{
    public:
    cir_clink ()
    {
        head_=new Node ();
        head_->next_=head_;
    };                                                                                                                                                                                                                                                                                                                                                                    

    ~cir_clink ()
    {
        Node *cur=head_->next_;
        while (cur!=head_)
        {
            Node *next=cur->next_;
            delete cur;
            cur=next;
        }
        delete head_;
        head_=nullptr;
    }

    void insert_tail (int val)
    {
        Node *new_node=new Node (val);
        Node *cur=head_->next_;
        while (cur->next_!=head_)
        {
            cur=cur->next_;
        }

        cur->next_=new_node;
        new_node->next_=head_;
    }

    void insert_head (int val)
    {
        Node *new_node=new Node(val);
        Node *cur=head_->next_;
        head_->next_=new_node;
        new_node->next_=cur;
    }

    void show () const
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
    cir_clink a;
    a.insert_tail (1);
    a.insert_tail (2);
    a.insert_tail (3);
    a.insert_head (1);
    a.insert_head (2);
    a.insert_head (3);
    a.show ();
}