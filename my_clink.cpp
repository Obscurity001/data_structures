#include <iostream>
#include <stdexcept>
//链表不宜使用智能指针，故全篇使用裸指针解决
//后续其他链表形式全部同理

class Node
{
    public:
    Node (int data=0):data_(data),next_(nullptr){}

    public:
    int data_;
    Node *next_;
};


//因为单向链表是基础我们多实现一点功能
//后续其他类型仅实现最基础的插入元素
class Clink
{
    public:
    Clink ()
    {
        head_=new Node();
    }

    ~Clink ()
    {
        //释放一下
        Node *cur=head_;
        while (cur!=nullptr)
        {
            Node *temp=cur;
            cur=cur->next_;
            delete temp;
        }
    }

    void insert_tail (int val)
    {
        //新的节点
        Node *new_node=new Node(val);

        //找尾节点
        Node *cur=head_;
        while (cur->next_!=nullptr)
        {
            cur=cur->next_;
        }

        //接上尾节点
        cur->next_=new_node;
    }

    void insert_head (int val)
    {
        Node *new_node=new Node(val);

        new_node->next_=head_->next_;
        head_->next_=new_node;
    }

    void show ()
    {
        Node *cur=head_;
        cur=cur->next_;

        while (cur!=nullptr)
        {
            std::cout<<cur->data_<<" ";
            cur=cur->next_;
        }

        std::cout<<std::endl;
    }

    //找第pos个有效数据
    void print (int pos)
    {
        if (pos<=0)
        {
            throw std::invalid_argument("有效数据的数量必须大于0");
        }

        int count {0};
        Node *cur=head_;

        while (count!=pos&&cur!=nullptr)
        {
            cur=cur->next_;
            count++;
        }

        if (cur==nullptr)
        {
            std::invalid_argument("不存在这么多有效数据");
        }

        std::cout<<cur->data_<<std::endl;
    }

    void erase_p (int pos)
    {
        if (pos<0)
        {
            throw std::invalid_argument("有效数据的数量应大于0");
        }

        //找前一个
        int count {0};
        Node *cur=head_;

        while (cur!=nullptr&&count!=pos-1)
        {
            cur=cur->next_;
            count++;
        }

        if (cur==nullptr||cur->next_==nullptr)
        {
            throw std::invalid_argument("没有这么多有效数据");
        }

        Node *tar=cur->next_;
        cur->next_=cur->next_->next_;
        delete tar;
    }

    void erase_v (int val)
    {
        Node *cur=head_;

        while (cur->next_!=nullptr)
        {
            if (cur->next_->data_==val)
            {
                Node *tar=cur->next_;
                cur->next_=tar->next_;
                delete tar;
                return ;
            } else
            {
            cur=cur->next_;
            }
        }
    }

    void erase_all (int val)
    {
        Node *cur=head_;

        while (cur!=nullptr)
        {
            if (cur->next_->data_==val)
            {
                Node *tar=cur->next_;
                cur->next_=tar->next_;
                delete tar;
            }
            cur=cur->next_;
        }
    }

    bool exist (int val)
    {
        Node *cur=head_->next_;

        while (cur!=nullptr)
        {
            if (cur->data_==val)
            {
                return true;
            }
            cur=cur->next_;
        }

        return false;
    }

    void reverse ()
    {
        Node *pre=nullptr;
        Node *cur=head_->next_;

        while (cur!=nullptr)
        {
            Node *next=cur->next_;
            cur->next_=pre;
            pre=cur;
            cur=next;
        }

        head_->next_=pre;
    }

    int last (int pos)
    {
        if (pos<=0)
        {
            throw std::invalid_argument("无效数据");
        }

        Node *count=head_;
        for (int i=0;i<pos&&count!=nullptr;i++)
        {
            count=count->next_;
        }

        if (count==nullptr)
        {
            throw std::invalid_argument("无效数据");
        }

        Node *tar=head_;
        while (count!=nullptr)
        {
            count=count->next_;
            tar=tar->next_;
        }

        return tar->data_;
    }

