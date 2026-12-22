#include <iostream>
#include <stdexcept>
class m_stack
{
    public:
    m_stack (int size=10):m_cap(size)
    {
        if (size<=0)
        {
            throw std::runtime_error("无效栈容量");
        }
        mp_stack=new int[m_cap];
    }

    ~m_stack ()
    {
        delete[] mp_stack;
        mp_stack=nullptr;
    }

    void push (int val)
    {
        if (m_top==m_cap)
        {
            expand ();
        }
        mp_stack[m_top]=val;
        m_top++;
    }

    void pop ()
    {
        if (m_top==0)
        {
            throw std::runtime_error("已经删完了。。。");
        }

        m_top--;
    }

    int top () const
    {
        if (m_top==0)
        {
            throw std::runtime_error("已经完了。。。");
        }

        return mp_stack[m_top-1];
    }

    int size () const
    {
        return m_top;
    }

    private :
    void expand ()
    {
        int new_cap=m_cap*2;
        int *new_stack= new int[new_cap];

        for (int i=0;i<m_top;i++)
        {
            new_stack[i]=mp_stack[i];
        }

        delete[] mp_stack;
        mp_stack=new_stack;
        m_cap=new_cap;
    }

    private:
    int *mp_stack;
    int m_top {0};
    int m_cap;
};

int main()
{
    m_stack a(1);
    a.push (1);
    a.push (2);
    a.pop ();
    a.top ();
    int s=a.size ();
    std::cout<<s;
}