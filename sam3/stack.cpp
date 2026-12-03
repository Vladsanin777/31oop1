#include <ostream>
#include <iostream>
#include <cstdint>
#include <utility>
#include <algorithm>


struct node {
    int32_t value;
    struct node * rigth;
    struct node * left;
};

class stack final {
private:
    struct node * m_first{nullptr};
    struct node * m_last{nullptr};
    size_t m_count{0};

public:
    stack(void) {
        m_first = nullptr;
        m_last = nullptr;
        m_count = 0;
    }

    ~stack(void) {
        clear();
    }

    stack(const stack & other) {
        struct node * temp{other.m_first};
        while (size() < other.size()) {
            push(temp->value);
            temp = temp->left;
        }
    }

    stack& operator=(const stack & other) {
        if (this != &other) {
            stack temp{other};
            std::swap(*this, temp);
        }

        return *this;
    }

    stack(stack&& other) noexcept
        : m_first(std::exchange(other.m_first, nullptr)),
        m_last(std::exchange(other.m_last, nullptr)),
        m_count(std::exchange(other.m_count, 0)) {}

    stack& operator=(stack&& other) noexcept {
        if (this != &other) {
            clear();
            m_first = std::exchange(other.m_first, nullptr);
            m_last = std::exchange(other.m_last, nullptr);
            m_count = std::exchange(other.m_count, 0);
        }

        return *this;
    }

    void push(int32_t new_value) {
        struct node * temp{new struct node};
        temp->value = new_value;
        temp->rigth = m_last;
        temp->left = nullptr;
        if (m_last)
            m_last->left = temp;
        if (!m_first)
            m_first = temp;
        m_last = temp;
        m_count++;
    }

    bool empty(void) const {
        return !m_count;
    }

    int32_t top(void) const {
        return m_last->value;
    }

    size_t size(void) const {
        return m_count;
    }

    int32_t pop(void) {
        if (m_last->rigth) {
            int32_t old_value{m_last->value};
            m_last = m_last->rigth;
            delete m_last->left;
            m_last->left = nullptr;
            m_count--;
            return old_value;
        }

        if (m_last) {
            int32_t old_value{m_last->value};
            delete m_last;
            m_first = nullptr;
            m_last = nullptr;
            m_count--;
            return old_value;
        }

        return -1;
    }

    void clear(void) {
        while (!empty())
            pop();
    }

    friend std::ostream& operator<<(
            std::ostream& out, const stack& other) {
        struct node * temp{other.m_first};

        while (temp) {
            out << temp->value << ' ';
            temp = temp->left;
        }

        return out;
    }
};

int main(void) {
    stack stack1, stack2, stack3;
    size_t size{0};

    std::cout << "Input size first sequance:" << std::endl;

    std::cin >> size;

    std::cout << "Input first sequance:" << std::endl;

    while (stack1.size() < size) {
        int32_t element{0};
        std::cin >> element;
        stack1.push(element);
    }

    std::cout << "Input size second sequance:" << std::endl;

    std::cin >> size;

    std::cout << "Input second sequance:" << std::endl;

    while (stack2.size() < size) {
        int32_t element{0};
        std::cin >> element;
        stack2.push(element);
    }

    while (!stack1.empty() && !stack2.empty()) {
        if (stack1.top() > stack2.top())
            stack3.push(stack1.pop());
        else
            stack3.push(stack2.pop());
    }

    while (!stack1.empty())
        stack3.push(stack1.pop());

    while (!stack2.empty())
        stack3.push(stack2.pop());

    std::cout << "Result sequance:" << std::endl;

    while (!stack3.empty())
        std::cout << stack3.pop() << ' ';

    std::cout << std::endl;


    return 0;
}
