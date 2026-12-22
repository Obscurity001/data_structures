#include <iostream>
#include <stdexcept>
struct Node
{
    int val_;
    Node *next_;

    Node (int val=0):val_(val),next_(nullptr) {};
};

class m_queue
{
    public:
    m_queue ()
    {
        head_=new Node ();
    }

    ~m_queue ()
    {
        Node *cur=head_;
        while (cur!=nullptr)
        {
            Node *tar=cur;
            cur=cur->next_;
            delete tar;
        }
    }

    bool empty () const
    {
        if (head_->next_==nullptr)
        {
            return true;
        }
        return false;
    }

    void push (int val)
    {
        Node *new_node=new Node (val);
        Node *next=head_->next_;
        head_->next_=new_node;
        new_node->next_=next;
    }

    void pop ()
    {
        if (empty ())
        {
            throw std::runtime_error ("队列已空");
        }

        Node *pre=head_;
        Node *cur=head_->next_;
        while (cur->next_!=nullptr)
        {
            pre=pre->next_;
            cur=cur->next_;
        }
        pre->next_=nullptr;
        delete cur;
    }

    int top ()
    {
        if (empty ())
        {
            throw std::runtime_error ("队列已空");
        }

        Node *cur=head_;
        while (cur->next_!=nullptr)
        {
            cur=cur->next_;
        }
        return cur->val_;
    }

    private:
    Node *head_;
    Node *tail_;
};

int main()
{

}