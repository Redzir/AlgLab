#include <iostream>
#include <new>
#include <fstream>
#include <chrono>
#include <algorithm>

template<class T>
void swap(T& first, T& second) {
    T tmp = std::move(first);
    first = std::move(second);
    second = std::move(tmp);
}

template<class T>
void right_shift(T* first, int size) {
    for (int i = size - 1; i >= 0; --i) {
        first[i + 1].~T();
        new(&first[i + 1]) T{std::move(first[i])};
    }
    first->~T();
}

template<class T>
void print_arr(T* first, int size) {
    for (int i = 0; i < size; ++i) {
        std::cout << first[i] << ' ';
    }
    std::cout << '\n';
}
template<class T>
void print_param(T param, const char* text) {
    std::cout << text << ':' << ' ' << param << std::endl;
    std::cout << '\n';
}

template<class T, class Compare>
void insertion_sort(T* first, T* last, Compare comp) {
    int sortEndIndex = 1;
    int size = last - first;
    for (int i = 1; i < size; ++i) {
        T tmp{ std::move(first[i]) };
        for (int j = 0; j <= sortEndIndex; ++j) {
            if (comp(tmp, first[j]) || j==sortEndIndex) {
                right_shift(&first[j], sortEndIndex - j);
                new(&first[j]) T{ tmp };
                ++sortEndIndex;
                break;
            }
        }
    }
}

template<class T, class Compare>
int getMediana(int begin, int end, T* first, Compare comp) {
    int bottom = begin;
    int top = end;
    int middle = (top - bottom) / 2;
    if (comp(first[middle], first[bottom])) {
        swap(middle, bottom);
    }
    if (comp(first[top], first[middle])) {
        swap(top,middle);   
    }
    if (comp(first[middle], first[bottom])) {
        swap(middle, bottom);
    }
    return middle;
}

int min_insertion_size = 32;

template<class T, class Compare>
void sort(T* first, T* last, Compare comp) {
    if ((last - first) < min_insertion_size) {
        insertion_sort(first,last,comp);
        return;
    }

    int mediana;

    int supIndex;

    int swapIndex;
    int end = last - first;
    int begin = 0;

    int beginSmall;
    int endSmall;
    while(end - begin > 1) {
        swapIndex = begin;
        mediana = getMediana(0, end - begin - 1, &first[begin], comp);
        supIndex = begin + mediana;
        for (int i = begin; i < end; ++i) {
            if (comp(first[i], first[supIndex])) {

                swap(first[swapIndex], first[i]);

                if (supIndex == swapIndex) {
                    supIndex = i;
                }

                ++swapIndex;
            }
        }

        swap(first[swapIndex], first[supIndex]);
        supIndex = swapIndex;
        

        beginSmall = begin;
        endSmall = supIndex;
        begin = supIndex+1;

        if (supIndex > end - begin) {
            swap(begin, beginSmall);
            swap(end, endSmall);
        }
        
        sort(&first[beginSmall], &first[endSmall], comp);
    } 
    
}

template<class T, class Compare>
bool check_sort(T* begin, T* end, Compare comp) {
    for (T* it = begin+1; it != end; ++it) {
        if (comp(*it,*it-1)) {
            return false;
        }
    }
    return true;
}

int main()
{
    const int C = 100;
    int a[C];
    for (int i = 0; i < C; ++i) {
        a[i] = rand() % 100;
        std::cout << a[i] << ' ';
    }
    std::cout << std::endl << std::endl;

    auto f = [](int a, int b) {return a < b;};

    sort(a, a + C, f);

    for (int i = 0; i < C; ++i) {
        std::cout << a[i] << ' ';
    }


    std::cout << std::endl;
    if (check_sort(a, a+C,f)) {
        std::cout << "TRUE\n";
    }
    else {
        std::cout << "FALSE\n";
    }

    std::ofstream file("results.csv");
    file << "count,qsort,insertion_sort\n";
    for (int c = 0; c < 100; ++c) {
        int* arr1 = new int[c];
        int* arr2 = new int[c];
        for (int i = 0; i < c; i++) {
            arr1[i] = rand() % 100;
            arr2[i] = arr1[i];
        }
        std::sort(arr1, arr1 + c, [](int a, int b) {return b < a;});
        std::sort(arr2, arr2 + c, [](int a, int b) {return b < a;});

        file << c << ',';

        auto start = std::chrono::steady_clock::now();
        
        sort(arr1, arr1 + c, f);

        auto end = std::chrono::steady_clock::now();

        std::chrono::duration<double> elapsed = end - start;

        file << elapsed.count() << ',';

        start = std::chrono::steady_clock::now();

        insertion_sort(arr2, arr2 + c, f);

        end = std::chrono::steady_clock::now();

        elapsed = end - start;

        file << elapsed.count() << '\n';

        delete[] arr1;
        delete[] arr2;
    }

}
