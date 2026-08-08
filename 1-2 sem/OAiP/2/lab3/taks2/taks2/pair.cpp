template <typename T1 , typename T2>
struct pair
{
    T1 first_;
    T2 second_;
    pair()
    {
        first_= T1();
        second_ = T2();
    }
    pair(T1 first_,T2 second_)
    {
        this->first_ = first_;
        this->second_ = second_;
    }
    T1 first()
    {
        return first_;
    }
    T2 second()
    {
        return second_;
    }
    pair<T1,T2> values()
    {
        return pair(first_,second_);
    }
    pair<T1,T2> operator=(pair<T1,T2> other)
    {
        first_ = other.first();
        second_ = other.second();
        return *this;
    }
};
template <typename T1 , typename T2>
pair<T1,T2> make_pair(T1 value1 , T2 value2)
{
    return pair<T1,T2>(value1 , value2);
}
