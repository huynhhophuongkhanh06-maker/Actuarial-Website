#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdexcept>

template<typename T>
class dynamic_array
{
private:
    int size;
    int capacity;
    T* data;

    void expand()
    {
        capacity = (capacity == 0) ? 1 : capacity * 2;
        T* new_data = new T[capacity];
        for (int i = 0; i < size; i++)
        {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
    }

public:
    // 1. Constructor
    dynamic_array(int initial_capacity = 10) : size(0), capacity(initial_capacity)
    {
        if (capacity < 0) throw std::invalid_argument("Capacity must be positive");
        data = new T[capacity];
    }

    // 2. Destructor
    ~dynamic_array()
    {
        delete[] data;
    }

    // 3. Copy Constructor
    dynamic_array(const dynamic_array& other) : size(other.size), capacity(other.capacity)
    {
        data = new T[capacity];
        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
    }

    // 4. Copy Assignment Operator
    dynamic_array& operator=(const dynamic_array& other)
    {
        if (this == &other) return *this;

        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new T[capacity];
        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
        return *this;
    }

    // --- Array Operations ---
    int length() const { return size; }
    int current_capacity() const { return capacity; }

    void add(T value)
    {
        if (size >= capacity)
        {
            expand();
        }
        data[size] = value;
        size++;
    }

    void remove(int index)
    {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of bounds");
        for (int i = index; i < size - 1; i++)
        {
            data[i] = data[i + 1];
        }
        size--;
    }

    void shrink_to_fit()
    {
        if (capacity == size) return;
        capacity = size;
        T* new_data = new T[capacity];
        for (int i = 0; i < size; i++)
        {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
    }

    // --- Accessors ---
    T& get(int index)
    {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of bounds");
        return data[index];
    }

    const T& get(int index) const
    {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of bounds");
        return data[index];
    }

    T& operator[] (int index)
    {
        return get(index); 
    }

    const T& operator[] (int index) const
    {
        return get(index);
    }
};

#endif