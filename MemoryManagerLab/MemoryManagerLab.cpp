// MemoryManagerLab.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include "windows.h"

constexpr int MAX_SEGMENT_SIZE = 1024*1024;
constexpr int ALIGNED = 8;

size_t roundToAligned(size_t n) {
    if (n < ALIGNED) {
        return ALIGNED;
    }
    else if (n % ALIGNED == 0) {
        return n;
    }
    else {
        return n / ALIGNED * ALIGNED + ALIGNED;
    }
}

class SystemAllocator {
    void* addresses[1024];
    size_t size[1024];
    int len;
public:
    void init(size_t, void*) {
        return;
    }
    void* alloc(size_t n) {
        auto result = VirtualAlloc(NULL, n, MEM_COMMIT, PAGE_READWRITE);
        addresses[len] = result;
        size[len] = n;
        if (len < 1024) {
            ++len;
        }
        
        return result;
    }
    void free(void* p) {
        --len;
        VirtualFree(p, 0, MEM_RELEASE);
    }
    void dumpStat() {
        dumpBlocks();
    }
    void dumpBlocks() {
        std::cout << "System allocator blocks\n";
        for (int i = 0; i < len; ++i) {
            std::cout << "Address: " << addresses[i] << " Size: " << size[i] << std::endl;
        } 
    }
};

template<class Parent, size_t s>
class FixedSizeAllocator {
    Parent parent_;
    struct Node { Node* next_ = nullptr; }* root_;
    Node* beginAddress_;
    Node* endAddress_;
public:
    void init(size_t beginAdress, void* memory) {
        //std::cout << s << std::endl;
        if (s > MAX_SEGMENT_SIZE) {
            return;
        }
        char* tmp = static_cast<char*>(memory) + beginAdress;
        for (size_t i = 0; i < MAX_SEGMENT_SIZE - s; i += s) {
            ((Node*)(tmp+i))->next_ = (Node*)(tmp + i + s);
            ((Node*)(tmp+i))->next_->next_ = nullptr;
        }
        root_ = (Node*)tmp;
        beginAddress_ = (Node*)tmp;
        endAddress_ = beginAddress_ + MAX_SEGMENT_SIZE;
        parent_.init(beginAdress + MAX_SEGMENT_SIZE, memory);
    }
    void* alloc(size_t n) {
        if (n <= s && root_) {
            void* b = static_cast<void*>(root_);
            root_ = root_->next_;
            return b;
        }
        return parent_.alloc(n);
    }

    void free(void* b) {
        if (beginAddress_ > b || b >= endAddress_) {
            return parent_.free(b);
        }
        auto p = static_cast<Node*>(b);
        p->next_ = root_;
        root_ = p;
    }
    void dumpStat() {
        if (s > MAX_SEGMENT_SIZE) {
            return;
        }
        Node* tmp = root_;
        std::cout << "Memory blocks with size: " << s << std::endl;
        std::cout << "Occupied memory blocks: ";
        int occupiedCount = 0;
        for (Node* i = beginAddress_; i < root_; i += s) {
            occupiedCount++;
        }
        
        if (!root_) {
            occupiedCount++;
        }
        std::cout << occupiedCount << std::endl;

        int freeCount = 0;

        std::cout << "Free memory blocks: ";
        if (!root_) {
            return;
        }
        
        while (tmp->next_) {
            tmp = tmp->next_;
            freeCount++;
        }
        std::cout << freeCount << std::endl;
        parent_.dumpStat();
    }
    void dumpBlocks() {
        if (s > MAX_SEGMENT_SIZE) {
            return;
        }
        Node* tmp = root_;
        std::cout << "Memory blocks with size: " << s << std::endl;
        std::cout << "Occupied memory blocks" << std::endl;
        for (Node* i = beginAddress_; i < root_; i += s) {
            std::cout << "Address: " << i << std::endl;
        }
        if (!root_) {
            std::cout << "Address: " << beginAddress_ << std::endl;
        }
        std::cout << "Free memory blocks" << std::endl;
        if (!root_) {
            return;
        }
        std::cout << "Address: " << tmp << std::endl;
        while (tmp->next_) {
            tmp=tmp->next_;
            std::cout << "Address: " << tmp << std::endl;
        } 
        parent_.dumpBlocks();
    }
};

