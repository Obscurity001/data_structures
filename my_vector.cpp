#include <iostream>
#include <stdexcept>
#include <memory>

//正常代码使用智能指针，注释掉的为裸指针写法
class my_array
{
    public:
    my_array (int size=10):m_cap(size),m_cur(0)
    {
        if (size<=0)
        {
            throw std::invalid_argument ("请输入大于零的数组容量");
        }

        mp_array=std::make_unique<int[]> (size);
    }
    /*
    my_array (int size=10):m_cap(size),m_cur(0)
    {
        if (size<=0)
        {
            throw std::invalid_argument ("请输入大于零的数组容量");
        }

        mpp_array=new int[size];
    }

    ~my_array ()
    {
        delete[] mp_array;
        mp_array=nullptr;
    }
    */

    void push_back (int val)
    {
        if (m_cur==m_cap)
        {
            extend ();
        }
        mp_array[m_cur]=val;
        m_cur++;
    }

    void pop_back ()
    {
        if (m_cur==0)
        {
            return;
        }
        m_cur--;
    }

    int find (int val) const
    {
        for (int i=0;i<m_cur;i++)
        {
            if (mp_array[i]==val)
            {
                return i;
            }
        }
        return -1;
    }

    void erase (int pos)
    {
        if (pos<0||pos>=m_cur)
        {
            throw std::out_of_range("下标越界");
        }

        for (int i=pos+1;i<m_cur;i++)
        {
            mp_array[i-1]=mp_array[i];
        }
        m_cur--;
    }

    void insert(int val,int pos)
    {
        if (pos<0||pos>m_cur)
        {
            throw std::out_of_range("下标越界");
        }

        if ((m_cur==m_cap))
        {
            extend();
        }

        for (int i=m_cur-1;i>pos-1;i--)
        {
            mp_array[i+1]=mp_array[i];
        }
        mp_array[pos]=val;
        m_cur++;
    }

    int size () const
    {
        return m_cur;
    }

    int &operator[](int pos)
    {
        if (pos<0||pos>=m_cur)
        {
            throw std::out_of_range("下标越界");
        }

        return mp_array[pos];
    }

    const int &operator[](int pos) const
    {
        if (pos<0||pos>=m_cur)
        {
            throw std::out_of_range("下标越界");
        }

        return mp_array[pos];
    }

    private:
    void extend ()
    {
        int new_cap=m_cap*2;
        auto new_array=std::make_unique<int[]> (new_cap);

        for (int i=0;i<m_cur;i++)
        {
            new_array[i]=mp_array[i];
        }

        mp_array=std::move(new_array);
        m_cap=new_cap;
    }
    /*
    void extend ()
        int new_cap=m_cap*2;
        int *new_array=new int[new_cap];

        for (int i=0;i<m_cur;i++)
        {
            new_array[i]=mp_array[i];
        }

        delete[] mp_array;
        mp_array=new_array;
        m_cap=new_cap;
    */
    private:
    int m_cap;
    int m_cur;
    std::unique_ptr<int[]> mp_array;
    //int *mp_array;
};

int main()
{
    my_array a(3);
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    a.push_back(4);

    for (int i=0;i<a.size();i++)
    {
        std::cout<<a[i]<<std::endl;;
    }
}