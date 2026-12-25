#include <iostream>
#include <new>
#include <vector>
#include <string>

template<class T>
void right_shift(T* first, int length) {
    for (int i = length; i >= 0; --i) {
        new(&first[i + 1]) T{ std::move(first[i]) };
        first[i].~T();
    }
    first->~T();
}

template<class T>
void left_shift(T* first, int length) {
    for (int i = 0; i < length; ++i) {
        first[i - 1].~T();
        new(&first[i - 1]) T{ std::move(first[i]) };
    }
    (first+length-1)->~T();
}

template<class T>
class Array final {
private:
    class Iterator {
        T* pointer_;
        int size_;
        bool isReverse_;
    public:
        Iterator(T* pointer, int size, bool isReverse = false) : pointer_{ pointer }, size_{ size }, isReverse_{ isReverse } {}
        const T& get() const {
            return *pointer_;
        }
        void set(const T& value) {
            *pointer_ = value;
        }
        void next() {
            if (isReverse_) {
                --pointer_;
            }
            else {
                ++pointer_;
            }
            
            --size_;
        }
        bool hasNext() const {
            return size_ != 0;
        }

        bool operator !=(const Iterator& rhs) {
            return (pointer_ != rhs.pointer_) && (size_ != rhs.size_);
        }
        Iterator& operator++() {
            next();
            return *this;
        }
        Iterator operator++(int) {
            Iterator old = *this;
            this->operator++();
            return old;
        }
        T operator*() {
            return *pointer_;
        }
        int operator-(const T& rhs) {
            return pointer_ - rhs.pointer_;
        }
    };
    class ConstIterator final : public Iterator  {
        void set(const T& value) = delete;
    public:
        ConstIterator(T* pointer, int size, bool isReverse) : Iterator {pointer, size, isReverse } {}
    };

    void recapacity() {
        capacity_ = CAPACITY_GROW_COEF * capacity_;
        buff_ = static_cast<T*>(std::realloc(buff_, capacity_*sizeof(T)));
    }

    int capacity_;
    int size_;
    T* buff_;

    constexpr static const int CAPACITY_GROW_COEF = 2;
    static const int DEFAULT_CAPACITY = 16;
public:
    Array() : Array{ DEFAULT_CAPACITY } {}
    explicit Array(int capacity) : capacity_{ capacity }, size_{ 0 } {
        buff_ = static_cast<T*>(std::malloc(capacity_*sizeof(T)));
    }
    ~Array() {
        for (int i = 0; i < size_; ++i) {
            buff_[i].~T();
        }
        free(buff_);
    }

    int insert(const T& value) {
        if (capacity_ == size_) {
            recapacity();
        }
        new(&buff_[size_]) T(std::move(value));
        ++size_;
        return size_;
    }
    int insert(int index, const T& value) {
        if (capacity_ == size_) {
            recapacity();
        }
        right_shift(&buff_[index], size_ - index - 1);
        new(&buff_[index]) T(std::move(value));
        ++size_;
        return index;
    }

    void remove(int index) { 
        left_shift(buff_ + index + 1, size_ - index - 1);
        buff_[size_-1].~T();
        --size_;
    }
    const T& operator[](int index) const {
        return buff_[index];
    }
    T& operator[](int index) {
        return buff_[index];
    }

    int size() const {
        return size_;
    }

    Iterator iterator() {
        return Iterator(buff_, size_);
    }
    ConstIterator iterator() const {
        return ConstIterator(buff_, size_, false);
    }
    Iterator reverseIterator() {
        return Iterator(&buff_[size_], size_, true);
    }
    ConstIterator reverseIterator() const {
        return ConstIterator(&buff_[size_], size_, true);
    }

    Iterator begin() {
        return iterator();
    }
    ConstIterator cbegin() const {
        return iterator();
    }

    Iterator end() {
        return Iterator(&buff_[size_], 0);
    }
    ConstIterator cend() const {
        return ConstIterator(&buff_[size_], 0);
    }

    Array(const Array& array) : Array{array.capacity_ } {
        for (int i = 0; i < size_; ++i) {
            buff_[i] = array[i];
        }
    }
    Array& operator= (const Array& array) {
        if (this != &array) {
            Array new_array{ array };
            std::swap(*this, new_array);
        }
        return *this;
    }
    Array(Array&& rhs) noexcept : Array{ rhs.capacity_ } {
        rhs.size_ = 0;
        rhs.capacity_ = 0;
        rhs.buff_ = nullptr;
    }
    Array& operator= (Array&& array) noexcept {
        if (this != &array) {
            Array new_array{ std::move(array) };
            std::swap(*this, new_array);
        }

        return *this;
    }
};

//int main() {
//    Array<int> a;
//
//    for (int i = 0; i < 10; ++i) {
//        a.insert(i);
//    }
//
//    for (int i = 0; i < a.size(); ++i) {
//        a[i] *= 2;
//    }
//
//    for (auto it = a.iterator(); it.hasNext(); it.next()) {
//        std::cout << it.get() << ' ';
//    }
//    std::cout << std::endl;
//    a.remove(2);
//
//    for (auto it = a.begin(); it != a.end(); ++it) {
//        std::cout << *it << ' ';
//    }
//    std::cout << std::endl;
//}