template<class Parent, size_t s>
class CoalesceAllocator {
    Parent parent_;
    struct Node { Node* next_ = nullptr; } *root_;
    struct Header {
        size_t size_;
        Header* next_;
        Header* prev_;
    };
    Node* beginAddress_;
    Node* endAddress_;
public:
    void init(size_t beginAddress, void* memory) {
        char* startHeader = &static_cast<char*>(memory)[beginAddress];
        Header* currentHeader = ((Header*)startHeader);
        currentHeader->size_ = MAX_SEGMENT_SIZE - roundToAligned(sizeof(Header));
        root_ = (Node*)(startHeader + roundToAligned(sizeof(Header)));

        beginAddress_ = (Node*)startHeader;
        endAddress_ = beginAddress_ + MAX_SEGMENT_SIZE;

        parent_.init(beginAddress + MAX_SEGMENT_SIZE, memory);
    }
    void* alloc(size_t n) {
        if (n <= s && root_) {
            size_t block_size = roundToAligned(n);
            size_t headerSize = roundToAligned(sizeof(Header));

            Node* tmp = root_;

            while (tmp) {
                Header* currentHeader = ((Header*)((char*)tmp - roundToAligned(sizeof(Header))));

                if (currentHeader->size_ >= block_size) {
                    size_t oldSize = currentHeader->size_;
                    currentHeader->size_ = block_size;

                    if (currentHeader->prev_) {
                        currentHeader->next_ = currentHeader->prev_->next_;
                        currentHeader->prev_->next_ = currentHeader;
                    }
                    Header* newHeader = nullptr;
                    if (oldSize-currentHeader->size_>headerSize) {
                        newHeader = ((&currentHeader[headerSize + block_size]));
                        newHeader->size_ = oldSize - currentHeader->size_ - headerSize;
                    }
                    else if (tmp->next_) {
                        newHeader = (((Header*)((char*)tmp->next_ - roundToAligned(sizeof(Header)))));
                        newHeader->size_ = oldSize - ((Header*)((char*)tmp->next_ - roundToAligned(sizeof(Header))))->size_ - headerSize;
                    }
                    if (newHeader) {
                        newHeader->prev_ = ((Header*)tmp); 
                    }
                    root_ = (Node*)((char*)newHeader+ roundToAligned(sizeof(Header)));
                    return currentHeader;
                }
                else {
                    tmp = tmp->next_;
                }
            }
        }
        return parent_.alloc(n);
    }

    void free(void* b) {
        if (beginAddress_ > b || b >= endAddress_) {
            return parent_.free(b);
        }
        size_t headerSize = roundToAligned(sizeof(Header));
        Header* currentHeader = ((Header*)b);

        currentHeader->size_ = 0;
        if (currentHeader->prev_) {
            currentHeader->prev_->size_ += currentHeader->size_ + headerSize;
            currentHeader->prev_->next_ = currentHeader->next_;
        }

        if (currentHeader->next_) {
            currentHeader->next_->prev_ = currentHeader->prev_;
        }
        ((Node*)b)->next_ = root_;
        root_ = ((Node*)b);
         
    }
    void dumpStat() {
        dumpBlocks();
    }
    void dumpBlocks() {
        Node* tmp = root_;
        std::cout << "CoalesceAllocator"<< std::endl;
        std::cout << "Occupied memory blocks" << std::endl;

        Header* tmpHeader = (Header*)beginAddress_;
        while (tmpHeader) {
            std::cout << "Address: " << tmpHeader + roundToAligned(sizeof(Header)) << " Size: " << tmpHeader->size_ << std::endl;
            tmpHeader = tmpHeader->next_;
        }
        std::cout << "Free memory blocks" << std::endl;
        while (tmp) {
            std::cout << "Address: " << tmp + roundToAligned(sizeof(Header)) << " Size: " << ((Header*)((char*)tmp - roundToAligned(sizeof(Header))))->size_ << std::endl;
            tmp = tmp->next_;
        }
        parent_.dumpBlocks();
    }
};


constexpr size_t MAX_MEMORY_SIZE = 1024 * MAX_SEGMENT_SIZE;

class MemoryAllocator {
    void* memory_;
    mutable FixedSizeAllocator<
        FixedSizeAllocator<
            FixedSizeAllocator<
                FixedSizeAllocator<
                    FixedSizeAllocator<
                        FixedSizeAllocator<
                            CoalesceAllocator<
                                SystemAllocator,
                            10*1024*1024*8>,
                        512>,
                    256>,
                128>,
            64>,
        32>,
    16> allocator_;
public:
    MemoryAllocator() : memory_{ nullptr }, allocator_{} {
        
    }

    virtual ~MemoryAllocator() {

    }
    virtual void init() {
        memory_ = allocator_.alloc(MAX_MEMORY_SIZE);//memory_ = VirtualAlloc(NULL, 1024, MEM_COMMIT, PAGE_READWRITE);
        allocator_.init(0, memory_);
    }

    virtual void destroy() {
        allocator_.free(memory_);
    }

    virtual void* alloc(size_t size) {
        return allocator_.alloc(size);
    }

    virtual void free(void* p) {
        allocator_.free(p);
    }

    virtual void dumpStat() const {
        allocator_.dumpStat();
    }

    virtual void dumpBlocks() const {
        allocator_.dumpBlocks();
    }
};

int main()
{
    MemoryAllocator allocator;
    allocator.init();
    int* pi = (int*)allocator.alloc(sizeof(int));
    double* pd = (double*)allocator.alloc(sizeof(double));

    int* pa = (int*)allocator.alloc(10 * sizeof(int));
    int* C = (int*)allocator.alloc(512 * sizeof(int));

    allocator.dumpStat();
    //allocator.dumpBlocks();

    allocator.free(pa);
    allocator.free(pd);
    allocator.free(pi);
    allocator.destroy();

}