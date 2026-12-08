#include <iostream>

class Resource {
private:
public:
    Resource() {
        std::cout << "Resource acquired." << "\n";
    }

    Resource(const Resource& other) {
        std::cout << "copy constructor" << "\n";
    }

    Resource& operator=(const Resource& other) {
        std::cout << "copy assignment\n";
        return *this;
    }

    ~Resource() {
        std::cout << "Resource released." << "\n";
    }

};

class Buffer {
private:
    int* value = nullptr;
public:
    Buffer(int length) : value(new int(length)) {}

    Buffer(const Buffer& other) {
        this->value = new int(*other.value);
    }

    Buffer(Buffer&& other) noexcept {
        value = other.value;
        other.value = nullptr;
    }

    Buffer& operator=(const Buffer& other) {
        int* new_value = new int(*other.value);

        delete(value);
        value = new_value;
        return *this;
    }

    Buffer& operator=(Buffer&& other) {
        if (this != &other) {
            delete value;
        }

        value = other.value;
        other.value = nullptr;

        return *this;
    }


    ~Buffer() {
        delete(this->value);
    }

    int getValue() {
        return *value;
    }
};

int main() {
    Buffer b1(100);
    Buffer b2 = b1;

    Buffer b3(200);
    b3 = b1;

    std::cout << b1.getValue() << "\n";
    std::cout << b2.getValue() << "\n";
    std::cout << b3.getValue() << "\n";

    return 0;
}
