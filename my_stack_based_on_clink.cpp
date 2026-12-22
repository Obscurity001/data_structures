#include <iostream>
#include <stdexcept>
struct Node
{
    int val_;
    Node *next_;

    Node (int val=0):val_(val),next_(nullptr) {};
};

class m_stack
{
    public:
    m_stack ()
    {
        head_=new Node ();
    }

    ~m_stack ()
    {
        Node *cur=head_;

        while (cur!=nullptr)
        {
            Node *tar=cur;
            cur=cur->next_;
            delete tar;
        }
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
        Node *tar=head_->next_;
        if (tar==nullptr)
        {
            throw std::runtime_error("已经删完了。。。");
        }
        head_->next_=tar->next_;
        delete tar;
        tar=nullptr;
    }

    int top () const
    {   
        Node *tar=head_->next_;
        if (tar==nullptr)
        {
            throw std::runtime_error("没有数据");
        }
        return tar->val_;
    }

    private:
    Node *head_;
};

int main()
{
    m_stack a;
    a.push (1);
    a.push (2);
    a.pop ();
    int s=a.top ();
    std::cout<<s;
}