    void merge_order (Clink &other)
    {
        Node *p1=head_->next_;
        Node *p2=other.head_->next_;
        Node *cur=head_;

        while (p1!=nullptr&&p2!=nullptr)
        {
            if (p1->data_<=p2->data_)
            {
                cur->next_=p1;
                p1=p1->next_;
            } else
            {
                cur->next_=p2;
                p2=p2->next_;
            }
            cur=cur->next_;
        }

        if (p1!=nullptr)
        {
            cur->next_=p1;
        } else
        {
            cur->next_=p2;
        }

        other.head_->next_=nullptr;
    }

    bool exist_cir ()
    {
        if (head_->next_==nullptr||head_->next_->next_==nullptr)
        {
            return false;
        }

        Node *fast=head_->next_;
        Node *slow=head_->next_;

        while (fast!=nullptr&&fast->next_!=nullptr)
        {
            slow=slow->next_;
            fast=fast->next_->next_;

            if (fast==slow)
            {
                return true;
            }
        }
        return false;
    }

    int cir ()
    {
        if (head_->next_==nullptr||head_->next_->next_==nullptr)
        {
            throw std::invalid_argument ("不存在环形链表");
        }

        Node *fast=head_->next_;
        Node *slow=head_->next_;

        while (fast!=nullptr&&fast->next_!=nullptr)
        {
            fast=fast->next_->next_;
            slow=slow->next_;

            if (fast==slow)
            {
                fast=head_->next_;
                int pos {1};
                while (fast!=slow)
                {
                    fast=fast->next_;
                    slow=slow->next_;
                    pos++;
                }
                return pos;
            }
        }
        throw std::invalid_argument ("不存在环形链表");
    }

    Node *crossed (Clink &other)
    {
        Node *p1=head_;
        Node *p2=other.head_;

        if (p1->next_==nullptr||p2->next_==nullptr)
        {
            return nullptr;
        }

        p1=p1->next_;
        p2=p2->next_;
        while (p1!=p2)
        {
            if (p1==nullptr)
            {
                p1=other.head_->next_;
            } else
            {
                p1=p1->next_;
            }

            if (p2==nullptr)
            {
                p2=head_->next_;
            } else
            {
                p2=p2->next_;
            }
        }
        return p1;
    }

    void erase_last (int k)
    {
        if (k<=0)
        {
            throw std::runtime_error ("无效数据");
        }

        Node *fast=head_;
        Node *slow=head_;

        int count {0};
        for (count=0;(count<k+1)&&fast!=nullptr;count++)
        {
            fast=fast->next_;
        }
        if (fast==nullptr&&count!=k+1)
        {
            throw std::runtime_error ("无效数据");
        }

        while (fast!=nullptr)
        {
            fast=fast->next_;
            slow=slow->next_;
        }

        Node *tar=slow->next_;
        slow->next_=slow->next_->next_;
        delete tar;
    }

    void rotate (int k)
    {
        int count {0};
        Node *new_tail=head_;

        while (new_tail->next_!=nullptr)
        {
            new_tail=new_tail->next_;
            count++;
        }

        k=k%count;
        if (k==0) return ;
        new_tail=head_;

        for (int i=0;i<count-k;i++)
        {
            new_tail=new_tail->next_;
        }

        Node *new_first=new_tail->next_;
        new_tail->next_=nullptr;
        Node *breakpoint=head_->next_;
        head_->next_=new_first;
        Node *first=head_->next_;

        while (first->next_!=nullptr)
        {
            first=first->next_;
        }
        first->next_=breakpoint;
    }

    private:
    Node *head_;
};

int main()
{
    Clink c;
    c.insert_tail (1);
    c.insert_tail (2);
    c.insert_tail (3);
    c.insert_tail (4);
    c.insert_tail (5);
    c.rotate (2);
    c.show ();
}
