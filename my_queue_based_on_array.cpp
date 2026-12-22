#include <iostream>
#include <stdexcept>

class m_queue
{
    public:
    m_queue (int size=10):cap_(size)
    {   
        if (size<=0)
        {
            throw std::runtime_error("请输入有效的队列容量");
        }
        mp_queue=new int[size];
    }

    ~m_queue ()
    {
        delete[] mp_queue;
        mp_queue=nullptr;
    }

    void push (int val)
    {
        if (size_==cap_)
        {
            expand ();
        }
        mp_queue[tail_]=val;
        tail_=(tail_+1)%cap_;
        size_++;
    }

    void pop ()
    {
        if (empty ())
        {
            throw std::runtime_error("无数据");
        }
        head_=(head_+1)%cap_;
        size_--;
    }

    bool empty () const
    {
        if (size_==0)
        {
            return true;
        }
        return false;
    }

    int head () const
    {
        if (empty ())
        {
            throw std::runtime_error("无数据");
        }

        return mp_queue[head_];
    }

    int tail () const
    {
        if (empty ())
        {
            throw std::runtime_error("无数据");
        }

        return mp_queue[(tail_-1+cap_)%cap_];
    }

    int size ()
    {
        return size_;
    }

    private:
    void expand ()
    {
        int new_size=2*cap_;
        int *new_queue=new int[new_size];

        for (int i=0;i<cap_;i++)
        {
            new_queue[i]=mp_queue[(head_+i)%cap_];
        }

        delete[] mp_queue;
        mp_queue=new_queue;

        head_=0;
        tail_=size_;
        cap_=new_size;
    }


    private:
    int *mp_queue;
    int head_ {0};
    int tail_ {0};
    int cap_;
    int size_ {0};
};

int main()
{
    m_queue q;
    q.push (10);
    q.push (20);
    q.push (30);
    q.push (40);
    int a=q.head ();
    q.pop ();
    int b=q.head ();
    std::cout<<a<<" "<<b<<std::endl;
}