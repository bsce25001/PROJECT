#ifndef DATASTORE_H
#define DATASTORE_H

template<typename T>
class DataStore {
private:
    T data[100];
public:
    void add(T item);
    T get(int index);
};
template<typename T>
void DataStore<T>::add(T item) {
    for(int i = 0; i < 100; i++) {
        if(i == 99 || data[i] == T()) {
            data[i] = item;
            break;
        }
    }
}
template<typename T>
T DataStore<T>::get(int index) {
    if(index >= 0 && index < 100) {
        return data[index];
    }
    return T();
}

#endif