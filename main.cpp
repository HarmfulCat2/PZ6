#include <iostream>
#include <stdexcept>

class IntDynamicArray {
private:
    int* data_;
    std::size_t size_;

    // Проверка принадлежности значения диапазону [-100; 100]
    static bool is_value_in_range(int value) {
        return value >= -100 && value <= 100;
    }

    // Проверка индекса
    void check_index(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index is out of bounds");
        }
    }

public:
    // Конструктор по размеру
    explicit IntDynamicArray(std::size_t size)
        : data_(new int[size]), size_(size) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = 0;
        }
    }

    // Конструктор копирования
    IntDynamicArray(const IntDynamicArray& other)
        : data_(new int[other.size_]), size_(other.size_) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // Деструктор
    ~IntDynamicArray() {
        delete[] data_;
    }

    // Геттер
    int get(std::size_t index) const {
        check_index(index);      // <-- выбрасывает std::out_of_range
        return data_[index];
    }

    // Сеттер
    void set(std::size_t index, int value) {
        check_index(index);      // <-- выбрасывает std::out_of_range

        if (!is_value_in_range(value)) {
            throw std::invalid_argument("Value must be in range [-100, 100]");
        }
        data_[index] = value;
    }

    std::size_t size() const {
        return size_;
    }

    // Печать массива
    void print() const {
        std::cout << "[ ";
        for (std::size_t i = 0; i < size_; ++i) {
            std::cout << data_[i] << ' ';
        }
        std::cout << "]\n";
    }

    // Добавление элемента в конец массива
    void push_back(int value) {
        if (!is_value_in_range(value)) {
            throw std::invalid_argument("Value must be in range [-100, 100]");
        }

        int* new_data = new int[size_ + 1];

        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        new_data[size_] = value;

        delete[] data_;
        data_ = new_data;
        ++size_;
    }

    // Сложение массивов
    void add(const IntDynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            int right = (i < other.size_) ? other.data_[i] : 0;
            data_[i] += right;
        }
    }

    // Вычитание массивов
    void subtract(const IntDynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            int right = (i < other.size_) ? other.data_[i] : 0;
            data_[i] -= right;
        }
    }
};

int main() {
    try {
        IntDynamicArray arr(3);
        arr.set(0, 10);
        arr.set(1, -5);
        arr.set(2, 20);

        std::cout << "arr: ";
        arr.print();

        return 0;
    }
    catch (const std::exception& ex) {
        std::cout << "Exception: " << ex.what() << std::endl;
        return 1;
    }
}