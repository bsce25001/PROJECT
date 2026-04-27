#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
using namespace std;

template <typename T>
class Vector{

    private:
        T* data;
        int size;
        int capacity;

        void resize(int newCapacity);

    public:
        Vector();
        Vector(const Vector& other);
        ~Vector();

        void push_back(const T& item);
        void remove(const T& item);
        T& get(int index);
        const T& get(int index) const;
        int getSize() const;
        bool isEmpty() const;

};

    template <typename T>
    Vector<T>::Vector() : size(0) , capacity(10){
        data = new T[capacity];
    }

    template <typename T>
    Vector<T>::Vector(const Vector& other) : size(other.size) , capacity(other.capacity){
        data = new T[capacity];
        for(int i=0 ; i<size ; ++i){
            data[i] = other.data[i];
        }
    }

    template <typename T>
    Vector<T>::~Vector(){
        delete[] data;
    }

    template <typename T>
    void Vector<T>::resize(int newCapacity){
        T* newData = new T[newCapacity];
        for(int i=0 ; i<size ; ++i){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    template <typename T>
    void Vector<T>::push_back(const T& item){
        if(size == capacity){
            resize(capacity*2);
        }
        data[size++] = item;
    }

    template <typename T>
    void Vector<T>::remove(const T& item){
        for(int i=0 ; i<size ; ++i){
            if(data[i] == item){
                for(int j = i ; j<size-1 ; ++j){
                    data[j]=data[j+1];
                }
                size--;
                return;
            }
        }
    }

    template <typename T>
    T& Vector<T>::get(int index){
        if(index<0 || index >= size){
            throw out_of_range("Index out of range");
        }
        return data[index];
    }

    template <typename T>
    const T& Vector<T>::get(int index) const{
        if(index <0 || index >= size){
            throw out_of_range("Index out of range");
        }
        return data[index];
    }

    template <typename T>
    int Vector<T>::getSize() const{
        return size;
    }

    template <typename T>
    bool Vector<T>::isEmpty() const{
        return size == 0;
    }

    #endif